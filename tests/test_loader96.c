#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "loader_transfer96.h"
#define VS 32u
#define PS 4u
static B72 disk[10*VS][2048], dest[(PS-1)*2048], stage[2048];
static Session72 s,prior;
static Volume78 vol[10];
typedef struct {unsigned reads,fail,corrupt;} Mock;
static void put(B72*p,U72 v){for(unsigned i=0;i<4;i++)p[i]=v>>(8*i);}
static void dual(B72*p,U72 v){put(p,v);for(unsigned i=0;i<4;i++)p[4+i]=v>>(24-8*i);}
static void dir(B72*p,U72 l,U72 size,const char*name,unsigned flags){unsigned n=strlen(name);p[0]=33+n+(!(n&1));dual(p+2,l);dual(p+10,size);p[25]=flags;p[28]=1;p[31]=1;p[32]=n;memcpy(p+33,name,n);}
static int readmock(void*c,U72 l,B72*p){Mock*m=c;if(++m->reads==m->fail||l>=10*VS)return 0;memcpy(p,disk[l],2048);if(m->reads==m->corrupt)p[777]^=0x80;return 1;}
static void setup(void){for(unsigned w=0;w<10;w++){B72 (*v)[2048]=disk+w*VS;v[16][0]=1;memcpy(v[16]+1,"CD001",5);v[16][6]=1;dual(v[16]+80,VS);v[16][129]=v[16][130]=8;dir(v[16]+156,17,2048,".",2);dir(v[17],18,PS*2048,"WORLD.EXE;1",0);memcpy(v[18],"PS-X EXE",8);put(v[18]+16,WORLD72_LOAD);put(v[18]+24,WORLD72_LOAD);put(v[18]+28,(PS-1)*2048);put(v[18]+0x30,0x801fff00u);for(unsigned i=1;i<PS;i++)for(unsigned j=0;j<2048;j++)v[18+i][j]=(w*37+i*13+j*17)&255;vol[w]=(Volume78){w*VS,VS,crc72(v[18],PS*2048),"WORLD.EXE;1"};}}
static void reset(unsigned w){clear72(&s);s.world=w;s.base=w*VS;s.sectors=VS;s.visited=1u<<w;s.requested=1;s.arrival=5;B72 p[]={7,9,11};assert(save72(&s,w,p,sizeof p,9,1));prior=s;memset(dest,0x5a,sizeof dest);}
int main(void){setup();unsigned loads=0,failures=0,corruptions=0;for(unsigned a=0;a<10;a++)for(unsigned b=0;b<10;b++){reset(a);Mock m={0};Disc78 d={readmock,&m,10*VS};assert(transfer96(&s,&d,vol+b,b,stage,dest,sizeof dest));assert(m.reads==6&&s.world==b&&s.base==b*VS&&s.sectors==VS&&s.visited==((1u<<a)|(1u<<b))&&s.requested==0&&s.arrival==5);assert(!memcmp(dest,disk[b*VS+19],sizeof dest)&&!memcmp(s.slot,prior.slot,sizeof s.slot));loads++;
 for(unsigned fail=1;fail<=6;fail++){reset(a);m=(Mock){0,fail,0};assert(!transfer96(&s,&d,vol+b,b,stage,dest,sizeof dest)&&!memcmp(&s,&prior,sizeof s));failures++;}
 for(unsigned corrupt=3;corrupt<=6;corrupt++){reset(a);m=(Mock){0,0,corrupt};assert(!transfer96(&s,&d,vol+b,b,stage,dest,sizeof dest)&&!memcmp(&s,&prior,sizeof s));corruptions++;}}
 Mock m={0};Disc78 d={readmock,&m,10*VS};reset(0);Extent78 e={0};assert(probe78(&d,vol,stage,&e)&&e.lba==18&&e.bytes==PS*2048&&m.reads==6);m.reads=0;assert(!transfer96(&s,&d,vol,0,stage,dest,sizeof dest-1)&&m.reads==3&&!memcmp(&s,&prior,sizeof s));assert(!transfer96(&s,&d,vol,0,dest,dest,sizeof dest));assert(!transfer96(&s,&d,vol,0,stage,(volatile B72*)&s,sizeof dest));assert(!transfer96(&s,&d,vol,10,stage,dest,sizeof dest));printf("%u ordered world transfers, %u read failures, %u CRC corruptions rejected; six sector reads per successful transfer; session and snapshot preserved on failure\n",loads,failures,corruptions);puts("Legacy preflight, insufficient capacity and overlapping buffers passed");return 0;}
