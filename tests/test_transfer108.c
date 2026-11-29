#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "loader_transfer108.h"
#include "volume97_data.h"
static Session72 s,prior;
static B72 dest[WORLD72_LIMIT-WORLD72_LOAD],scratch[2048];
typedef struct {FILE*f;unsigned calls,sectors,fail,corrupt;} Reader;
static int burst(void*c,U72 l,U72 n,B72*p){Reader*r=c;assert(n&&n<=16);r->calls++;for(U72 i=0;i<n;i++){if(fseek(r->f,(long)(l+i)*2352+24,SEEK_SET)||fread(p+i*2048,1,2048,r->f)!=2048)return 0;r->sectors++;if(r->sectors==r->corrupt)p[i*2048+777]^=128;if(r->sectors==r->fail)return 0;}return 1;}
static int single(void*c,U72 l,B72*p){return burst(c,l,1,p);}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);unsigned cases=0,oldcalls=0,newcalls=0,payload=0;for(U72 w=0;w<2;w++){Reader r={f,0,0,0,0};Disc78 d={single,&r,DISC97_SECTORS};Extent78 e;assert(locate96(&d,volume97+w,scratch,&e));unsigned n=e.bytes/2048;clear72(&s);s.requested=w+1;prior=s;r=(Reader){f,0,0,0,0};assert(transfer108(&s,&d,burst,volume97+w,w,scratch,dest,sizeof dest));assert(r.calls==3+(n-1+15)/16&&r.sectors==n+2&&s.world==w&&!s.requested);printf("World %u: %u -> %u CD read calls\n",w,n+2,r.calls);oldcalls+=n+2;newcalls+=r.calls;payload+=n-1;
 for(unsigned i=1;i<n;i++){assert(single(&r,e.lba+i,scratch));assert(!memcmp(scratch,dest+(i-1)*2048,2048));}
 for(unsigned i=1;i<=n+2;i++){s=prior;r=(Reader){f,0,0,i,0};assert(!transfer108(&s,&d,burst,volume97+w,w,scratch,dest,sizeof dest)&&!memcmp(&s,&prior,sizeof s));cases++;}
 for(unsigned i=3;i<=n+2;i++){s=prior;r=(Reader){f,0,0,0,i};assert(!transfer108(&s,&d,burst,volume97+w,w,scratch,dest,sizeof dest)&&!memcmp(&s,&prior,sizeof s));cases++;}
 }for(U72 w=2;w<10;w++){Reader r={f,0,0,0,0};Disc78 d={single,&r,DISC97_SECTORS};s=prior;assert(!transfer108(&s,&d,burst,volume97+w,w,scratch,dest,sizeof dest)&&!r.calls&&!memcmp(&s,&prior,sizeof s));}printf("%u actual payload sectors verified, %u read/corruption failures rejected; CD calls %u -> %u; 8 absent worlds blocked\n",payload,cases,oldcalls,newcalls);fclose(f);return 0;}
