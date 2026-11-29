#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef unsigned char U8;typedef unsigned int U32;
#include "progress33.h"
#include "workprint38.h"
static unsigned seed=12345;
static unsigned rnd(void){return seed=1664525u*seed+1013904223u;}
static void reject(Progress33*p){Progress33 old=*p;const WpReady38 ready={0x3fffffffu,31};assert(!progress_valid95(p));for(int i=0;i<30;i++)assert(wp_check38(p,&ready,WP38_LEVEL,i)==WP38_INVALID);for(int i=0;i<5;i++)assert(wp_check38(p,&ready,WP38_BOSS,i)==WP38_INVALID);assert(!progress_take33(p,0));assert(!progress_visit33(p,0));assert(!progress_boss33(p,2));assert(!memcmp(&old,p,sizeof old));}
int main(void){unsigned sequences=0,attempts=0,corrupt=0;for(int mode=0;mode<2;mode++)for(unsigned run=0;run<128;run++){Progress33 p={0};progress_reset33(&p,mode);unsigned cap=mode?120:90;int ids[120];for(unsigned i=0;i<cap;i++)ids[i]=i;for(unsigned i=cap-1;i;i--){unsigned j=rnd()%(i+1);int tmp=ids[i];ids[i]=ids[j];ids[j]=tmp;}for(unsigned i=0;i<cap;i++){assert(progress_valid95(&p)&&progress_take33(&p,ids[i]));assert(p.count==i+1&&!progress_take33(&p,ids[i]));attempts+=2;}assert(progress_valid95(&p)&&!progress_take33(&p,cap));for(int i=0;i<32;i++)assert(progress_visit33(&p,i)==(mode||i<=8));for(int i=0;i<5;i++)assert(progress_boss33(&p,i)==(mode||i==2));assert(progress_valid95(&p));sequences++;}
 for(int mode=0;mode<2;mode++)for(unsigned bit=0;bit<120;bit++){Progress33 p={0};progress_reset33(&p,mode);p.caught[bit>>3]^=1u<<(bit&7);reject(&p);corrupt++;}for(unsigned v=1;v<256;v++){Progress33 p={0};progress_reset33(&p,0);p.count=v;reject(&p);corrupt++;}for(unsigned bit=0;bit<32;bit++){if(bit>=9){Progress33 p={0};progress_reset33(&p,0);p.visited=1u<<bit;reject(&p);corrupt++;}}for(unsigned bit=0;bit<8;bit++)if(bit!=2){Progress33 p={0};progress_reset33(&p,0);p.bosses=1u<<bit;reject(&p);corrupt++;}Progress33 p={0};p.mode=2;reject(&p);corrupt++;assert(!progress_valid95(0)&&!progress_take33(0,0)&&!progress_visit33(0,0)&&!progress_boss33(0,0)&&!progress_has33(0,0));progress_reset33(0,0);printf("%u complete ledger permutations, %u reward attempts, %u corrupt states rejected without mutation\n",sequences,attempts,corrupt);return 0;}
