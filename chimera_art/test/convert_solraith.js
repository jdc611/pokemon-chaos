const fs=require('fs'),cp=require('child_process'),zlib=require('zlib');
const root=require('path').resolve(__dirname,'../lings/003-solraith');
const master=root+'/master/solraith_reference.webp';
// index 0 transparent; 10 silver/lilac and 5 gold shades.
const palette=[[0,0,0],[22,19,30],[58,51,76],[85,77,107],[112,104,139],[137,129,163],[160,151,183],[183,174,202],[205,196,221],[228,219,238],[248,244,250],[122,78,31],[170,113,43],[211,158,65],[239,197,112],[255,231,165]];
function chunk(n,data){const h=Buffer.alloc(8);h.writeUInt32BE(data.length);h.write(n,4);let c=0xffffffff;for(const b of Buffer.concat([Buffer.from(n),data])){c^=b;for(let j=0;j<8;j++)c=(c>>>1)^((c&1)?0xedb88320:0)}const t=Buffer.alloc(4);t.writeUInt32BE((c^0xffffffff)>>>0);return Buffer.concat([h,data,t])}
function encode(path,a){const hd=Buffer.alloc(13);hd.writeUInt32BE(64,0);hd.writeUInt32BE(64,4);hd[8]=4;hd[9]=3;const raw=Buffer.alloc(64*33);for(let y=0;y<64;y++)for(let x=0;x<64;x+=2)raw[y*33+1+x/2]=a[y*64+x]*16+a[y*64+x+1];fs.writeFileSync(path,Buffer.concat([Buffer.from([137,80,78,71,13,10,26,10]),chunk('IHDR',hd),chunk('PLTE',Buffer.from(palette.flat())),chunk('tRNS',Buffer.from([0])),chunk('IDAT',zlib.deflateSync(raw)),chunk('IEND',Buffer.alloc(0))]))}
const cells=[['base_front',0,0,600,620],['base_back',600,0,599,620],['mod_front',0,620,600,692],['mod_back',600,620,599,692]];
function near(p){let best=1,dist=Infinity;for(let i=1;i<palette.length;i++){const c=palette[i];let d=(p[0]-c[0])**2+(p[1]-c[1])**2+(p[2]-c[2])**2;if(d<dist){dist=d;best=i}}return best}
for(const [name,x,y,w,h] of cells){
 const raw=cp.execFileSync('convert',[master,'-crop',w+'x'+h+'+'+x+'+'+y,'+repage','-depth','8','rgba:-'],{maxBuffer:4e6});
 for(let i=0;i<w*h;i++){const j=i*4,r=raw[j],g=raw[j+1],b=raw[j+2];
  if(r<107&&g<122&&b<138&&g-r>=3&&b-g>=3)raw[j+3]=0;
 }
 // Remove small disconnected residue but preserve the intentionally disconnected halo.
 const seen=new Uint8Array(w*h);const keep=new Uint8Array(w*h);
 for(let i=0;i<w*h;i++)if(raw[i*4+3]&&!seen[i]){
  let comp=[i];seen[i]=1;
  for(let k=0;k<comp.length;k++){const q=comp[k],xx=q%w,yy=Math.floor(q/w);for(let dy=-1;dy<=1;dy++)for(let dx=-1;dx<=1;dx++){const nx=xx+dx,ny=yy+dy;if(nx<0||nx>=w||ny<0||ny>=h)continue;const j=ny*w+nx;if(raw[j*4+3]&&!seen[j]){seen[j]=1;comp.push(j)}}}
  if(comp.length>=100)for(const j of comp)keep[j]=1;
 }
 let minx=w,maxx=0,miny=h,maxy=0;
 for(let i=0;i<w*h;i++){if(!keep[i]){raw[i*4+3]=0;continue}const xx=i%w,yy=Math.floor(i/w);minx=Math.min(minx,xx);maxx=Math.max(maxx,xx);miny=Math.min(miny,yy);maxy=Math.max(maxy,yy)}
 const cw=maxx-minx+1,ch=maxy-miny+1;
 const crop=Buffer.alloc(cw*ch*4);for(let yy=0;yy<ch;yy++)raw.copy(crop,yy*cw*4,((yy+miny)*w+minx)*4,((yy+miny)*w+minx+cw)*4);
 const scale=62/Math.max(cw,ch),tw=Math.round(cw*scale),th=Math.round(ch*scale);
 const resized=cp.execFileSync('convert',['-size',cw+'x'+ch,'-depth','8','rgba:-','-filter','box','-resize',tw+'x'+th+'!','-depth','8','rgba:-'],{input:crop,maxBuffer:4e6});
 const a=new Uint8Array(64*64),left=Math.floor((64-tw)/2),top=63-th;
 for(let yy=0;yy<th;yy++)for(let xx=0;xx<tw;xx++){const j=(yy*tw+xx)*4;if(resized[j+3]>=95)a[(yy+top)*64+xx+left]=near([resized[j],resized[j+1],resized[j+2]])}
 // Remove isolated residue; keep tiny gold halo ornament connected by diagonal.
 for(let yy=1;yy<63;yy++)for(let xx=1;xx<63;xx++){const idx=yy*64+xx;if(a[idx]&&![-65,-64,-63,-1,1,63,64,65].some(d=>a[idx+d]))a[idx]=0;}
 encode(root+'/battle/'+name+'.png',a);
 if(name.endsWith('front'))cp.execFileSync('convert',['-size',cw+'x'+ch,'-depth','8','rgba:-','-background','#53616d','-alpha','remove','-filter','Lanczos','-resize','108x108','-gravity','center','-extent','112x112',root+'/portraits/'+name.split('_')[0]+'.png'],{input:crop});
 console.log(name,cw,ch,tw,th,new Set(a).size);
}
