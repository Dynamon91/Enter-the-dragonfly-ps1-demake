#ifndef ETD_VOICE_ASYNC82_H
#define ETD_VOICE_ASYNC82_H
#include "voice_bank.h"
#include "voice_stream.h"
#define VA82_STAGE 16384u
#define VA82_ADDR 0x68000u
/* Short clips retain one-shot playback; long clips retain the original
 * predictor-zero segmentation. All disk submissions are cooperative. */
typedef struct {void*ctx;int(*begin)(void*,uint32_t,uint32_t,uint8_t*);int(*poll)(void*);int(*upload)(void*,uint32_t,const uint8_t*,uint32_t);void(*play)(void*,uint32_t,uint16_t);int(*ended)(void*);void(*stop)(void*);void(*duck)(void*,int);unsigned(*plan)(unsigned,unsigned);} VoiceOps82;
enum {VA_IDLE,VA_INDEX,VA_READY,VA_DATA,VA_DRAIN};
typedef struct {VbEntry entry;int pending,id;unsigned phase,part,offset,chunk,filled,skip,amount,indexoff,head,count,playing,started,longmode,active,errors,starts,underruns;} Voice82;
static inline void va82_init(Voice82*v){*v=(Voice82){0};v->pending=v->id=-1;}
static inline void va82_stop(Voice82*v,const VoiceOps82*o){if(v->playing)o->stop(o->ctx);if(v->started)o->duck(o->ctx,0);v->playing=v->started=v->active=v->count=0;}
static inline void va82_reset(Voice82*v,const VoiceOps82*o){va82_stop(v,o);v->pending=-1;v->phase=(v->phase==VA_INDEX||v->phase==VA_DATA||v->phase==VA_DRAIN)?VA_DRAIN:VA_IDLE;}
static inline void va82_request(Voice82*v,unsigned id){if(id<VB_COUNT)v->pending=(int)id;}
static inline void va82_fail(Voice82*v,const VoiceOps82*o){v->errors++;va82_stop(v,o);v->phase=VA_IDLE;}
/* Playback-only service; safe while CD or renderer is busy. */
static inline void va82_service(Voice82*v,const VoiceOps82*o){if(!v->active)return;if(v->playing&&o->ended(o->ctx)){v->playing=0;v->count--;v->head^=1;if(!v->count&&v->offset==v->entry.bytes){va82_stop(v,o);v->phase=VA_IDLE;return;}if(!v->count)v->underruns++;}
 if(!v->playing&&v->count&&(v->started||!v->longmode||v->count==2||v->offset==v->entry.bytes)){o->play(o->ctx,VA82_ADDR+(v->longmode?v->head*VS_SLOT:0),vb_pitch(v->entry.rate));v->playing=1;v->starts++;if(!v->started){v->started=1;o->duck(o->ctx,1);}}}
/* At most one submitted read or upload per tick. No scratch access until the
 * read ticket reports terminal completion; reset drains before reuse. */
static inline void va82_tick(Voice82*v,const VbBank*b,uint8_t*stage,const VoiceOps82*o){
 if(v->phase==VA_DRAIN){int r=o->poll(o->ctx);if(r){v->phase=VA_IDLE;if(r<0){v->errors++;v->pending=-1;}}return;}
 if(v->phase==VA_INDEX||v->phase==VA_DATA){int r=o->poll(o->ctx);if(!r)return;if(r<0){va82_fail(v,o);return;}if(v->phase==VA_INDEX){int k=vb_entry(b,stage+v->indexoff,&v->entry);if(k<=0||(k==2&&!o->plan((unsigned)v->id,0))){if(k!=0)v->errors++;v->phase=VA_IDLE;return;}v->longmode=k==2;v->offset=v->chunk=v->filled=v->part=v->head=v->count=v->playing=v->started=0;v->active=1;v->phase=VA_READY;return;}
  for(unsigned i=0;i<v->amount;i++)stage[i]=stage[i+v->skip];unsigned last=v->filled+v->amount==v->chunk;if(!vb_oneshot(stage,v->amount,!v->filled,last)){va82_fail(v,o);return;}unsigned rounded=(v->amount+63)&~63u;for(unsigned i=v->amount;i<rounded;i++)stage[i]=0;
  unsigned slot=v->longmode?(v->head+v->count)&1u:0;unsigned addr=VA82_ADDR+slot*VS_SLOT+v->filled;if(!o->upload(o->ctx,addr,stage,rounded)){va82_fail(v,o);return;}v->filled+=v->amount;v->phase=VA_READY;if(last){v->offset+=v->chunk;v->chunk=v->filled=0;v->part++;v->count++;}return;
 }
 if(v->phase==VA_IDLE){if(v->pending<0)return;uint32_t l,n,off;if(!vb_page(b,(unsigned)v->pending,&l,&n,&off)){v->pending=-1;return;}int r=o->begin(o->ctx,l,n,stage);if(r<0){v->pending=-1;v->errors++;}else if(r){v->id=v->pending;v->pending=-1;v->indexoff=off;v->phase=VA_INDEX;}return;}
 if(v->phase!=VA_READY||!v->active||v->offset==v->entry.bytes||v->count>=(v->longmode?2u:1u))return;
 if(!v->chunk){unsigned rem=v->entry.bytes-v->offset;v->chunk=v->longmode?o->plan((unsigned)v->id,v->part):rem;if(!v->chunk||v->chunk>rem||v->chunk%16||v->chunk>(v->longmode?VS_SLOT:VB_PLAY_CAP)||(v->longmode&&v->chunk<rem&&!o->plan((unsigned)v->id,v->part+1))||(v->longmode&&v->chunk==rem&&o->plan((unsigned)v->id,v->part+1))){va82_fail(v,o);return;}}
 unsigned pos=v->offset+v->filled,skip=pos%2048,cap=(VA82_STAGE-skip)&~63u,amount=v->chunk-v->filled;if(amount>cap)amount=cap;unsigned n=(skip+amount+2047)/2048;int r=o->begin(o->ctx,v->entry.lba+pos/2048,n,stage);if(r<0){va82_fail(v,o);return;}if(r){v->skip=skip;v->amount=amount;v->phase=VA_DATA;}
}
#endif
