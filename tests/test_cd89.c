#include <assert.h>
#include <stdio.h>
#include "cd_quad83.h"
static unsigned starts,syncs,tick;
static int begin(void*c,uint32_t l,uint32_t n,uint8_t*p,uint32_t t){(void)c;(void)l;(void)n;(void)p;(void)t;starts++;return 1;}
static int poll(void*c,uint32_t t){(void)c;(void)t;return 1;}
static int sync(void*c,uint32_t l,uint32_t n,uint8_t*p){(void)c;(void)l;(void)n;(void)p;syncs++;return 1;}
static uint32_t clockf(void*c){(void)c;return tick++;}
static const BusOps80 ops={0,begin,poll,sync,clockf,0};
#ifdef ETD_B80_TEST_PSX_RAM
static uint8_t* addr(unsigned seg,unsigned mirror,unsigned off){static const uintptr_t s[]={0,0x80000000u,0xa0000000u};return (uint8_t*)(s[seg]+mirror*0x200000u+off);}
int main(void){unsigned cases=0,conflicts=0;for(unsigned sa=0;sa<3;sa++)for(unsigned ma=0;ma<4;ma++)for(unsigned sb=0;sb<3;sb++)for(unsigned mb=0;mb<4;mb++)for(unsigned delta=0;delta<8;delta++)for(unsigned a=0;a<4;a++)for(unsigned b=0;b<4;b++)if(a!=b){Quad83 d;assert(quad83_init(&d,&ops));uint8_t*p=addr(sa,ma,0x10000),*q=addr(sb,mb,0xf000+delta*0x800);int overlap=(delta>=1&&delta<6);assert(quad83_begin(&d,a,1,4,p)==1);assert(quad83_begin(&d,b,10,2,q)==(overlap?-1:1));if(overlap){assert(!quad83_foreground(&d,30,2,q));conflicts++;}assert(!d.fault);cases++;}
 assert(!starts&&!syncs);for(unsigned s=0;s<3;s++)for(unsigned m=0;m<4;m++){assert(b80_valid(0,1,addr(s,m,0x1ff800)));assert(!b80_valid(0,2,addr(s,m,0x1ff800)));assert(b80_valid(0,32,addr(s,m,0x1f0000)));assert(!b80_valid(0,32,addr(s,m,0x1f0001)));}
 assert(!b80_valid(0,1,(void*)0x1f800000u));assert(!b80_valid(0,1,(void*)0x1f801000u));assert(!b80_valid(0,1,(void*)0xc0010000u));assert(!b80_valid(0,1,0));assert(!b80_valid(B80_LIMIT-1,2,(void*)0x80010000u));printf("%u cross-channel alias cases, %u conflicts blocked, 48 mirror boundary checks passed\n",cases,conflicts);return 0;}
#else
static uint8_t buf[4][65536],fg[2048];
int main(void){Quad83 d;assert(quad83_init(&d,&ops));for(unsigned i=0;i<4;i++)assert(quad83_begin(&d,i,100+i*32,32,buf[i])==1);assert(!quad83_foreground(&d,1,1,buf[1]));assert(quad83_pump(&d)==0);assert(quad83_foreground(&d,1,1,fg));unsigned released=0;for(unsigned t=0;t<100;t++){assert(quad83_pump(&d)==0);unsigned active=0;for(unsigned i=0;i<4;i++){active+=d.q[i].active;if(!(released&(1u<<i))&&quad83_poll(&d,i)==1)released|=1u<<i;}assert(active<=1);if(released==15)break;}assert(released==15&&starts==16&&syncs==1);assert(quad83_begin(&d,0,1,1,buf[1])==1);puts("Four-channel scheduling: 16 bursts, one physical owner, foreground read and terminal reuse passed");return 0;}
#endif
