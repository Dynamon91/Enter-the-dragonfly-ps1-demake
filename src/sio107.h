#ifndef SIO107_H
#define SIO107_H
#include "session72.h"
/* Byte exchange callback returns -1 on timeout; final byte has no ACK. */
typedef struct {void*ctx;void(*begin)(void*);void(*end)(void*);int(*byte)(void*,int,int);} Sio107;
static int frame107(const Sio107*s,U72 f,B72*p,int write){if(!s||!s->begin||!s->end||!s->byte||!p||f>=1024)return 0;s->begin(s->ctx);int ok=0;B72 temp[128];unsigned hi=f>>8,lo=f&255,chk=hi^lo;
#define X(v,a) s->byte(s->ctx,(v),(a))
 if(X(0x81,1)<0||X(write?0x57:0x52,1)<0||X(0,1)!=0x5a||X(0,1)!=0x5d||X(hi,1)<0||X(lo,1)<0)goto done;
 if(write){for(U72 i=0;i<128;i++){chk^=p[i];if(X(p[i],1)<0)goto done;}if(X(chk,1)<0||X(0,1)!=0x5c||X(0,1)!=0x5d||X(0,0)!=0x47)goto done;}
 else{if(X(0,1)!=0x5c||X(0,1)!=0x5d||X(0,1)!=(int)hi||X(0,1)!=(int)lo)goto done;for(U72 i=0;i<128;i++){int v=X(0,1);if(v<0)goto done;temp[i]=(B72)v;chk^=temp[i];}if(X(0,1)!=(int)chk||X(0,0)!=0x47)goto done;for(U72 i=0;i<128;i++)p[i]=temp[i];}ok=1;
 done:s->end(s->ctx);return ok;
#undef X
}
#endif
