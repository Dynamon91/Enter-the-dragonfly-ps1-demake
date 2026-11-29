#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card77.h"

typedef struct { B72 file[2][MC77_BYTES]; int pos[2], reads, writes, fail_write, fail_read; } Fake;
static Fake f, checkpoint;
static Session72 live, scratch, loaded;
static int statf(void *v,const char *path,Mc77Dir *d){(void)v;for(int i=0;i<2;i++)if(!strcmp(path,mc77_paths[i])){memset(d,0,sizeof *d);strcpy(d->name,path+5);d->attr=0x50;d->size=MC77_BYTES;return 1;}return 0;}
static int openf(void *v,const char *path,int flags){(void)v;(void)flags;for(int i=0;i<2;i++)if(!strcmp(path,mc77_paths[i]))return i;return -1;}
static int seekf(void *v,int fd,int pos){Fake *x=v;if(fd<0||fd>1||pos<0||pos>MC77_BYTES-128)return -1;x->pos[fd]=pos;return pos;}
static int readf(void *v,int fd,B72 *p,int n){Fake *x=v;assert(n==128);if(x->reads++==x->fail_read)return -1;memcpy(p,x->file[fd]+x->pos[fd],128);return n;}
static int writef(void *v,int fd,const B72 *p,int n){Fake *x=v;assert(n==128);if(x->writes++==x->fail_write)return -1;memcpy(x->file[fd]+x->pos[fd],p,128);return n;}
static int closef(void *v,int fd){(void)v;return fd;}
static Mc77Ops ops={&f,statf,openf,seekf,readf,writef,closef};
static void init(void){memset(&f,0,sizeof f);f.fail_read=f.fail_write=-1;for(unsigned i=0;i<2;i++){B72 *p=f.file[i];p[0]='S';p[1]='C';p[2]=0x11;p[3]=6;p+=256;j76_put(p,MC77_OWNER);j76_put(p+4,MC77_SCHEMA);j76_put(p+8,i);j76_put(p+12,0x1234);j76_put(p+16,0x5678);j76_put(p+20,crc72(p,20));}}
static void state(unsigned n){clear72(&live);live.world=n%10;live.visited=1u<<live.world;B72 payload[4096];for(unsigned i=0;i<sizeof payload;i++)payload[i]=(B72)(i+n);for(unsigned w=0;w<10;w++)assert(save72(&live,w,payload,sizeof payload,n*10+w,1));}
static void counts(void){f.reads=f.writes=0;f.fail_read=f.fail_write=-1;}
static void verify(unsigned n){Mc77 m;U72 world=99;clear72(&loaded);assert(mc77_mount(&m,&ops,0));assert(mc77_load(&m,&loaded,&scratch,&world));assert(world==n%10&&loaded.visited==(1u<<world));for(unsigned w=0;w<10;w++){assert(valid72(&loaded.slot[w]));assert(loaded.slot[w].gems==n*10+w);assert(loaded.slot[w].bytes[0]==n);}assert(mc77_close(&m));}
int main(void){Mc77 m;init();assert(mc77_mount(&m,&ops,1));state(1);assert(mc77_save(&m,&live,&scratch));state(2);assert(mc77_save(&m,&live,&scratch));assert(mc77_close(&m));checkpoint=f;
 assert(mc77_mount(&m,&ops,1));state(3);counts();assert(mc77_save(&m,&live,&scratch));printf("Two-valid-copy save: %d frame reads, %d frame writes\n",f.reads,f.writes);
#ifdef BASELINE
 assert(f.reads==1662);
#else
 assert(f.reads==998);
#endif
 assert(f.writes==332);assert(mc77_close(&m));verify(3);
 /* All frame write interruptions, including header invalidation and commit. */
 for(int i=0;i<332;i++){f=checkpoint;counts();assert(mc77_mount(&m,&ops,1));state(3);f.fail_write=i;assert(!mc77_save(&m,&live,&scratch));assert(mc77_close(&m));counts();verify(2);}
 printf("332/332 interrupted frame writes preserve last committed state\n");
 f=checkpoint;counts();assert(mc77_mount(&m,&ops,1));state(3);f.fail_read=f.reads+9;assert(!mc77_save(&m,&live,&scratch));assert(f.writes==0);assert(mc77_close(&m));counts();verify(2);
 init();f.file[0][MC77_RESERVED*128]=0xff;assert(mc77_mount(&m,&ops,1));state(4);counts();assert(!mc77_save(&m,&live,&scratch));assert(f.writes==0);assert(mc77_close(&m));
 f=checkpoint;counts();assert(mc77_mount(&m,&ops,1));state(3);live.slot[1].crc^=1;counts();assert(!mc77_save(&m,&live,&scratch));assert(f.writes==0);
#ifndef BASELINE
 assert(f.reads==0);
#endif
 assert(mc77_close(&m));puts("Read failure, corrupt empty-pair and invalid snapshot checks passed");return 0;}
