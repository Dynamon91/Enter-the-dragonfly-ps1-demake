#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include "portal73.h"
#include "session_journal76.h"
static Session72 s;
static B72 data[SLOT72_SIZE];
static U72 ref(U72 c,const B72*p,U72 n){while(n--){c^=*p++;for(unsigned j=0;j<8;j++)c=(c>>1)^(0xedb88320u&-(c&1u));}return c;}
int main(void){
 U72 seed=123456789;for(unsigned i=0;i<sizeof data;i++){seed=1664525u*seed+1013904223u;data[i]=(B72)(seed>>24);}
 assert(crc72((const B72*)"123456789",9)==0xcbf43926u);
 for(unsigned n=0;n<=sizeof data;n++){U72 v=ref(~0u,data,n);assert(crc72(data,n)==~v);assert(j76_crc(j76_crc(~0u,data,n/2),data+n/2,n-n/2)==v);assert(crc72_update(seed,data,n)==ref(seed,data,n));}
 puts("4097 lengths: one-shot, split-stream and arbitrary-seed CRC match reference");
 unsigned cases=0;for(int w=0;w<10;w++)for(int a=-1;a<=10;a++)for(int b=-1;b<=10;b++){clear72(&s);s.world=w;int va=a>=0&&a<10&&a!=w,vb=b>=0&&b<10&&b!=w;assert(request73(&s,a)==va);assert(request73(&s,b)==(vb&&(!va||a==b)));int expected=va?a:vb?b:-1;assert(pop73(&s)==expected);assert(!s.requested&&pop73(&s)==-1);cases++;}
 for(unsigned w=0;w<10;w++){clear72(&s);s.world=w;s.requested=w+1;assert(pop73(&s)==(int)w);}
 clear72(&s);s.requested=11;assert(!request73(&s,1)&&pop73(&s)==-1&&!s.requested);s.magic=0;s.requested=2;assert(!request73(&s,2)&&pop73(&s)==-1&&s.requested==2);assert(!unlocked73(&s,0));assert(!request73(0,2)&&pop73(0)==-1);
 printf("%u ordered request pairs, 10 same-world restore requests and invalid-state checks passed\n",cases);
 for(unsigned count=0;count<=100;count++)for(int i=-1;i<=9;i++){int ok=i>=0&&i<8&&count<=90&&count>=(unsigned)portals73[i].threshold;assert(unlocked_count73(count,i)==ok);}
 assert(nearportal73(520,150,0)==0&&nearportal73(521,0,0)==-1&&nearportal73(0,151,0)==-1&&nearportal73(400,0,400)==-1);assert(nearportal73(INT_MIN,INT_MAX,INT_MIN)==-1&&nearportal73(INT_MAX,INT_MIN,INT_MAX)==-1);assert(nearportal73(16000,0,0)==-1);
 clear72(&s);for(unsigned w=0;w<10;w++)assert(save72(&s,w,data,sizeof data,100,9));assert(total72(&s,1)==90&&unlocked73(&s,7));s.slot[0].bytes[4095]^=1;assert(total72(&s,1)==81);s.slot[0].bytes[4095]^=1;assert(save72(&s,0,data,sizeof data,100,10));assert(total72(&s,1)==91&&!unlocked73(&s,0));
 puts("1111 gate combinations, spatial boundaries and corrupt/over-cap ledger checks passed");return 0;
}
