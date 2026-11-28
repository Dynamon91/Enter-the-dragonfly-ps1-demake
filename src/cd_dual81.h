#ifndef ETD_CD_DUAL81_H
#define ETD_CD_DUAL81_H
#include "cd_bus80.h"
/* Two logical tickets, exactly one physical controller. Only the scheduler pump
 * starts queued bursts; safe render/VBlank service may invoke it. Synchronous
 * transport waits must never invoke the pump. */
enum {B81_MUSIC=0,B81_TERRAIN=1};
typedef struct {Bus80 q[2];unsigned turn;int fault;} Dual81;
static inline int dual81_init(Dual81*d,const BusOps80*o){d->turn=0;d->fault=0;return b80_init(d->q,o)&&b80_init(d->q+1,o);}
static inline int dual81_fault(Dual81*d){d->fault=1;return -1;}
static inline int dual81_begin(Dual81*d,unsigned k,uint32_t l,uint32_t n,uint8_t*p){if(d->fault||k>=2||!b80_valid(l,n,p))return -1;Bus80*a=d->q+k,*b=d->q+(k^1);if(b->pending&&b80_overlap(p,n*2048u,b->dst,b->total*2048u))return -1;return b80_begin(a,l,n,p);}
static inline int dual81_service(Dual81*d){if(d->fault)return -1;for(unsigned k=0;k<2;k++)if(d->q[k].active&&b80_service(d->q+k)<0)return dual81_fault(d);return 0;}
static inline int dual81_poll(Dual81*d,unsigned k){if(k>=2||d->fault)return -1;Bus80*q=d->q+k;if(!q->pending)return 1;if(q->active||q->done!=q->total)return 0;return b80_poll(q);}
/* Fair alternation at burst boundaries. The completed ticket remains reserved
 * until the owner polls; completed tickets do not block the other owner. */
static inline int dual81_pump(Dual81*d){if(dual81_service(d)<0)return -1;if(d->q[0].active||d->q[1].active)return 0;for(unsigned i=0;i<2;i++){unsigned k=(d->turn+i)&1;Bus80*q=d->q+k;if(q->pending&&q->done<q->total){if(b80_poll(q)<0)return dual81_fault(d);d->turn=k^1;break;}}return 0;}
static inline int dual81_foreground(Dual81*d,uint32_t l,uint32_t n,uint8_t*p){if(d->fault||!b80_valid(l,n,p))return 0;for(unsigned k=0;k<2;k++){Bus80*q=d->q+k;if(q->pending&&b80_overlap(p,n*2048u,q->dst,q->total*2048u))return 0;}unsigned k=d->q[1].active?1:0;if(!b80_foreground(d->q+k,l,n,p)){dual81_fault(d);return 0;}return 1;}
#endif
