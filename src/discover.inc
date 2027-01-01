struct Clip {std::string url,jpg,gif,path; long size;};
#ifdef NOVA_LOCAL_TEST
static std::string video_dir="nova-test-videos/";
static bool offline=false;
#else
static const std::string video_dir="/data/LiveShell/video/";
#endif
extern "C" {
extern const char cat_begin[],cat_end[],ca_begin[],ca_end[];
asm(".pushsection .rodata\ncat_begin:\n.incbin \"" CAT_PATH "\"\ncat_end:\nca_begin:\n.incbin \"" CA_PATH "\"\nca_end:\n.popsection");
}
static std::atomic<int> active{-1},failed{-1};
static std::atomic<long> received{0};
struct Sink { FILE *file; std::string image; long left; std::string error{}; };
static size_t collect(char *p,size_t n,size_t m,void *arg){
 auto &s=*static_cast<Sink*>(arg);
 size_t bytes=n*m;
 if(bytes>size_t(s.left))return 0;
 s.left-=bytes;
 if(!s.file)s.image.append(p,bytes);
 else {
  if(fwrite(p,1,bytes,s.file)!=bytes)return 0;
  received+=bytes;
 }
 return bytes;
}
static bool fetch_clip(const char *url,Sink &s){
 static const auto init=curl_global_init(CURL_GLOBAL_DEFAULT);
 if(init||!*url)return false;
 auto *c=curl_easy_init();
 if(!c)return false;
 curl_blob cert{const_cast<char*>(ca_begin),size_t(ca_end-ca_begin),CURL_BLOB_NOCOPY};
 long code=0;
 bool ok=!curl_easy_setopt(c,CURLOPT_CAINFO_BLOB,&cert)
  && !curl_easy_setopt(c,CURLOPT_URL,url)
  && !curl_easy_setopt(c,CURLOPT_REDIR_PROTOCOLS_STR,"https")
  && !curl_easy_setopt(c,CURLOPT_FOLLOWLOCATION,1L)
  && !curl_easy_setopt(c,CURLOPT_MAXREDIRS,5L)
  && !curl_easy_setopt(c,CURLOPT_NOSIGNAL,1L)
  && !curl_easy_setopt(c,CURLOPT_CONNECTTIMEOUT,10L)
  && !curl_easy_setopt(c,CURLOPT_TIMEOUT,s.file?600L:15L)
  && !curl_easy_setopt(c,CURLOPT_WRITEFUNCTION,collect)
  && !curl_easy_setopt(c,CURLOPT_WRITEDATA,&s)
  ;
 CURLcode rc=ok?curl_easy_perform(c):CURLE_FAILED_INIT;
 ok=rc==CURLE_OK
  && !curl_easy_getinfo(c,CURLINFO_RESPONSE_CODE,&code)&&code==200;
 if(!ok)s.error=rc==CURLE_OK?"HTTP "+std::to_string(code):"curl "+std::to_string(int(rc))+" "+curl_easy_strerror(rc);
 curl_easy_cleanup(c);
 return ok;
}

