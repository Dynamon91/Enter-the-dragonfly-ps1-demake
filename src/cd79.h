#ifndef ETD_CD79_H
#define ETD_CD79_H
#include <stdint.h>
/* Cooperative read transport. Poll frequently (< one CD sector interval),
 * including during rendering. Exclusive controller ownership from begin to
 * terminal poll. No legacy CD17 calls while this transport is mounted. */
typedef struct {void *ctx;uint8_t(*in)(void*,unsigned);void(*out)(void*,unsigned,uint8_t);} CdIo79;
enum {C79_IDLE,C79_LOC,C79_LOC_ACK,C79_READ,C79_READ_ACK,C79_DATA,C79_FIFO,C79_PAUSE,C79_PAUSE_ACK,C79_PAUSE_END,C79_ERROR};
typedef struct {const CdIo79*io;uint8_t *dst;uint32_t lba,n,done,deadline,timeout;uint8_t phase,param,loc[3],extras,failed;} Cd79;
static inline uint8_t c79_in(Cd79*c,unsigned r){return c->io->in(c->io->ctx,r);}
static inline void c79_out(Cd79*c,unsigned r,uint8_t v){c->io->out(c->io->ctx,r,v);}
static inline int c79_expired(uint32_t now,uint32_t end){return (uint32_t)(now-end)<0x80000000u;}
static inline void c79_progress(Cd79*c,unsigned p,uint32_t now){c->phase=(uint8_t)p;c->deadline=now+c->timeout;}
static inline uint8_t c79_bcd(uint32_t n){return (uint8_t)((n/10<<4)|(n%10));}
/* Controller must already be initialized for 2048-byte Mode2 Form1 reads.
 * Failure requires external controller reset before another transaction. */
static inline int c79_init(Cd79*c,const CdIo79*io,uint32_t timeout){if(!c||!io||!io->in||!io->out||!timeout||timeout>=0x80000000u)return 0;*c=(Cd79){0};c->io=io;c->timeout=timeout;return 1;}
static inline int c79_begin(Cd79*c,uint32_t lba,uint32_t n,void*dst,uint32_t now){if(c->failed)return -1;if(c->phase!=C79_IDLE)return 0;if(!dst||!n||n>32||lba>=449850u||n>449850u-lba)return -1;c->dst=dst;c->lba=lba;c->n=n;c->done=0;c->param=0;c->extras=0;uint32_t t=lba+150;c->loc[0]=c79_bcd(t/4500);c->loc[1]=c79_bcd(t/75%60);c->loc[2]=c79_bcd(t%75);c79_progress(c,C79_LOC,now);return 1;}
static inline int c79_fail(Cd79*c){c79_out(c,0,0);c79_out(c,3,0);c->failed=1;c->phase=C79_ERROR;c->dst=0;return -1;}
/* Return 0 pending, 1 complete, -1 fault. Each call processes at most one
 * controller event or one 2048-byte sector. Poll may never publish partial data. */
static inline int c79_event(Cd79*c){c79_out(c,0,1);int e=c79_in(c,3)&7;c79_out(c,0,0);if(!e)return 0;for(unsigned i=0;i<16&&(c79_in(c,0)&0x20);i++)(void)c79_in(c,1);return e;}
static inline void c79_ack(Cd79*c){c79_out(c,0,1);c79_out(c,3,0x1f);c79_out(c,0,0);}
static inline int c79_poll(Cd79*c,uint32_t now){if(c->failed)return -1;if(c->phase==C79_IDLE)return 1;if(c79_expired(now,c->deadline))return c79_fail(c);int e;
 switch(c->phase){
 case C79_LOC: c79_out(c,0,0);if(c79_in(c,0)&0x80)return 0;if(c->param<3){if(!(c79_in(c,0)&0x10))return 0;c79_out(c,2,c->loc[c->param++]);c->deadline=now+c->timeout;return 0;}c79_out(c,1,2);c79_progress(c,C79_LOC_ACK,now);return 0;
 case C79_LOC_ACK: case C79_READ_ACK: e=c79_event(c);if(!e)return 0;c79_ack(c);if(e!=3)return c79_fail(c);c79_progress(c,c->phase==C79_LOC_ACK?C79_READ:C79_DATA,now);return 0;
 case C79_READ: c79_out(c,0,0);if(c79_in(c,0)&0x80)return 0;c79_out(c,1,6);c79_progress(c,C79_READ_ACK,now);return 0;
 case C79_DATA: e=c79_event(c);if(!e)return 0;if(e!=1){c79_ack(c);return c79_fail(c);}c79_out(c,3,0);c79_out(c,3,0x80);c79_progress(c,C79_FIFO,now);return 0;
 case C79_FIFO: if(!(c79_in(c,0)&0x40))return 0;for(unsigned i=0;i<2048;i++)c->dst[c->done*2048u+i]=c79_in(c,2);c79_out(c,3,0);c79_ack(c);c->done++;c79_progress(c,c->done==c->n?C79_PAUSE:C79_DATA,now);return 0;
 case C79_PAUSE: c79_out(c,0,0);if(c79_in(c,0)&0x80)return 0;c79_out(c,1,9);c79_progress(c,C79_PAUSE_ACK,now);return 0;
 case C79_PAUSE_ACK: case C79_PAUSE_END: e=c79_event(c);if(!e)return 0;c79_ack(c);if(e==1){if(++c->extras>6)return c79_fail(c);return 0;}if(c->phase==C79_PAUSE_ACK&&e==3){c79_progress(c,C79_PAUSE_END,now);return 0;}if(c->phase==C79_PAUSE_END&&e==2){c->phase=C79_IDLE;c->dst=0;return 1;}return c79_fail(c);
 default:return c79_fail(c);
 }}
#endif
