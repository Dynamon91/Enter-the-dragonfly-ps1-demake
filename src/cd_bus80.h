#ifndef ETD_CD_BUS80_H
#define ETD_CD_BUS80_H
#include <stdint.h>
/* One physical controller, one logical asynchronous music ticket. The caller
 * must not access the controller or destination until terminal completion.
 * Each physical read is limited to eight sectors so a foreground legacy read
 * waits for at most one burst, never an entire music chunk. */
#define B80_BURST 8u
#define B80_LIMIT 449850u
#define B80_DRAIN_LIMIT 8000000u
typedef struct {void *ctx;int(*begin)(void*,uint32_t,uint32_t,uint8_t*,uint32_t);int(*poll)(void*,uint32_t);int(*sync)(void*,uint32_t,uint32_t,uint8_t*);uint32_t(*clock)(void*);void(*idle)(void*);} BusOps80;
typedef struct {const BusOps80 *ops;uint8_t *dst;uint32_t lba,total,done,burst;uint32_t bursts,foreground,drains,peak_drain_sectors;uint8_t pending,active,fault;} Bus80;
static inline int b80_init(Bus80*b,const BusOps80*ops){if(!b||!ops||!ops->begin||!ops->poll||!ops->sync||!ops->clock)return 0;*b=(Bus80){0};b->ops=ops;return 1;}
/* CD destinations on PS1 must be in main RAM. KUSEG, KSEG0 and KSEG1
 * alias the first 8 MiB physical window (four 2 MiB RAM mirrors).
 * Reject a transfer crossing a mirror boundary, rather than wrapping. */
static inline int b80_span(uintptr_t a,uint32_t n,uintptr_t*out){
 if(!a||!n||n-1u>UINTPTR_MAX-a)return 0;
#if defined(__mips__) || defined(ETD_B80_TEST_PSX_RAM)
 uintptr_t phys=a;
 if(a>=0x80000000u&&a<0xc0000000u)phys=a&0x1fffffffu;
 if(phys>=0x800000u)return 0;
 phys&=0x1fffffu;
 if(n>0x200000u-phys)return 0;
 *out=phys;
#else
 *out=a;
#endif
 return 1;
}
static inline int b80_valid(uint32_t l,uint32_t n,const void*p){uintptr_t canonical;return n&&n<=32&&l<B80_LIMIT&&n<=B80_LIMIT-l&&b80_span((uintptr_t)p,n*2048u,&canonical);}
static inline int b80_fail(Bus80*b){b->fault=1;b->active=0;return -1;}
static inline int b80_begin(Bus80*b,uint32_t l,uint32_t n,uint8_t*p){if(b->fault||!b80_valid(l,n,p))return -1;if(b->pending)return 0;b->dst=p;b->lba=l;b->total=n;b->done=0;b->pending=1;return 1;}
/* No new physical command from a render/idle service point. */
static inline int b80_service(Bus80*b){if(b->fault)return -1;if(!b->active)return 0;int r=b->ops->poll(b->ops->ctx,b->ops->clock(b->ops->ctx));if(r<0)return b80_fail(b);if(r>0){b->done+=b->burst;b->active=0;}return 0;}
/* Start at most one burst from the logical ticket owner. Terminal return
 * releases the destination; failures latch the controller until reboot. */
static inline int b80_poll(Bus80*b){if(!b->pending)return b->fault?-1:1;if(!b->fault)b80_service(b);if(b->fault){b->pending=0;b->dst=0;return -1;}if(b->active)return 0;if(b->done==b->total){b->pending=0;b->dst=0;return 1;}uint32_t n=b->total-b->done;if(n>B80_BURST)n=B80_BURST;int r=b->ops->begin(b->ops->ctx,b->lba+b->done,n,b->dst+2048u*b->done,b->ops->clock(b->ops->ctx));if(r!=1){b80_fail(b);b->pending=0;b->dst=0;return -1;}b->active=1;b->burst=n;b->bursts++;return 0;}
/* Invalid spans fail closed. Compare physical RAM ownership on target. */
static inline int b80_overlap(const void*a,uint32_t an,const void*b,uint32_t bn){uintptr_t x,y;if(!b80_span((uintptr_t)a,an,&x)||!b80_span((uintptr_t)b,bn,&y))return 1;return x<=y?y-x<an:x-y<bn;}
/* Foreground data must not overlap the music ticket. No controller register
 * access by the synchronous reader until the cooperative command is idle. */
static inline int b80_foreground(Bus80*b,uint32_t l,uint32_t n,uint8_t*p){if(b->fault||!b80_valid(l,n,p))return 0;if(b->pending&&b80_overlap(p,n*2048u,b->dst,b->total*2048u))return 0;if(b->active){b->drains++;if(b->burst>b->peak_drain_sectors)b->peak_drain_sectors=b->burst;for(uint32_t i=0;b->active&&i<B80_DRAIN_LIMIT;i++){if(b80_service(b)<0)return 0;if(b->ops->idle)b->ops->idle(b->ops->ctx);}if(b->active){b80_fail(b);return 0;}}b->foreground++;if(!b->ops->sync(b->ops->ctx,l,n,p)){b80_fail(b);return 0;}return 1;}
#endif
