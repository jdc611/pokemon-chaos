// Original Bondbound palette data generator. No sprite pixels are modified.
const fs=require('fs'),path=require('path');
const views=['base_front','base_back','mod_front','mod_back'];
const base=process.argv[2]||path.join(__dirname,'assets');
const dirs=fs.readdirSync(base,{withFileTypes:true}).filter(e=>e.isDirectory()).map(e=>e.name).sort();
function pal(file){const p=fs.readFileSync(file);for(let o=8;o+12<=p.length;){let n=p.readUInt32BE(o),t=p.toString('ascii',o+4,o+8);if(t==='PLTE'){if(n!==48)throw Error('Expected 16 palette entries: '+file);return Array.from({length:16},(_,i)=>Array.from(p.subarray(o+8+i*3,o+11+i*3)));}o+=n+12}throw Error('No PLTE')}
function hsv(p){let [r,g,b]=p.map(c=>c/255),max=Math.max(r,g,b),min=Math.min(r,g,b),d=max-min,h=0;if(d){h=max===r?((g-b)/d)%6:max===g?(b-r)/d+2:(r-g)/d+4;h=(h*60+360)%360;}return [h,max?d/max:0,max]}
function rgb(h,s,v){let c=v*s,x=c*(1-Math.abs((h/60)%2-1)),m=v-c;let a=h<60?[c,x,0]:h<120?[x,c,0]:h<180?[0,c,x]:h<240?[0,x,c]:h<300?[x,0,c]:[c,0,x];return a.map(n=>Math.round((n+m)*255))}
function alt(s,p,i){if(i===0)return p;let [h,sa,v]=hsv(p);
 switch(s){
 case 0: // Morfex: obsidian/crimson, bright cyan energy becomes amber.
  if(h>160&&h<200&&sa>.21)return rgb(38,.8,v);
  if(h>225&&h<310&&sa>.25)return rgb(350,Math.min(.85,sa+.17),v*.92);
  return rgb(225,.12,v*.72);
 case 1: // Ursarok: black fur, golden ooze.
  if(h>48&&h<100&&sa>.55)return rgb(43,Math.max(.65,sa),v);
  return rgb(235,.18,.07+v*.55);
 case 2: // Solraith: midnight-blue shroud, silver highlights.
  if(h>25&&h<70&&sa>.25)return rgb(210,.14,v);
  return rgb(220,.12+.52*(1-v),.04+v*.8);
 case 3: // Tiderook: sapphire with gold mineral plates.
  if(h>85&&h<210&&sa>.20)return rgb(215,Math.min(.93,sa+.16),v);
  return rgb(42,.62,v*.95);
 case 4: // Veyrion: black/navy feathers, violet lightning.
  if(h>165&&h<222&&sa>.25)return rgb(275,.67,v);
  if(h>220&&h<260&&sa>.3)return rgb(240,.25,v*.65);
  if(h>25&&h<60)return rgb(40,sa*.75,v);
  return rgb(238,.12,v*.8);
 case 5: // Cindervex: charcoal exoskeleton, blue flame.
  if(h>12&&h<65&&sa>.58&&v>.7)return rgb(200+.12*(h-30)*10,.86-.4*Math.max(0,(v-.85)/.15),v);
  return rgb(230,.12+.12*sa,v*.82);
 }
 return rgb((h+125)%360,Math.max(.30,sa),v);
}
function rgb555(p){let [r,g,b]=p.map(v=>Math.round(v*31/255));return r|(g<<5)|(b<<10)}
let rows=[];for(let s=0;s<dirs.length;s++){let v=[];for(let name of views){let p=pal(path.join(base,dirs[s],name+'.png'));v.push([p.map(rgb555),p.map((c,i)=>rgb555(alt(s,c,i)))]);}rows.push(v);}
const line=a=>'{'+a.map(x=>'0x'+x.toString(16).padStart(4,'0')).join(',')+'}';
let out='#include "bb.h"\n/* Generated RGB555 palettes; index zero retains its source value. */\nconst uint16_t bb_palettes[BB_SPECIES_COUNT][4][2][16] = {\n'+rows.map(s=>'{'+s.map(v=>'{'+v.map(line).join(',')+'}').join(',\n')+'}').join(',\n')+'\n};\n';
fs.writeFileSync(path.join(__dirname,'bb_palettes.c'),out);
console.log('Generated '+dirs.length*4+' regular and '+dirs.length*4+' Bond Color palettes.');
