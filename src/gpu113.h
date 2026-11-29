#ifndef GPU113_H
#define GPU113_H
/* GP0 FIFO readiness applies to a complete command, not each word of its header.
 * The caller emits only the listed commands; image payload is counted separately.
 * No DMA active: CPU feeds bounded packets (<=7 words) into a ready FIFO. */
static u32 gp113_buf[7],gp113_have,gp113_need,gp113_image;
static void gpu113_fault(void){GP1=0x01000000;RETURN109();for(;;){}}
static void gpu113_ready(void){for(u32 i=0;i<8000000u;i++)if(GP1&(1u<<28))return;gpu113_fault();}
static void gp(u32 x){
 if(gp113_image){gpu113_ready();GP0=x;gp113_image--;return;}
 if(!gp113_have){unsigned cmd=x>>24;switch(cmd){case 0x01:case 0x1f:case 0xe1:case 0xe2:case 0xe3:case 0xe4:case 0xe5:case 0xe6:gp113_need=1;break;case 0x02:case 0x60:case 0xa0:gp113_need=3;break;case 0x20:gp113_need=4;break;case 0x24:case 0x25:case 0x27:gp113_need=7;break;default:gpu113_fault();return;}}
 gp113_buf[gp113_have++]=x;if(gp113_have!=gp113_need)return;
 if((gp113_buf[0]>>24)==0xa0){u32 dim=gp113_buf[2],w=((dim-1)&1023)+1,h=(((dim>>16)-1)&511)+1;gp113_image=(w*h+1)/2;}
 gpu113_ready();for(u32 i=0;i<gp113_need;i++)GP0=gp113_buf[i];gp113_have=0;
}
#endif
