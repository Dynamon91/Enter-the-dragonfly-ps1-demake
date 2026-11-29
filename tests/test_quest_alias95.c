#include <assert.h>
#include <stdio.h>
#include "quest_io83.h"
static const void* addr(unsigned seg,unsigned mirror,unsigned offset){static const uintptr_t bases[]={0,0x80000000u,0xa0000000u};return (const void*)(bases[seg]+mirror*0x200000u+offset);}
int main(void){unsigned n=0,blocked=0;for(unsigned a=0;a<3;a++)for(unsigned b=0;b<3;b++)for(unsigned m=0;m<4;m++)for(unsigned k=0;k<4;k++)for(unsigned off=0;off<8;off++){int expected=off>=2&&off<=5;/* base=0x10000, target=0xfe00 + off*256, length 256 */assert(q83_overlap(addr(a,m,0x10000),1024,addr(b,k,0xfe00+off*256),256)==expected);n++;blocked+=expected;}assert(q83_overlap((void*)0x801ff800u,4096,(void*)0x80010000u,16));printf("%u quest-output alias comparisons, %u overlapping physical spans rejected\n",n,blocked);return 0;}
