#include "relay_draw.h"
#include "../world/field.h"
#include <string.h>
/* Small original 5x7 display lettering. Each column stores seven pixels. */
static const uint8_t letters[36][5]={
 {0x7e,9,9,9,0x7e},{0x7f,0x49,0x49,0x49,0x36},{0x3e,0x41,0x41,0x41,0x22},{0x7f,0x41,0x41,0x22,0x1c},
 {0x7f,0x49,0x49,0x49,0x41},{0x7f,9,9,9,1},{0x3e,0x41,0x49,0x49,0x7a},{0x7f,8,8,8,0x7f},{0,0x41,0x7f,0x41,0},{0x20,0x40,0x41,0x3f,1},
 {0x7f,8,0x14,0x22,0x41},{0x7f,0x40,0x40,0x40,0x40},{0x7f,2,0xc,2,0x7f},{0x7f,4,8,0x10,0x7f},{0x3e,0x41,0x41,0x41,0x3e},{0x7f,9,9,9,6},
 {0x3e,0x41,0x51,0x21,0x5e},{0x7f,9,0x19,0x29,0x46},{0x46,0x49,0x49,0x49,0x31},{1,1,0x7f,1,1},{0x3f,0x40,0x40,0x40,0x3f},{0x1f,0x20,0x40,0x20,0x1f},
 {0x7f,0x20,0x18,0x20,0x7f},{0x63,0x14,8,0x14,0x63},{3,4,0x78,4,3},{0x61,0x51,0x49,0x45,0x43},
 {0x3e,0x51,0x49,0x45,0x3e},{0,0x42,0x7f,0x40,0},{0x62,0x51,0x49,0x49,0x46},{0x22,0x41,0x49,0x49,0x36},{0x18,0x14,0x12,0x7f,0x10},{0x2f,0x49,0x49,0x49,0x31},{0x3e,0x49,0x49,0x49,0x32},{1,0x71,9,5,3},{0x36,0x49,0x49,0x49,0x36},{0x26,0x49,0x49,0x49,0x3e}
};
static const char *const abilities[]={"","Bulwark","Edge","Instinct","Venom","Spectral","Radiance","Tidal Wave","Tidal Barrier","Storm","Overcharge","Ember","Cannon"};
static const char *const statnames[]={"HP","Attack","Defense","Sp.Attack","Sp.Defense","Speed"};
static const char *const hub[]={"Continue story","Partner build","New move choice","Learned moves","Instincts","Accessory","Practice battle","Return to field"};
static uint8_t *rf;
static uint16_t *rp;
static const uint8_t *ra;
static void rect(int x,int y,int w,int h,unsigned c){for(int yy=y;yy<y+h&&yy<160;yy++)if(yy>=0)for(int xx=x;xx<x+w&&xx<240;xx++)if(xx>=0)rf[yy*240+xx]=c;}
static void label(int x,int y,const char *s,unsigned c){for(;*s&&x<235;s++,x+=6){unsigned ch=*s;if(ch>='a'&&ch<='z')ch-=32;const uint8_t *g=ch>='A'&&ch<='Z'?letters[ch-'A']:ch>='0'&&ch<='9'?letters[ch-'0'+26]:0;for(int i=0;i<5;i++){unsigned bits=g?g[i]:ch=='-'?8:ch=='.'&&i==2?64:ch==':'&&i==2?0x24:ch=='/'?(1u<<(5-i)):ch=='>'?(1u<<i)|(1u<<(6-i)):ch=='+'?(i==2?0x1c:8):ch=='!'&&i==2?0x5f:0;for(int j=0;j<7;j++)if((bits>>j)&1)rect(x+i,y+j,1,1,c);}}}
static void num(int x,int y,unsigned n,unsigned c){char s[6];unsigned h=0;do{s[h++]='0'+n%10;n/=10;}while(n&&h<5);for(unsigned i=0;i<h/2;i++){char t=s[i];s[i]=s[h-1-i];s[h-1-i]=t;}s[h]=0;label(x,y,s,c);}
static void line(int y,const char *s,int selected){if(selected)rect(5,y-2,132,12,4);label(8,y,s,selected?6:5);}
static void sprite(const BBPartner *p,int back,int x,int y,unsigned slot){unsigned pal=16+slot*16;const uint16_t *colors=bb_palette(p,back);for(unsigned i=0;i<16;i++)rp[pal+i]=colors[i];const uint8_t *src=ra+(p->species*4+p->mod_on*2+!!back)*2048;for(int j=0;j<64;j++)for(int i=0;i<64;i++){unsigned n=src[j*32+i/2]>>(i%2*4)&15;if(n&&x+i>=0&&x+i<240&&y+j>=0&&y+j<160)rf[(y+j)*240+x+i]=pal+n;}}
static void typing(const BBPartner *p,int x,int y){label(x,y,bb_affinity_name(bb_type(p,0)),6);if(bb_type(p,1))label(x,y+10,bb_affinity_name(bb_type(p,1)),6);}
static void fighter(const BBFighter *f,int back,int x,int y,unsigned slot,unsigned tick,int selected){if(selected)rect(x,y-9,64,2,6);label(x,y-7,bb_species[f->partner->species].name,5);rect(x,y+1,60,3,2);rect(x,y+1,60*f->hp/f->max_hp,3,7);if(f->hp)sprite(f->partner,back,x,y+5-(tick%2),slot);else label(x+6,y+30,"DOWN",8);}
static void moveinfo(unsigned m,int x,int y){if(m>=BB_MOVE_COUNT)return;const BBMove *v=&bb_moves[m];label(x,y,v->name,6);label(x,y+10,bb_affinity_name(v->type),5);label(x,y+20,v->category==BB_PHYSICAL?"Physical":v->category==BB_SPECIAL?"Special":"Status",5);label(x,y+30,"Power",5);num(x+40,y+30,v->power,6);label(x,y+40,"Acc",5);num(x+40,y+40,v->accuracy,6);const char *tag[]={"Contact","Slash","Punch","Bite","Projectile","Sound","Heal","Guard","Priority","Multi-hit","Slow","Recoil"};int py=y+51;for(unsigned i=0;i<12;i++)if(v->tags&(1u<<i)){if(py>138)break;label(x,py,tag[i],7);py+=9;}}
void relay_draw(const BBRelay *r,uint8_t *frame,uint16_t *palette,const uint8_t *sprites,unsigned tick){
 rf=frame;rp=palette;ra=sprites;const uint16_t ui[]={0x0842,0x10a5,0x1ce8,0x254b,0x356c,0x7fff,0x53df,0x43d0,0x35df}; memcpy(rp,ui,sizeof(ui));memset(rf,1,240*160);rect(0,0,240,20,0);rect(0,20,240,1,6);label(8,7,"BONDBOUND",6);label(145,7,"PARTNER LINK",5);rect(0,147,240,13,0);
 const BBPartner *p=&r->c.player;BBOffer o;
 if(r->screen==R_CHOOSE){BBPartner q;bb_init(&q,r->rng,1,r->cursor);label(8,25,"CHOOSE YOUR PARTNER",5);unsigned start=(r->cursor/6)*6;for(unsigned i=start;i<BB_SPECIES_COUNT&&i<start+6;i++)line(40+(i-start)*15,bb_species[i].name,r->cursor==i);sprite(&q,0,160,40,0);typing(&q,155,112);for(unsigned i=0;i<BB_FIELD_COUNT;i++)if(bb_field_skills(&q)&(1u<<i)){label(144,136,bb_field_names[i],7);break;}label(8,151,"A BOND   B BACK",6);return;}
 if(r->screen==R_ERROR){label(8,40,"SAVE COULD NOT BE READ",8);label(8,56,"NO PROGRESS WAS OVERWRITTEN",5);label(8,151,"B RETURN",5);return;}
 if(r->screen==R_BATTLE){const BBBattle *b=&r->e.battle;rect(0,21,240,91,3);
  unsigned target=r->target;if(!b->side[1][target].hp&&b->count[1]==2)target^=1;
  const BBFighter *attacker=&b->side[0][0],*defender=&b->side[1][target];
  rect(138,0,102,20,0);label(138,2,bb_affinity_name(bb_type(defender->partner,0)),6);
  label(138,11,bb_affinity_name(bb_type(defender->partner,1)),6);
  if(attacker->wave)label(78,11,"WAVE",7);
  for(unsigned s=0;s<2;s++)for(unsigned i=0;i<b->count[s];i++){int x=b->count[s]==2?(s?119+57*i:1+57*i):(s?164:17);int y=s?31:44;fighter(&b->side[s][i],!s,x,y,s*2+i,tick,s&&i==target);}
  rect(0,115,240,32,0);for(unsigned i=0;i<4;i++){int x=7+(i/2)*118,y=118+(i%2)*14;if(i==r->cursor)rect(x-2,y-1,115,12,4);unsigned m=p->moves[i];label(x,y,bb_moves[m].name,i==r->cursor?6:5);
   if(m&&bb_moves[m].category!=BB_STATUS){unsigned eff=bb_move_effectiveness(attacker,defender,m);int cx=x+99;
    if(!eff)label(cx-2,y,"X",8);
    else if(eff==16)rect(cx-1,y+3,6,1,5);
    else {int top=eff>16?y:y+6,dir=eff>16?1:-1;unsigned c=eff>16?7:8;
     for(int j=0;j<4;j++){rect(cx-j,top+j*dir,2*j+1,1,c);}rect(cx-1,y+1,3,5,c);}
   }}
  label(8,151,"A ACT  D-PAD TARGET  B RETREAT",5);return;}
 if(r->screen==R_BRIEF){unsigned i=r->c.checkpoint;label(8,34,relay_chapters[i],6);label(8,54,relay_story[i],5);label(8,74,bb_campaign_battle_party(i)==2?"Two partners on each side":"One partner on each side",7);if(i==2||i==7)sprite(&r->c.friend_partner,0,160,75,0);else if(i==4)sprite(&r->c.ally,0,160,75,0);else if(i==1||i==5||i==6)sprite(&r->c.rival,0,160,75,0);label(8,151,"A BEGIN  B BACK",6);return;}
 if(r->screen==R_RESULT){label(8,38,r->notice,6);sprite(p,0,89,53,0);label(8,126,"Level",5);num(47,126,p->level,6);label(104,126,"Bond",5);num(137,126,p->bond,6);label(8,151,"A CONTINUE",6);return;}
 if(r->screen==R_HUB){for(unsigned i=0;i<8;i++)line(27+i*14,i==0&&r->site==R_SITE_SERVICE?"Find next story site":hub[i],i==r->cursor);sprite(p,0,161,30,0);label(145,98,bb_species[p->species].name,6);label(145,110,"Lv",5);num(162,110,p->level,6);label(187,110,"Bond",5);num(217,110,p->bond,6);label(145,122,r->c.checkpoint<8?relay_chapters[r->c.checkpoint]:"Story complete",7);label(145,134,bb_campaign_battle_party(r->c.checkpoint)==2?"Paired battle":"Solo battle",5);}
 else if(r->screen==R_BUILD){for(unsigned i=0;i<6;i++){line(26+i*13,statnames[i],i==r->cursor);num(79,26+i*13,bb_stat(p,i),6);num(113,26+i*13,p->training[i],7);}line(104,"Modification",r->cursor==6);line(117,"Bond color",r->cursor==7);label(8,133,"Points",5);num(55,133,bb_training_left(p),6);sprite(p,0,168,30,0);typing(p,143,99);label(143,120,abilities[bb_ability(p)],6);label(143,132,p->mod_on?"Mod on":p->mod_unlocked?"Mod off":"Mod unlock Lv",5);if(!p->mod_unlocked)num(225,132,p->mod_unlock_level,7);}
 else if(r->screen==R_DRAFT){label(8,26,"MOVE DRAFT",6);if(bb_move_offer(p,&o)==BB_OK){line(43,bb_moves[o.move[0]].name,r->cursor==0);line(58,bb_moves[o.move[1]].name,r->cursor==1);moveinfo(o.move[r->cursor],144,40);}else{label(8,45,"Next move at level",5);num(127,45,p->next_move_level,6);}}
 else if(r->screen==R_SLOT){label(8,27,"REPLACE AN ACTIVE SLOT",6);for(unsigned i=0;i<4;i++)line(45+i*18,bb_moves[p->moves[i]].name,i==r->cursor);unsigned m=r->choice;if(r->source==R_DRAFT&&bb_move_offer(p,&o)==BB_OK)m=o.move[r->choice];moveinfo(m,145,41);}
 else if(r->screen==R_LIBRARY){label(8,26,"LEARNED MOVES",6);unsigned shown=0;for(unsigned i=1;i<BB_MOVE_COUNT;i++)if(p->learned&(1ull<<i)){if(i==r->cursor){shown=i;break;}}line(48,bb_moves[shown].name,1);label(8,66,"UP/DOWN TO BROWSE",5);moveinfo(shown,144,38);}
 else if(r->screen==R_INST){label(8,27,"INSTINCTS",6);if(r->cursor<2){if(bb_instinct_offer(p,&o)==BB_OK){line(47,relay_instincts[o.move[0]],r->cursor==0);line(62,relay_instincts[o.move[1]],r->cursor==1);}else label(8,47,"No offer available",5);}else{unsigned n=r->cursor-2;label(8,47,n/BB_INST_COUNT?"SLOT TWO":"SLOT ONE",5);line(62,relay_instincts[n%BB_INST_COUNT],1);}label(8,92,"Equipped",6);label(8,105,relay_instincts[p->instincts[0]],5);label(8,118,relay_instincts[p->instincts[1]],5);}
 else if(r->screen==R_ITEMS){label(8,26,"ACCESSORY",6);for(unsigned i=0;i<BB_ITEM_COUNT;i++)line(42+i*17,relay_items[i],r->cursor==i);label(145,42,"Equipped",6);label(145,54,relay_items[p->item],5);}
 label(8,151,*r->notice?r->notice:r->screen==R_BUILD?"LEFT/RIGHT POINTS  A TOGGLE  B BACK":"A SELECT  B BACK",6);
}
