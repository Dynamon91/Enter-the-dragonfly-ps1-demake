#include <assert.h>
#include <stdio.h>
#include "fall109.h"
typedef struct {int level,none;} Floor;
static int floor(void*c,int x,int z,int ref,int lim){(void)x;(void)z;Floor*f=c;int d=f->level-ref;return !f->none&&d>=-lim&&d<=lim?f->level:NO_FLOOR109;}
int main(void){int cases=0;for(int h=-10000;h<=10000;h+=1000){for(int g=0;g<2;g++){
 Floor f={h,0};Vertical109 p={h,h,0,1};assert(vertical109(&p,0,0,0,0,floor,&f)==STEP109&&p.y==h&&p.grounded);
 assert(vertical109(&p,0,0,1,g,floor,&f)==STEP109&&!p.grounded&&p.y<h);int land=0;for(int i=0;i<200&&!land;i++){int r=vertical109(&p,0,0,0,g,floor,&f);assert(r!=VOID109);if(r==LAND109)land=1;}assert(land&&p.grounded&&p.y==h);cases++;
 for(int d=120;d<=1300;d+=20){f.level=h+d;p=(Vertical109){h,h,0,1};int r=STEP109;for(int i=0;i<250&&r==STEP109;i++)r=vertical109(&p,0,0,0,g,floor,&f);assert(r==(d>=LONG109?LONG_LAND109:LAND109)&&p.y==h+d&&p.grounded&&p.vy==0);cases++;}
 f.none=1;p=(Vertical109){h,h,0,1};int r=STEP109;for(int i=0;i<250&&r==STEP109;i++)r=vertical109(&p,0,0,0,g,floor,&f);assert(r==VOID109&&!p.grounded&&p.y-h>=DROP109);cases++;
 }}printf("%d jump, lower-platform and void cases passed\n",cases);return 0;}
