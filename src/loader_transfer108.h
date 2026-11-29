#ifndef LOADER_TRANSFER108_H
#define LOADER_TRANSFER108_H
#include "volume78.h"
#include "cd_bus80.h"
#define BURST108 16u
typedef int (*Burst108)(void*,U72,U72,B72*);
/* The callback must finish the transfer synchronously, including any DMA.
 * Use the uncached destination on PS1. A failure can destroy old overlay
 * bytes but never publishes session metadata or launches an executable. */
static int transfer108(Session72*s,const Disc78*d,Burst108 read,const Volume78*v,U72 world,B72*scratch,volatile B72*dst,U72 cap){
 if(!s||s->magic!=SESSION72_MAGIC||s->world>=LEVEL72_COUNT||world>=LEVEL72_COUNT||!d||!read||!v||!scratch||!dst||!cap||cap>WORLD72_LIMIT-WORLD72_LOAD)return 0;
 if(b80_overlap(s,sizeof *s,scratch,2048)||b80_overlap(s,sizeof *s,(const void*)dst,cap)||b80_overlap(scratch,2048,(const void*)dst,cap))return 0;
 Extent78 e;if(!locate96(d,v,scratch,&e)||e.bytes-2048>cap)return 0;
 U72 crc=crcpart78(~0u,scratch,2048),total=e.bytes/2048-1;
 for(U72 i=0;i<total;){U72 n=total-i;if(n>BURST108)n=BURST108;
  if(!read(d->ctx,v->base+e.lba+1+i,n,(B72*)(dst+i*2048)))return 0;
  for(U72 j=0;j<n;j++){U72 off=(i+j)*2048;for(U72 k=0;k<2048;k++)scratch[k]=dst[off+k];crc=crcpart78(crc,scratch,2048);}
  i+=n;
 }
 if(~crc!=v->crc)return 0;
 s->world=world;s->base=v->base;s->sectors=v->sectors;s->visited|=1u<<world;s->requested=0;return 1;
}
#endif
