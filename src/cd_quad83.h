#ifndef ETD_CD_QUAD83_H
#define ETD_CD_QUAD83_H
#include "cd_bus80.h"
#define B83_COUNT 4u
enum {B83_MUSIC,B83_TERRAIN,B83_VOICE,B83_QUEST};
typedef struct {Bus80 q[B83_COUNT];unsigned turn;int fault;} Quad83;
static inline int quad83_init(Quad83*d,const BusOps80*o){d->turn=0;d->fault=0;for(unsigned k=0;k<B83_COUNT;k++)if(!b80_init(d->q+k,o))return 0;return 1;}
static inline int quad83_fault(Quad83*d){d->fault=1;return -1;}
static inline int quad83_begin(Quad83*d,unsigned k,uint32_t l,uint32_t n,uint8_t*p){if(d->fault||k>=B83_COUNT||!b80_valid(l,n,p))return -1;for(unsigned j=0;j<B83_COUNT;j++)if(j!=k&&d->q[j].pending&&b80_overlap(p,n*2048u,d->q[j].dst,d->q[j].total*2048u))return -1;return b80_begin(d->q+k,l,n,p);}
static inline int quad83_service(Quad83*d){if(d->fault)return -1;for(unsigned k=0;k<B83_COUNT;k++)if(d->q[k].active&&b80_service(d->q+k)<0)return quad83_fault(d);return 0;}
static inline int quad83_poll(Quad83*d,unsigned k){if(k>=B83_COUNT||d->fault)return -1;Bus80*q=d->q+k;if(!q->pending)return 1;if(q->active||q->done!=q->total)return 0;return b80_poll(q);}
/* One physical owner; round robin at burst boundaries. */
static inline int quad83_pump(Quad83*d){if(quad83_service(d)<0)return -1;for(unsigned k=0;k<B83_COUNT;k++)if(d->q[k].active)return 0;for(unsigned i=0;i<B83_COUNT;i++){unsigned k=(d->turn+i)%B83_COUNT;Bus80*q=d->q+k;if(q->pending&&q->done<q->total){if(b80_poll(q)<0)return quad83_fault(d);d->turn=(k+1)%B83_COUNT;break;}}return 0;}
static inline int quad83_foreground(Quad83*d,uint32_t l,uint32_t n,uint8_t*p){if(d->fault||!b80_valid(l,n,p))return 0;unsigned active=0;for(unsigned k=0;k<B83_COUNT;k++){Bus80*q=d->q+k;if(q->pending&&b80_overlap(p,n*2048u,q->dst,q->total*2048u))return 0;if(q->active)active=k;}if(!b80_foreground(d->q+active,l,n,p)){quad83_fault(d);return 0;}return 1;}
#endif
