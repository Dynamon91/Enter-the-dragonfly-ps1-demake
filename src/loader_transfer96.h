#ifndef LOADER_TRANSFER96_H
#define LOADER_TRANSFER96_H
#include <stdint.h>
#include "volume78.h"
#include "cd_bus80.h"
/* Selector only: overlays must already have returned, and CD/SPU DMA quiesced.
 * A failed transfer may destroy old overlay bytes; never jump on failure.
 * Session metadata is not published until the actual loaded bytes pass CRC.
 * Scratch and session must be outside the overlay destination. */
static int transfer96(Session72*s,const Disc78*d,const Volume78*v,U72 world,B72*scratch,volatile B72*dst,U72 cap){
 if(!s||s->magic!=SESSION72_MAGIC||s->world>=LEVEL72_COUNT||world>=LEVEL72_COUNT||!d||!v||!scratch||!dst||!cap||cap>WORLD72_LIMIT-WORLD72_LOAD)return 0;
 if(b80_overlap(s,sizeof *s,scratch,2048)||b80_overlap(s,sizeof *s,(const void*)dst,cap)||b80_overlap(scratch,2048,(const void*)dst,cap))return 0;
 Extent78 e;if(!locate96(d,v,scratch,&e)||e.bytes-2048>cap)return 0;
 U72 crc=crcpart78(~0u,scratch,2048);
 for(U72 i=1;i<e.bytes/2048;i++){
  if(!vr78(d,v,e.lba+i,scratch))return 0;
  U72 off=(i-1)*2048;for(U72 j=0;j<2048;j++)dst[off+j]=scratch[j];
  /* CRC actual written bytes, not a second copy of the source buffer. */
  for(U72 j=0;j<2048;j++)scratch[j]=dst[off+j];
  crc=crcpart78(crc,scratch,2048);
 }
 if(~crc!=v->crc)return 0;
 s->world=world;s->base=v->base;s->sectors=v->sectors;s->visited|=1u<<world;s->requested=0;return 1;
}
#endif
