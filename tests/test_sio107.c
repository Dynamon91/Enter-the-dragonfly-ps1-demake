#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "sio107.h"
typedef struct {B72 tx[150],rx[150];unsigned n,i,begin,end,fail,bad;} Mock;
static void begin(void*c){Mock*m=c;m->begin++;m->i=0;}
static void end(void*c){((Mock*)c)->end++;}
static int byte(void*c,int v,int ack){Mock*m=c;unsigned i=m->i++;assert(i<m->n&&v==m->tx[i]&&ack==(i+1<m->n));if(m->fail==i+1)return -1;return m->rx[i]^(m->bad==i+1?1:0);}
static void add(Mock*m,int t,int r){m->tx[m->n]=t;m->rx[m->n++]=r;}
static Mock setup(unsigned f,int write,B72*p){Mock m={0};unsigned hi=f>>8,lo=f&255,chk=hi^lo;add(&m,0x81,0xff);add(&m,write?0x57:0x52,8);add(&m,0,0x5a);add(&m,0,0x5d);add(&m,hi,0);add(&m,lo,hi);if(!write){add(&m,0,0x5c);add(&m,0,0x5d);add(&m,0,hi);add(&m,0,lo);}for(unsigned i=0;i<128;i++){chk^=p[i];add(&m,write?p[i]:0,write?0:p[i]);}add(&m,write?chk:0,write?0:chk);if(write){add(&m,0,0x5c);add(&m,0,0x5d);}add(&m,0,0x47);return m;}
int main(void){B72 p[128],q[128];unsigned paths=0,fail=0,corrupt=0;for(unsigned f=0;f<1024;f++){for(unsigned i=0;i<128;i++)p[i]=(f*11+i*17)&255;for(int wr=0;wr<2;wr++){Mock m=setup(f,wr,p);Sio107 s={&m,begin,end,byte};memset(q,0x77,sizeof q);if(wr)memcpy(q,p,128);assert(frame107(&s,f,q,wr)&&!memcmp(q,p,128)&&m.i==m.n&&m.begin==1&&m.end==1);paths++;}}for(int wr=0;wr<2;wr++){Mock a=setup(68,wr,p);for(unsigned i=1;i<=a.n;i++){Mock m=a;m.fail=i;Sio107 s={&m,begin,end,byte};memset(q,0x77,128);if(wr)memcpy(q,p,128);assert(!frame107(&s,68,q,wr)&&m.end==1);if(!wr)for(unsigned j=0;j<128;j++)assert(q[j]==0x77);fail++;}for(unsigned i=1;i<=a.n;i++){if(i==1||i==2||i==5||i==6||(wr&&i>=7&&i<=135))continue;Mock m=a;m.bad=i;Sio107 s={&m,begin,end,byte};memset(q,0x77,128);if(wr)memcpy(q,p,128);assert(!frame107(&s,68,q,wr)&&m.end==1);if(!wr)for(unsigned j=0;j<128;j++)assert(q[j]==0x77);corrupt++;}}printf("%u protocol round trips; %u byte-timeout cases; %u checked reply corruptions rejected\n",paths,fail,corrupt);return 0;}
