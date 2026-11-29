#ifndef TEST_CQ94_H
#define TEST_CQ94_H
#include <stdint.h>
/* Fixture VM only. No production quest scripts. */
#define CQ_COUNT 2u
#define CQ_TEXT_COUNT 2u
typedef struct {const uint8_t*record;unsigned id;} CqVm;
static int cq_text_index(unsigned id){return id==100?0:id==101?1:-1;}
static uint32_t cq_crc(const uint8_t*p,unsigned n){uint32_t c=~0u;while(n--){c^=*p++;for(unsigned j=0;j<8;j++)c=(c>>1)^(0xedb88320u&-(c&1));}return ~c;}
static int cq_open(CqVm*v,const uint8_t*p,unsigned id){if(p[0]!='Q'||p[1]!=id)return 0;v->record=p;v->id=id;return 1;}
#endif
