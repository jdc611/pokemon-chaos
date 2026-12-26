const fs=require('fs'),cp=require('child_process'),zlib=require('zlib');
const root=require('path').resolve(__dirname,'../lings/002-ursarok');
const master=root+'/master/ursarok_reference.webp';
const palette=[[0,0,0],[24,22,25],[42,40,44],[60,58,62],[82,78,81],[107,100,104],[133,124,126],[158,148,150],[183,172,172],[207,195,194],[226,214,212],[245,234,231],[72,99,5],[119,159,12],[176,218,21],[223,247,67]];
function chunk(n,data){const h=Buffer.alloc(8);h.writeUInt32BE(data.length);h.write(n,4);let c=0xffffffff;for(const b of Buffer.concat([Buffer.from(n),data])){c^=b;for(let j=0;j<8;j++)c=(c>>>1)^((c&1)?0xedb88320:0)}const t=Buffer.alloc(4);t.writeUInt32BE((c^0xffffffff)>>>0);return Buffer.concat([h,data,t])}
function encode(path,a){const hd=Buffer.alloc(13);hd.writeUInt32BE(64,0);hd.writeUInt32BE(64,4);hd[8]=4;hd[9]=3;const raw=Buffer.alloc(64*33);for(let y=0;y<64;y++)for(let x=0;x<64;x+=2)raw[y*33+1+x/2]=a[y*64+x]*16+a[y*64+x+1];fs.writeFileSync(path,Buffer.concat([Buffer.from([137,80,78,71,13,10,26,10]),chunk('IHDR',hd),chunk('PLTE',Buffer.from(palette.flat())),chunk('tRNS',Buffer.from([0])),chunk('IDAT',zlib.deflateSync(raw)),chunk('IEND',Buffer.alloc(0))]))}
const cells=[['base_front',0,0,656,600],['base_back',656,0,656,600],['mod_front',0,600,656,599],['mod_back',656,600,656,599]];
function near(p){let best=1,dist=Infinity;for(let i=1;i<palette.length;i++){const c=palette[i];let d=(p[0]-c[0])**2+(p[1]-c[1])**2+(p[2]-c[2])**2;if(d<dist){dist=d;best=i}}return best}
for(const [name,x,y,w,h] of cells){
 const raw=cp.execFileSync('convert',[master,'-crop',w+'x'+h+'+'+x+'+'+y,'+repage','-depth','8','rgba:-'],{maxBuffer:4e6});
 // Remove only neutral near-white canvas pixels. Warm gray fur remains opaque.
 let minx=w,maxx=0,miny=h,maxy=0;
 for(let i=0;i<w*h;i++){const j=i*4;const rgb=[raw[j],raw[j+1],raw[j+2]];const mn=Math.min(...rgb),mx=Math.max(...rgb);
  if(mn>=234&&mx-mn<=12)raw[j+3]=0;
  else {const xx=i%w,yy=Math.floor(i/w);minx=Math.min(minx,xx);maxx=Math.max(maxx,xx);miny=Math.min(miny,yy);maxy=Math.max(maxy,yy)}
 }
 // Largest 8-connected component avoids tiny remnants from the background.
 const seen=new Uint8Array(w*h);let largest=[];
 for(let i=0;i<w*h;i++)if(raw[i*4+3]&& !seen[i]){
  let comp=[i];seen[i]=1;for(let k=0;k<comp.length;k++){const q=comp[k],xx=q%w,yy=Math.floor(q/w);for(let dy=-1;dy<=1;dy++)for(let dx=-1;dx<=1;dx++){const nx=xx+dx,ny=yy+dy;if(nx<0||nx>=w||ny<0||ny>=h)continue;const j=ny*w+nx;if(raw[j*4+3]&&!seen[j]){seen[j]=1;comp.push(j)}}}
  if(comp.length>largest.length)largest=comp;
 }
 const keep=new Uint8Array(w*h);for(const j of largest)keep[j]=1;
 minx=w;maxx=0;miny=h;maxy=0;for(let i=0;i<w*h;i++){if(!keep[i]){raw[i*4+3]=0;continue}const xx=i%w,yy=Math.floor(i/w);minx=Math.min(minx,xx);maxx=Math.max(maxx,xx);miny=Math.min(miny,yy);maxy=Math.max(maxy,yy)}
 const cw=maxx-minx+1,ch=maxy-miny+1;
 const crop=Buffer.alloc(cw*ch*4);for(let yy=0;yy<ch;yy++)raw.copy(crop,yy*cw*4,((yy+miny)*w+minx)*4,((yy+miny)*w+minx+cw)*4);
 // Resample with a box filter at the actual native battle sprite size.
 const scale=62/Math.max(cw,ch),tw=Math.round(cw*scale),th=Math.round(ch*scale);
 const resized=cp.execFileSync('convert',['-size',cw+'x'+ch,'-depth','8','rgba:-','-filter','box','-resize',tw+'x'+th+'!','-depth','8','rgba:-'],{input:crop,maxBuffer:4e6});
 const a=new Uint8Array(64*64),left=Math.floor((64-tw)/2),top=63-th;
 for(let yy=0;yy<th;yy++)for(let xx=0;xx<tw;xx++){const j=(yy*tw+xx)*4;if(resized[j+3]>=130)a[(yy+top)*64+xx+left]=near([resized[j],resized[j+1],resized[j+2]])}
 // Remove tiny isolated pixels. Closed one-pixel holes are kept for deliberate fur gaps.
 for(let yy=1;yy<63;yy++)for(let xx=1;xx<63;xx++){const idx=yy*64+xx;if(a[idx]&&![-65,-64,-63,-1,1,63,64,65].some(d=>a[idx+d]))a[idx]=0;}
 if(name==='base_front')a[3*64+36]=14; if(name==='mod_front')a[3*64+37]=14;
 encode(root+'/battle/'+name+'.png',a);
 if(name.endsWith('front')){
  cp.execFileSync('convert',['-size',cw+'x'+ch,'-depth','8','rgba:-','-background','white','-alpha','remove','-filter','Lanczos','-resize','108x108','-gravity','center','-extent','112x112',root+'/portraits/'+name.split('_')[0]+'.png'],{input:crop});
 }
 console.log(name,'crop',minx,miny,cw,ch,'native',tw,th,'palette indices',new Set(a).size);
}