struct Catalog {
 std::string json;
 std::vector<Clip> rows;
 unsigned rev=0;
};
static const char *field(cJSON *o,const char *key){
 auto *v=cJSON_GetStringValue(cJSON_GetObjectItemCaseSensitive(o,key));
 return v?v:"";
}
static bool valid_base(const std::string &url){
 return url.starts_with("https://raw.githubusercontent.com/adiambassador/wallpapers/main/")||
        url.starts_with("https://huggingface.co/datasets/ZiZc3/liveshell-community/resolve/main/");
}
static bool safe_fields(cJSON *node,int depth=0){
 if(depth>10)return false;
 for(;node;node=node->next){
  if(node->valuestring&&strpbrk(node->valuestring,"<>\""))return false;
  if(node->child&&!safe_fields(node->child,depth+1))return false;
 }
 return true;
}
static bool parse_catalog(Catalog &out){
 if(out.json.find('\0')!=std::string::npos)return false;
 std::unique_ptr<cJSON,decltype(&cJSON_Delete)> doc(cJSON_ParseWithOpts(out.json.c_str(),nullptr,1),cJSON_Delete);
 auto *root=doc.get();
 auto *sources=cJSON_GetObjectItemCaseSensitive(root,"src");
 auto *items=cJSON_GetObjectItemCaseSensitive(root,"items");
 auto *cats=cJSON_GetObjectItemCaseSensitive(root,"cats");
 if(!cJSON_IsObject(root)||!safe_fields(root)||!cJSON_IsObject(sources)||!cJSON_IsArray(items)||!cJSON_IsArray(cats)||
    cJSON_GetNumberValue(cJSON_GetObjectItemCaseSensitive(root,"v"))!=2)return false;
 std::unordered_set<std::string> names;
 for(auto *it=items->child;it;it=it->next){
  auto *src=cJSON_GetObjectItemCaseSensitive(sources,field(it,"o"));
  std::string base=field(src,"u"),preview=field(src,"j"),name=field(it,"f");
  if(preview.empty())preview=base;
  double size=cJSON_GetNumberValue(cJSON_GetObjectItemCaseSensitive(it,"s"));
  if(!valid_base(base)||!valid_base(preview)||name.empty()||name.front()=='.'||name.size()>180||
     !name.ends_with(".mp4")||name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")!=std::string::npos||
     !names.insert(name).second||!(size>0&&size<=536870912)||long(size)!=size||
     !*field(it,"t")||!*field(it,"u")||!*field(it,"j")||names.size()>10000)return false;
  std::string gif=field(it,"g");
  out.rows.push_back({base+field(it,"u"),preview+field(it,"j"),gif.empty()?"":preview+gif,
                      video_dir+name,long(size)});
 }
 return !out.rows.empty();
}
static std::mutex cat_mutex;
static std::shared_ptr<Catalog> current;
static time_t next_check=0;
static bool refreshing=false;
static void *refresh_catalog(void*){
 Sink sink{nullptr,{},4194304};
 auto next=std::make_shared<Catalog>();
 bool ok=
#ifdef NOVA_LOCAL_TEST
 !offline&&
#endif
 fetch_clip("https://raw.githubusercontent.com/Kanfium/Library/main/library/store.json",sink);
 next->json=std::move(sink.image);
 ok=ok&&parse_catalog(*next);
 std::lock_guard<std::mutex> guard(cat_mutex);
 if(active<0&&ok&&next->json!=current->json){
  next->rev=current->rev+1;
  current=next;
 }
 next_check=time(nullptr)+(ok?3600:300);
 refreshing=false;
 return nullptr;
}
static std::shared_ptr<Catalog> snapshot(){
 std::lock_guard<std::mutex> guard(cat_mutex);
 if(!current){
  auto fallback=std::make_shared<Catalog>();
  fallback->json.assign(cat_begin,cat_end-cat_begin);
  if(!parse_catalog(*fallback))return {};
  current=fallback;
 }
 if(!refreshing&&time(nullptr)>=next_check){
  pthread_t thread;
  refreshing=true;
  if(!pthread_create(&thread,nullptr,refresh_catalog,nullptr))pthread_detach(thread);
  else {refreshing=false;next_check=time(nullptr)+60;}
 }
 return current;
}
static std::mutex failure_mutex;
static std::string failure;
struct Job{Clip clip;int index;unsigned rev;};
static std::string save_clip(const Clip &v){
 const char *dest=v.path.c_str();
 std::string tmp=v.path+".discover.part";
 if(mkdir(video_dir.c_str(),0777)&&errno!=EEXIST)return "Video folder errno "+std::to_string(errno);
 if(!access(dest,F_OK))return "File already exists";
 FILE *f=fopen(tmp.c_str(),"w+b");
 if(!f)return "Open temporary file errno "+std::to_string(errno);
 Sink s{f,{},v.size};
 char head[8];
 bool ok=fetch_clip(v.url.c_str(),s);
 std::string err;
 if(ferror(f))err="Storage write failed";
 else if(!ok)err=s.error.empty()?"Network initialization failed":s.error;
 else if(s.left)err="Incomplete download";
 else if(fflush(f)||fseek(f,0,SEEK_SET)||fread(head,1,8,f)!=8)err="Storage readback failed";
 else if(memcmp(head+4,"ftyp",4))err="Invalid MP4 header";
 if(fclose(f)&&err.empty())err="Storage close failed";
 if(err.empty()&&!access(dest,F_OK))err="File already exists";
 if(err.empty()&&rename(tmp.c_str(),dest))err="Save errno "+std::to_string(errno);
 if(!err.empty())unlink(tmp.c_str());
 return err;
}
static void *download_clip(void *arg){
 std::unique_ptr<Job> job(static_cast<Job*>(arg));
 auto err=save_clip(job->clip);
 std::lock_guard<std::mutex> guard(failure_mutex);
 failure=err;
 failed=err.empty()?-1:job->index;
 active=-1;
 return nullptr;
}
static void discover(int fd,const std::string &path,const std::string &query){
 auto cat=snapshot();
 if(!cat)return reply_json(fd,result_json(false,"Invalid catalog"));
 auto &clips=cat->rows;
 int count=clips.size();
 if(path=="/store.json")return reply_json(fd,"{\"revision\":"+std::to_string(cat->rev)+","+cat->json.substr(cat->json.find('{')+1));
 if(query.find("rev="+std::to_string(cat->rev)+"&")==std::string::npos)
  return reply_json(fd,"{\"reload\":true,\"error\":\"Catalog changed\"}");
 if(path=="/api/store/state"){
  std::unordered_set<std::string> files;
  if(auto *d=opendir(video_dir.c_str())){
   while(auto *e=readdir(d))files.emplace(e->d_name);
   closedir(d);
  }
  std::string j="{\"have\":[";
  for(int k=0;k<count;k++)if(files.count(strrchr(clips[k].path.c_str(),'/')+1)){
   struct stat st{};
   if(!stat(clips[k].path.c_str(),&st)&&st.st_size==clips[k].size){
    if(j.back()!='[')j+=',';
    j+=std::to_string(k);
   }
  }
  j+="],\"bad\":[]";
  std::lock_guard<std::mutex> lock(failure_mutex);
  int a=active.load(),e=failed.load();
  if(a>=0&&a<count)j+=",\"dl\":{\"i\":"+std::to_string(a)+",\"done\":"+std::to_string(received.load())+",\"total\":"+std::to_string(clips[a].size)+"}";
  if(e>=0)j+=",\"err\":{\"i\":"+std::to_string(e)+",\"msg\":\"" + failure + "\"}";
  return reply_json(fd,j+"}");
 }
 int i=index_arg(query);
 if(i<0||i>=count)return reply_404(fd);
 const auto &v=clips[i];
 if(path=="/storeimg"){
  bool gif=query.find("gif=1")!=std::string::npos&&!v.gif.empty();
  Sink s{nullptr,{},8388608};
  if(!fetch_clip((gif?v.gif:v.jpg).c_str(),s)||s.image.size()<4||
     (gif?s.image.compare(0,3,"GIF")!=0:s.image.compare(0,2,"\xff\xd8")!=0))return reply_404(fd);
  return reply(fd,"200 OK",gif?"image/gif":"image/jpeg",s.image.data(),s.image.size(),true);
 }
 if(path=="/api/store/use"){
  std::string err;
  struct stat st{};
  bool ok=!stat(v.path.c_str(),&st)&&st.st_size==v.size&&select_video(v.path,err);
  return reply_json(fd,result_json(ok,err.empty()?"Download it first":err));
 }
 if(path!="/api/store/get")return reply_404(fd);
 std::lock_guard<std::mutex> guard(cat_mutex);
 if(current!=cat)return reply_json(fd,result_json(false,"Catalog changed"));
 int idle=-1;
 if(!active.compare_exchange_strong(idle,i))return reply_json(fd,result_json(false,"Download busy"));
 received=0;
 failed=-1;
 pthread_t worker;
 auto *job=new Job{v,i,cat->rev};
 bool ok=!pthread_create(&worker,nullptr,download_clip,job);
 if(!ok)delete job;
 if(ok)pthread_detach(worker);else active=-1;
 reply_json(fd,result_json(ok,"Cannot start download"));
}
