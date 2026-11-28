#ifndef ETD_CD_TRIPLE82_H
#define ETD_CD_TRIPLE82_H
#include "cd_bus80.h"
#define B82_COUNT 3u
enum {B82_MUSIC,B82_TERRAIN,B82_VOICE};
typedef struct {Bus80 q[B82_COUNT];unsigned turn;int fault;} Triple82;
static inline int triple82_init(Triple82*d,const BusOps80*o){d->turn=0;d->fault=0;for(unsigned k=0;k<B82_COUNT;k++)if(!b80_init(d->q+k,o))return 0;return 1;}
static inline int triple82_fault(Triple82*d){d->fault=1;return -1;}
static inline int triple82_begin(Triple82*d,unsigned k,uint32_t l,uint32_t n,uint8_t*p){if(d->fault||k>=B82_COUNT||!b80_valid(l,n,p))return -1;for(unsigned j=0;j<B82_COUNT;j++)if(j!=k&&d->q[j].pending&&b80_overlap(p,n*2048u,d->q[j].dst,d->q[j].total*2048u))return -1;return b80_begin(d->q+k,l,n,p);}
static inline int triple82_service(Triple82*d){if(d->fault)return -1;for(unsigned k=0;k<B82_COUNT;k++)if(d->q[k].active&&b80_service(d->q+k)<0)return triple82_fault(d);return 0;}
static inline int triple82_poll(Triple82*d,unsigned k){if(k>=B82_COUNT||d->fault)return -1;Bus80*q=d->q+k;if(!q->pending)return 1;if(q->active||q->done!=q->total)return 0;return b80_poll(q);}
/* One physical owner; round robin at burst boundaries. */
static inline int triple82_pump(Triple82*d){if(triple82_service(d)<0)return -1;for(unsigned k=0;k<B82_COUNT;k++)if(d->q[k].active)return 0;for(unsigned i=0;i<B82_COUNT;i++){unsigned k=(d->turn+i)%B82_COUNT;Bus80*q=d->q+k;if(q->pending&&q->done<q->total){if(b80_poll(q)<0)return triple82_fault(d);d->turn=(k+1)%B82_COUNT;break;}}return 0;}
static inline int triple82_foreground(Triple82*d,uint32_t l,uint32_t n,uint8_t*p){if(d->fault||!b80_valid(l,n,p))return 0;unsigned active=0;for(unsigned k=0;k<B82_COUNT;k++){Bus80*q=d->q+k;if(q->pending&&b80_overlap(p,n*2048u,q->dst,q->total*2048u))return 0;if(q->active)active=k;}if(!b80_foreground(d->q+active,l,n,p)){triple82_fault(d);return 0;}return 1;}
#endif
