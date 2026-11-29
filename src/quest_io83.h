#ifndef ETD_QUEST_IO83_H
#define ETD_QUEST_IO83_H
#include <stdint.h>
#include "campaign_quest_vm.h"
#include "qtext_crc83.h"
/* Single-sector quest fetcher. Mount only before use or when no ticket is
 * outstanding. Stage storage is private to the fetcher until invalidated. */
typedef struct {void*ctx;int(*begin)(void*,uint32_t,uint32_t,uint8_t*);int(*poll)(void*);} QuestOps83;
enum {Q83_IDLE,Q83_QUEUE,Q83_READ,Q83_READY,Q83_DRAIN,Q83_FAULT};
typedef struct {uint32_t base[2],lba,cached;unsigned phase,kind,id,hit,reads;uint8_t valid;uint8_t*owner;} QuestIo83;
static inline int q83_mount(QuestIo83*q,uint32_t program,uint32_t text){if(!q||program>=449850u||CQ_COUNT>449850u-program||text>=449850u||CQ_TEXT_COUNT>449850u-text||!(program+CQ_COUNT<=text||text+CQ_TEXT_COUNT<=program))return 0;*q=(QuestIo83){0};q->base[0]=program;q->base[1]=text;return 1;}
static inline int q83_request(QuestIo83*q,unsigned kind,unsigned id){if(!q||q->phase!=Q83_IDLE||kind>1)return 0;int ix=kind?cq_text_index(id):(id<CQ_COUNT?(int)id:-1);if(ix<0)return 0;q->kind=kind;q->id=id;q->lba=q->base[kind]+(unsigned)ix;if(q->valid&&q->owner&&q->cached==q->lba){q->hit++;q->phase=Q83_READY;}else q->phase=Q83_QUEUE;return 1;}
static inline void q83_cancel(QuestIo83*q){if(!q)return;if(q->phase==Q83_READ)q->phase=Q83_DRAIN;else if(q->phase!=Q83_DRAIN&&q->phase!=Q83_FAULT)q->phase=Q83_IDLE;}
/* Cache hits are valid only in the exact staging buffer that completed the
 * read. A changed buffer queues a fresh sector, never publishes stale bytes.
 * An in-flight ticket is polled to completion before changing its owner. */
static inline int q83_tick(QuestIo83*q,uint8_t*stage,const QuestOps83*o){int r;if(!q||!o||!o->begin||!o->poll)return -1;switch(q->phase){case Q83_READY:if(q->valid&&q->owner==stage&&stage)return 1;q->valid=0;q->owner=0;q->phase=Q83_QUEUE;/* fall through */
case Q83_QUEUE:if(!stage)return 0;r=o->begin(o->ctx,q->lba,1,stage);if(r<0)goto fault;if(r>0){q->valid=0;q->owner=stage;q->reads++;q->phase=Q83_READ;}return 0;
case Q83_READ:case Q83_DRAIN:r=o->poll(o->ctx);if(r<0)goto fault;if(!r)return 0;if(q->phase==Q83_DRAIN){q->owner=0;q->phase=Q83_IDLE;return 0;}if(q->owner!=stage||!stage){q->owner=0;q->phase=Q83_QUEUE;return 0;}q->phase=Q83_READY;q->cached=q->lba;q->valid=1;return 1;case Q83_FAULT:return -1;default:return 0;}fault:q->valid=0;q->owner=0;q->phase=Q83_FAULT;return -1;}
static inline int q83_owned(const QuestIo83*q,const uint8_t*p,unsigned kind){return q&&p&&q->phase==Q83_READY&&q->valid&&q->owner==p&&q->kind==kind&&q->cached==q->lba;}
static inline int q83_overlap(const void*a,unsigned an,const void*b,unsigned bn){uintptr_t x=(uintptr_t)a,y=(uintptr_t)b;return x<=y?y-x<an:x-y<bn;}
static inline int q83_text(const QuestIo83*q,const uint8_t*p,char*out,unsigned cap){if(!q83_owned(q,p,1)||!out||!cap||q83_overlap(p,2048,out,cap))return 0;unsigned n=p[6]|(unsigned)p[7]<<8;int ix=cq_text_index(q->id);if(ix<0||cq_crc(p,2048)!=qtext_crc83[ix])return 0;if(p[0]!='E'||p[1]!='T'||p[2]!='T'||p[3]!='1'||(p[4]|(unsigned)p[5]<<8)!=q->id||n>2040)return 0;for(unsigned i=0;i<n;i++)if(!p[8+i])return 0;if(n>=cap)n=cap-1;for(unsigned i=0;i<n;i++)out[i]=(char)p[8+i];out[n]=0;return 1;}
static inline int q83_program(const QuestIo83*q,const uint8_t*p,uint8_t*record,CqVm*v){if(!q83_owned(q,p,0)||!record||!v||q83_overlap(p,2048,record,2048)||q83_overlap(p,2048,v,sizeof *v)||q83_overlap(record,2048,v,sizeof *v))return 0;CqVm test;if(!cq_open(&test,p,q->id))return 0;for(unsigned i=0;i<2048;i++)record[i]=p[i];*v=test;v->record=record;return 1;}
static inline void q83_release(QuestIo83*q,int valid){if(q&&q->phase==Q83_READY){q->phase=Q83_IDLE;if(!valid){q->valid=0;q->owner=0;}}}
#endif
