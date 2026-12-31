#include "fusion/core.h"
#include "constants/species.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned randomIndex(unsigned bound, void *ctx) { unsigned n=*(unsigned*)ctx; assert(n<bound); return n; }
static unsigned effect(uint8_t a,uint8_t d,void *ctx) { (void)a;(void)ctx; return d==2||d==4?2:d==3?0:4; }
static bool knownSpecies(uint16_t species, void *ctx) {
 const uint16_t *known=ctx;
 return species==known[0]||species==known[1]||species==known[2];
}
static struct FusionIndividual parent(uint32_t id,uint16_t species,uint8_t level)
{ return (struct FusionIndividual){id,species,15,level,true,false}; }
int main(void) {
 size_t n, i, j; struct FusionResult result;
 const struct FusionRecipe *recipes=FusionRecipeTable(&n); assert(n==40);
 for(i=0;i<n;i++) {
   uint16_t known[3]={0};
   assert(FusionRecipeKnownMask(&recipes[i],knownSpecies,known)==0);
   known[0]=recipes[i].parents[0];
   assert(FusionRecipeKnownMask(&recipes[i],knownSpecies,known)==(recipes[i].parents[0]==recipes[i].parents[1] ? 3 : 1));
   known[1]=recipes[i].parents[1];
   assert(FusionRecipeKnownMask(&recipes[i],knownSpecies,known)==3);
   if(recipes[i].count==3) {
      known[2]=recipes[i].parents[2];
      assert(FusionRecipeKnownMask(&recipes[i],knownSpecies,known)==7);
   }
 }
 struct FusionRecipe duplicate={SPECIES_DREADDON,2,{SPECIES_AGGRON,SPECIES_AGGRON,0}};
 uint16_t knownOne[]={SPECIES_AGGRON,0,0};
 assert(FusionRecipeKnownMask(&duplicate,knownSpecies,knownOne)==3);
 assert(FusionRecipeKnownMask(NULL,knownSpecies,knownOne)==0);
 for(i=0;i<n;i++) {
   struct FusionIndividual party[6]={{0}},original[6];
   const struct FusionRecipe *r=&recipes[i];
   size_t slots[3]={2,1,0},count=r->count+1;
   for(j=0;j<r->count;j++) party[j]=parent(j+1,r->parents[j],40+j);
   party[r->count]=parent(99,SPECIES_CINDLET,50);
   if(r->count==2) slots[0]=0;
   memcpy(original,party,sizeof(party));
   assert(FusionCommitModel(party,&count,slots,r->count,true,false,100,&result)==FUSION_CANCELLED);
   assert(!memcmp(party,original,sizeof(party)));
   party[0].activeVictories=14;
   assert(FusionCommitModel(party,&count,slots,r->count,true,true,100,&result)==FUSION_NOT_ELIGIBLE);
   party[0].activeVictories=15;
   if(r->count==3 || r->output==SPECIES_OMNIMIKO || r->output==SPECIES_TRIAVON_ASCENDANT) assert(FusionCommitModel(party,&count,slots,r->count,false,true,100,&result)==FUSION_LOCKED);
   assert(FusionCommitModel(party,&count,slots,r->count,true,true,100,&result)==FUSION_OK);
   assert(count==2 && party[0].species==r->output && party[0].level==40 && party[1].identity==99 && party[0].activeVictories==0);
 }
 struct FusionIndividual mimi[6]={parent(1,SPECIES_MIMIKO,42),parent(2,SPECIES_MIMIKO,40),parent(3,SPECIES_CINDLET,50)};
 mimi[0].fullyEvolved=false;mimi[1].fullyEvolved=false;
 const struct FusionIndividual *pair[2]={&mimi[0],&mimi[1]};
 assert(FusionPreview(pair,2,false,&result)==FUSION_LOCKED);
 assert(FusionPreview(pair,2,true,&result)==FUSION_OK && result.species==SPECIES_OMNIMIKO);
 pair[1]=&mimi[0];assert(FusionPreview(pair,2,true,&result)==FUSION_DUPLICATE);
 pair[1]=&mimi[2];assert(FusionPreview(pair,2,true,&result)==FUSION_NOT_ELIGIBLE);
 struct FusionIndividual p[6]={parent(1,SPECIES_AGGRON,50),parent(2,SPECIES_TYRANITAR,50)};
 size_t slots[3]={0,0,0}; n=2; assert(FusionCommitModel(p,&n,slots,2,true,true,3,&result)==FUSION_DUPLICATE);
 slots[1]=1; p[0].fullyEvolved=false; assert(FusionCommitModel(p,&n,slots,2,true,true,3,&result)==FUSION_NOT_ELIGIBLE);
 p[0].fullyEvolved=true;p[0].level=39;assert(FusionCommitModel(p,&n,slots,2,true,true,3,&result)==FUSION_NOT_ELIGIBLE);
 p[0].level=50;p[0].egg=true;assert(FusionCommitModel(p,&n,slots,2,true,true,3,&result)==FUSION_NOT_ELIGIBLE);
 p[0].egg=false;p[0].species=SPECIES_CINDLET;assert(FusionCommitModel(p,&n,slots,2,true,true,3,&result)==FUSION_NO_RECIPE);
 p[0].activeVictories=0;FusionRecordVictory(&p[0],true,false);FusionRecordVictory(&p[0],false,true);assert(p[0].activeVictories==0);
 FusionRecordVictory(&p[0],true,true);assert(p[0].activeVictories==1);
 uint8_t types[]={1,2,3,4};unsigned index=0;
 assert(FusionAdaptiveType(1,1,types,4,true,effect,NULL)==2);
 assert(FusionAdaptiveType(4,1,types,4,true,effect,NULL)==4);
 assert(FusionAdaptiveType(1,4,types,4,true,effect,NULL)==4);
 assert(FusionAdaptiveType(1,1,types,4,false,effect,NULL)==0);
 assert(FusionAdaptiveType(4,9,types,4,true,effect,NULL)==0);
  int8_t stage=5;assert(FusionWinterbloom(true,16,16,&stage)&&stage==6);assert(FusionWinterbloom(true,16,16,&stage)&&stage==6);
 assert(!FusionWinterbloom(false,16,16,&stage));assert(!FusionWinterbloom(true,1,16,&stage));
 assert(FusionHasStab(12,5,17,true,12,false));assert(!FusionHasStab(3,5,17,true,12,false));
 assert(FusionHasStab(3,5,17,false,12,true));assert(!FusionHasStab(12,5,17,false,12,false));
 assert(FusionWeatherPercent(true,true)==120&&FusionWeatherPercent(true,false)==100&&FusionWeatherPercent(false,true)==100);
 uint8_t pulse[]={1,2,3,4,5,6,7,8,9,11,12,13,14,15,16,17,18,19};
 for(index=0;index<sizeof(pulse);index++)assert(FusionChaosPulseType(pulse,sizeof(pulse),randomIndex,&index)==pulse[index]);
 puts("PASS: 40 registered recipes, eligibility, cancellation, party preservation, victory counts, and custom mechanic helpers.");
}
