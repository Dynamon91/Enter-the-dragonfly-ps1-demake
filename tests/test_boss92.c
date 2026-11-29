#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "boss75.h"
static unsigned seed=12345;
static unsigned rnd(void){return seed=seed*1664525u+1013904223u;}
int main(void){unsigned hits=0,ticks=0,wins=0,rejected=0;for(unsigned run=0;run<256;run++){Boss75 b;boss_reset75(&b);for(unsigned t=0;t<20000&&!b.won;t++){assert(boss_valid92(&b));int breath=(int)(rnd()>>24)%5-1;Boss75 before=b;int allowed=!b.cooldown&&breath>=0&&breath<=2&&((b.phase==BOSS_SHIELD75&&breath==b.stage)||b.phase==BOSS_EXPOSED75||(b.phase==BOSS_STUCK75&&breath==2));int hit=boss_attack75(&b,breath);assert(hit==allowed);if(!hit){assert(!memcmp(&b,&before,sizeof b));rejected++;}hits+=hit;int event=boss_tick75(&b);assert(event>=0&&event<=3);ticks++;}assert(b.won&&boss_valid92(&b));assert(flagboss75(&b,52)&&flagboss75(&b,53)&&flagboss75(&b,199)&&flagboss75(&b,102)&&flagboss75(&b,103)&&flagboss75(&b,562));Boss75 done=b;for(int k=0;k<100;k++){assert(!boss_attack75(&b,k%3)&&!boss_tick75(&b));assert(!memcmp(&b,&done,sizeof b));}wins++;}
assert(hits==256*48);printf("%u victories, %u accepted hits, %u ticks, %u rejected attacks; victory immutable\n",wins,hits,ticks,rejected);
unsigned invalid=0;for(int field=0;field<9;field++)for(int val=0;val<2;val++){Boss75 b;boss_reset75(&b);int bad=val?INT_MAX:INT_MIN;switch(field){case 0:b.stage=bad;break;case 1:b.hp=bad;break;case 2:b.shield=bad;break;case 3:b.phase=bad;break;case 4:b.tick=bad;break;case 5:b.cooldown=bad;break;case 6:b.invuln=-1;break;case 7:b.hitnotice=bad;break;case 8:b.won=bad;break;}Boss75 before=b;assert(!boss_valid92(&b)&&!boss_attack75(&b,0)&&!boss_tick75(&b));assert(!memcmp(&b,&before,sizeof b));invalid++;}
Boss75 b;boss_reset75(&b);for(int n=-32;n<1056;n++){Boss75 before=b;setboss75(&b,n);assert(flagboss75(&b,n)==(n>=0&&n<1024));if(n<0||n>=1024)assert(!memcmp(&b,&before,sizeof b));}assert(!boss_tick75(0)&&!boss_attack75(0,0)&&!flagboss75(0,0));setboss75(0,0);boss_reset75(0);printf("%u invalid state cases, 1088 flag indices and null checks passed\n",invalid);return 0;}
