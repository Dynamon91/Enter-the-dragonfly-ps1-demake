#include "death108.h"
volatile U72 pending106;
U72 snapshot_error106;
static Live106 live106(U72 w){Live106 l;if(w==0){l=(Live106){290,27,0,(B72*)0x8018f1c4u,(B72*)0x8018f308u,0,(U72*)0x8018f2e8u,(U72*)0x8018f6bcu,(const B72*)0x8003de04u,0};}else{l=(Live106){193,90,25,(B72*)0x8017b5a4u,(B72*)0x8017b688u,(B72*)0x80183a34u,(U72*)0x8017b668u,(U72*)0x8017b9f4u,(const B72*)0x800445d4u,(const B72*)0x8004499cu};}return l;}
void resume106(U72 w){if(w>=2||SESSION72->world!=w||pending106!=w+1)return;Live106 l=live106(w);if(SESSION72->slot[w].size&&!restore106(SESSION72,w,&l))snapshot_error106=1;pending106=0;}
void checkpoint106(U72 w){if(w>=2||SESSION72->world!=w||pending106||snapshot_error106)return;Live106 l=live106(w);if(!capture106(SESSION72,w,&l))snapshot_error106=1;}

void respawn108(U72 w){if(w>=2)return;Live106 l=live106(w);if(!death108(SESSION72,w,&l,pending106,snapshot_error106))snapshot_error106=1;}
