#ifndef ETD_PERF79_H
#define ETD_PERF79_H
/* Lossless broadphase: sector bounds have been validated by sector16_validate.
 * Coordinates are local to the sector. Inclusive edges preserve boundary hits. */
static inline int p79_between(int a,int b,int c,int q){return !((a<q&&b<q&&c<q)||(a>q&&b>q&&c>q));}
static inline int p79_triangle_xz(int qx,int qz,int ax,int az,int bx,int bz,int cx,int cz){return p79_between(ax,bx,cx,qx)&&p79_between(az,bz,cz,qz);}
static inline int p79_rect_overlap(int lo,int hi,int a,int b){return lo<=b&&hi>=a;}
/* Called only after other GPU command producers have finished. Invalid initial
 * value forces first state write, even when a previous frame used same window. */
static inline int p79_window(unsigned *last,unsigned next){if(*last==next)return 0;*last=next;return 1;}
/* NTSC 263-ish / PAL 314-ish HBlank ticks per field. A broad tolerance
 * accommodates 262/263 alternation and asynchronous counter reads. */
static inline unsigned p79_delta(unsigned short a,unsigned short b){return (unsigned short)(b-a);}
static inline int p79_wait_second(unsigned elapsed,unsigned field){return elapsed<field+field/2u;}
typedef struct {unsigned frames,late,peak_work,peak_period,overflows;} Perf79;
static inline void p79_record(Perf79 *p,unsigned work,unsigned period,unsigned field,int overflow){p->frames++;if(overflow)p->overflows++;if(overflow||period>field*2u+field/2u)p->late++;if(work>p->peak_work)p->peak_work=work;if(period>p->peak_period)p->peak_period=period;}
#endif
