const fs=require('fs'),path=require('path')
const j=JSON.parse(fs.readFileSync(process.argv[2]))
if(j.v!==2||!j.items.length) throw Error('catalog version')
const rows=j.items.map(i=>{
 const src=j.src[i.o]
 function url(base,file){
  if(!file)return ''
  const u=new URL(base+file)
  if(!/^https:\/\/(raw\.githubusercontent\.com|huggingface\.co)\//.test(u.href))throw Error(u.href)
  return u.href
 }
 if(!/^[a-z0-9_-][a-z0-9._-]*\.mp4$/i.test(i.f)||!Number.isSafeInteger(i.s)||i.s<=0||i.s>536870912)throw Error(i.f)
 return '{'+[url(src.u,i.u),url(src.j||src.u,i.j),url(src.j||src.u,i.g),'/data/LiveShell/video/'+i.f,i.s].map(x=>JSON.stringify(x)).join(',')+'}'
})
fs.writeFileSync(process.argv[3],'static const Clip clips[]={\n'+rows.join(',\n')+'};\n')
