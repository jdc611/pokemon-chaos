#include "fusion/core.h"
#include "constants/species.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned randomIndex(unsigned bound, void *ctx) { unsigned n=*(unsigned*)ctx; assert(n<bound); return n; }
static unsigned effect(uint8_t a,uint8_t d,void *ctx) { (void)a;(void)ctx; return d==2||d==4?2:d==3?0:4; }
static bool knownSpecies(uint16_t species, void *ctx) {
 const uint16_t *known=ctx;
 for(size_t i=0;i<FUSION_MAX_PARENTS;i++) if(species==known[i]) return true;
 return false;
}
static struct FusionIndividual parent(uint32_t id,uint16_t species,uint8_t level)
{ return (struct FusionIndividual){id,species,15,level,true,false}; }
int main(void) {
 size_t n, i, j; struct FusionResult result;
 const struct FusionRecipe *recipes=FusionRecipeTable(&n); assert(n==49);
 for(i=0;i<n;i++) {
   uint16_t known[FUSION_MAX_PARENTS]={0};
   assert(FusionRecipeKnownMask(&recipes[i],knownSpecies,known)==0);
   known[0]=recipes[i].parents[0];
   assert(FusionRecipeKnownMask(&recipes[i],knownSpecies,known)==(recipes[i].parents[0]==recipes[i].parents[1] ? 3 : 1));
   known[1]=recipes[i].parents[1];
   assert(FusionRecipeKnownMask(&recipes[i],knownSpecies,known)==3);
   for(j=2;j<recipes[i].count;j++) {
      known[j]=recipes[i].parents[j];
      assert(FusionRecipeKnownMask(&recipes[i],knownSpecies,known)==((1u<<(j+1))-1));
   }
 }
 struct FusionRecipe duplicate={SPECIES_DREADDON,2,{SPECIES_AGGRON,SPECIES_AGGRON,0}};
 uint16_t knownOne[FUSION_MAX_PARENTS]={SPECIES_AGGRON};
 assert(FusionRecipeKnownMask(&duplicate,knownSpecies,knownOne)==3);
 assert(FusionRecipeKnownMask(NULL,knownSpecies,knownOne)==0);
 for(i=0;i<n;i++) {
   struct FusionIndividual party[6]={{0}},original[6];
   const struct FusionRecipe *r=&recipes[i];
   size_t slots[FUSION_MAX_PARENTS]={0},count=r->count+1;
   for(j=0;j<r->count;j++) slots[j]=r->count-1-j;
   for(j=0;j<r->count;j++) party[j]=parent(j+1,r->parents[j],40+j);
   party[r->count]=parent(99,SPECIES_CINDLET,50);
   
   memcpy(original,party,sizeof(party));
   assert(FusionCommitModel(party,&count,slots,r->count,true,false,100,&result)==FUSION_CANCELLED);
   assert(!memcmp(party,original,sizeof(party)));
   party[0].activeVictories=14;
   assert(FusionCommitModel(party,&count,slots,r->count,true,true,100,&result)==FUSION_NOT_ELIGIBLE);
   party[0].activeVictories=15;
   if(r->count>=3 || r->output==SPECIES_OMNIMIKO || r->output==SPECIES_TRIAVON_ASCENDANT) assert(FusionCommitModel(party,&count,slots,r->count,false,true,100,&result)==FUSION_LOCKED);
   assert(FusionCommitModel(party,&count,slots,r->count,true,true,100,&result)==FUSION_OK);
   assert(count==2 && party[0].species==r->output && party[0].level==40 && party[1].identity==99 && party[0].activeVictories==0);
 }
 struct FusionIndividual five[6]={parent(1,SPECIES_OCULYRA,44),parent(2,SPECIES_ECHORYN,45),parent(3,SPECIES_OLFACTYR,46),parent(4,SPECIES_GUSTAVORE,47),parent(5,SPECIES_SENSARITH,48),parent(6,SPECIES_CINDLET,50)};
 size_t fiveSlots[5]={4,2,0,3,1}; size_t fiveCount=6;
 assert(FusionCommitModel(five,&fiveCount,fiveSlots,4,true,true,7,&result)==FUSION_BAD_COUNT);
 five[4].species=SPECIES_DREADDON;
 assert(FusionCommitModel(five,&fiveCount,fiveSlots,5,true,true,7,&result)==FUSION_NO_RECIPE);
 five[4].species=SPECIES_SENSARITH;
 fiveSlots[0]=1;
 assert(FusionCommitModel(five,&fiveCount,fiveSlots,5,true,true,7,&result)==FUSION_DUPLICATE);
 assert(fiveCount==6 && five[4].species==SPECIES_SENSARITH);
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
 puts("PASS: 49 registered recipes, eligibility, cancellation, party preservation, victory counts, and custom mechanic helpers.");
}
