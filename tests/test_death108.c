#include <assert.h>
#include <string.h>
#include <stdio.h>
#include "death108.h"
#include "rewards107.h"
static Session72 s,prior;
static U72 rng=108;
static unsigned next(void){rng=rng*1664525u+1013904223u;return rng>>20;}
int main(void){unsigned successes=0,rejects=0;for(unsigned j=0;j<256;j++)for(U72 w=0;w<2;w++){
 B72 g[290]={0},b[90]={0},e[25]={0};U72 gs=0,bs=0;
 Live106 l={w?193:290,w?90:27,w?25:0,g,b,e,&gs,&bs,w?dojo_g107:hub_g107,w?dojo_b107:0};
 for(unsigned i=0;i<l.ng;i++){g[i]=next()%2;gs+=g[i]*l.gv[i];}
 for(unsigned i=0;i<l.nb;i++){b[i]=next()%3;if(b[i]==2)bs+=l.bv?l.bv[i]:1;}
 for(unsigned i=0;i<l.ne;i++)e[i]=next()%2;
 clear72(&s);s.world=w;s.visited=1u<<w;assert(capture106(&s,w,&l));prior=s;
 assert(!death108(&s,w,&l,1,0)&&!memcmp(&s,&prior,sizeof s));rejects++;
 assert(!death108(&s,w,&l,0,1)&&!memcmp(&s,&prior,sizeof s));rejects++;
 assert(!death108(&s,w^1,&l,0,0)&&!memcmp(&s,&prior,sizeof s));rejects++;
 gs++;assert(!death108(&s,w,&l,0,0)&&!memcmp(&s,&prior,sizeof s));gs--;rejects++;
 s.arrival=1;assert(!death108(&s,w,&l,0,0)&&s.arrival==1);s.arrival=0;rejects++;
 assert(death108(&s,w,&l,0,0)&&s.requested==w+1&&s.slot[w].gems==gs+bs);prior=s;
 assert(!death108(&s,w,&l,0,0)&&!memcmp(&s,&prior,sizeof s));rejects++;
 B72 g2[290],b2[90],e2[25];memcpy(g2,g,sizeof g);memcpy(b2,b,sizeof b);memcpy(e2,e,sizeof e);for(unsigned i=0;i<l.nb;i++)if(b2[i]==1)b2[i]=0;
 U72 og=gs,ob=bs;memset(g,0,sizeof g);memset(b,0,sizeof b);memset(e,0,sizeof e);gs=bs=0;s.requested=0;
 assert(restore106(&s,w,&l)&&gs==og&&bs==ob&&!memcmp(g,g2,sizeof g)&&!memcmp(b,b2,sizeof b)&&!memcmp(e,e2,sizeof e));successes++;
 }printf("%u respawn checkpoint/restore scenarios, %u invalid or repeated requests rejected\n",successes,rejects);return 0;}
