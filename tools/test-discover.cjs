const fs=require('fs'), assert=require('assert/strict'),vm=require('vm')
const elf=fs.readFileSync('ls-local/bin/liveshell.elf')
function embedded(path){
 const bytes=fs.readFileSync(path)
 assert(elf.includes(bytes),path)
 return bytes.toString()
}
const j=JSON.parse(embedded('LiveShell/src/discover.json'))
embedded('ps5-payload-sdk/target/user/homebrew/etc/ca-bundle.crt')
for(const route of ['/store.json','/storeimg','/api/store/get','/api/store/use','/api/store/state'])assert(elf.includes(route))
for(const item of j.items){
 assert(new URL(j.src[item.o].u+item.u).protocol==='https:')
 item.k=item.t.toLowerCase()
}
for(const name of ['page','remote']){
 const h=embedded('LiveShell/src/liveshell_'+name+'.html')
 assert(h.includes('Created by klykla'))
 for(const match of h.matchAll(/<script>([\s\S]*?)<\/script>/gi))new vm.Script(match[1])
 assert(h.includes('data-t="store"'))
 const code=h.slice(h.indexOf('function sList('),h.indexOf("return['dl','Download',-1]}")+"return['dl','Download',-1]}".length)
 const ctx={STORE:j.items,SST:{have:[]},S:{},sq:'',scat:'all',ssub:'',sres:'',ssnd:false,ssort:'new'}
 vm.runInNewContext(code,ctx,{timeout:500})
 assert.equal(ctx.sList().length,j.items.length)
 ctx.sq='warcraft'
 ctx.scat='games'
 const hits=ctx.sList()
 assert(hits.length && hits.every(i=>j.items[i].c==='games'&&j.items[i].k.includes('warcraft')))
 assert.equal(ctx.sBtn(0)[0],'dl')
 ctx.SST.dl={i:0,total:100,done:50}
 assert.equal(ctx.sBtn(0)[2],50)
 ctx.SST={have:[0]}
 assert.equal(ctx.sBtn(0)[0],'use')
 ctx.S.current='/data/LiveShell/video/'+j.items[0].f
 assert.equal(ctx.sBtn(0)[0],'inuse')
 console.log(name,j.items.length,hits.length,'OK')
}
