#include <assert.h>
#include <stdio.h>
#include "selector97.h"
static Session72 s;
int main(void){unsigned cases=0;clear72(&s);for(unsigned start=0;start<10;start++)for(unsigned pending=0;pending<=10;pending++)for(unsigned k=0;k<16;k++)for(unsigned held=0;held<2;held++){unsigned keys=(k&1?SEL_UP97:0)|(k&2?SEL_DOWN97:0)|(k&4?SEL_CROSS97:0)|(k&8?SEL_START97:0);Selector97 m={start,held?keys:0,0};s.requested=pending;int r=select97(&m,&s,keys);unsigned expected=pending?pending-1:held?start:(start+10+(!!(k&2))-(!!(k&1)))%10;assert(m.choice==expected&&m.previous==keys&&s.requested==pending);assert(r==(pending||(!held&&(k&12))?(int)expected:-1));cases++;}printf("%u selector navigation and pending-travel cases passed\n",cases);return 0;}
