#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "talk60.h"
static void seed(Talk60*t,unsigned mask){reset60(t);for(unsigned i=0;i<6;i++)put60(t->flags[0],caught93[i],!!(mask&(1u<<i)));}
int main(void){unsigned cases=0,new_awards=0,blocked=0;for(unsigned mask=0;mask<64;mask++)for(int script=0;script<6;script++)for(int concurrent=0;concurrent<2;concurrent++){
 Talk60 t;seed(&t,mask);t.greeted[script/2]=script%2;assert(begin60(&t,script/2));assert(t.script==script&&!t.rewards);assert(caught_count93(&t)==__builtin_popcount(mask));if(concurrent)put60(t.flags[0],200,1);
 unsigned live=mask|(concurrent?1u:0u),expected=live;int ok=1,delta=0;
 if(script==0){delta=!(live&32u);expected|=32u;}
 if(script==1){delta=!(live&8u);expected|=8u;}
 if(script==3){delta=!(live&8u);delta+=!(live&32u);ok=delta<=1;expected|=40u;}
 if(script==4){ok=!!(live&8u);}
 if(script==5){ok=!!(live&2u);}
 unsigned char prior[2][128];memcpy(prior,t.flags,sizeof prior);assert(!advance60(&t)&&!active60(&t)&&!t.pending);if(!ok){assert(!memcmp(prior,t.flags,sizeof prior)&&!t.rewards);blocked++;}else{assert(t.rewards==delta);assert(caught_count93(&t)==__builtin_popcount(expected));for(unsigned i=0;i<6;i++)assert(flag60(t.flags[0],caught93[i])==!!(expected&(1u<<i)));assert(flag60(t.flags[0],22)==(script==2||script==3));new_awards+=delta;}
 cases++;}
 Talk60 t;reset60(&t);assert(begin60(&t,0));assert(!advance60(&t)&&t.rewards==1);t.greeted[0]=0;assert(begin60(&t,0));assert(!advance60(&t)&&t.rewards==1);assert(caught_count93(&t)==1);
 unsigned char flags[128]={0};for(int i=-32;i<1056;i++){put60(flags,i,1);assert(flag60(flags,i)==(i>=0&&i<1024));}assert(!flag60(0,0));put60(0,0,1);t.script=6;assert(!active60(&t)&&!advance60(&t)&&!begin60(&t,0));
 printf("%u transactions, %u new award events, %u invalid transactions blocked; replay and 1088 flag indices passed\n",cases,new_awards,blocked);return 0;}
