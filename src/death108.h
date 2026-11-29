#ifndef DEATH108_H
#define DEATH108_H
#include "snapshot106.h"
/* Death requests one reload only after a valid checkpoint.  A failure leaves
 * the prior snapshot intact and goes to the manual selector instead. */
static int death108(Session72*s,U72 w,const Live106*l,U72 pending,U72 error){
 if(!s||s->magic!=SESSION72_MAGIC||w>=2||s->world!=w||pending||error||s->requested||s->arrival)return 0;
 if(!capture106(s,w,l))return 0;
 s->requested=w+1;return 1;
}
#endif
