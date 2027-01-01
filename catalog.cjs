const fs=require('node:fs')
const repo=process.argv[2]
if(!/^[a-zA-Z0-9-]+\/NovaWall$/.test(repo))throw Error('Provide OWNER/NovaWall')
const filename='NovaWall-v2.1.0.elf'
const item={id:'novawall',name:'NovaWall',filename,url:'https://github.com/'+repo+'/releases/download/v2.1.0/'+filename,version:'v2.1.0',author:'klykla',category:'Customization',icon_key:'novawall',checksum:'3da6ed367f20cf028acf74a07c493b099078d5c795bd983af777b8801a9395e8',description:'Discover animated wallpapers and choose a different background for each game. Created by klykla.'}
fs.writeFileSync(__dirname+'/payloads.json',JSON.stringify({name:'NovaWall by klykla',icons_url:'icons.json',payloads:[item]},null,2))
