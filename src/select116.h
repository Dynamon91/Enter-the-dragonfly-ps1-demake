#ifndef SELECT116_H
#define SELECT116_H
/* Select largest complete square neighborhood fitting the existing two-arena
 * budget; never drop individual near blocks just to fit more distant ones. */
static int select116(const U8*idx,U32 len,int x,int z,int*out){
 if(!idx||!out||len!=16+BLOCKS18*60||rd18(idx)!=0x49445445u||rd18(idx+8)!=BLOCKS18||rd18(idx+12)!=(BLOCKS18==174?4096u:2048u)||x<-200000||x>200000||z<-200000||z>200000)return -1;
 int ax=anchor18(x),az=anchor18(z);
 for(int radius=2560;radius>=RADIUS18;radius-=256){
  int n=0;U32 total=0;int fit=1;
  for(int i=0;i<BLOCKS18;i++){
   const U8*e=idx+16+i*60;
   if((int)rd18(e+28)>ax+radius||(int)rd18(e+40)<ax-radius||(int)rd18(e+36)>az+radius||(int)rd18(e+48)<az-radius)continue;
   U32 size=rd18(e+8);if(size<64||size>CACHE_BYTES18)return -1;size=(size+2047)&~2047u;
   if(n==CAP18||size>ARENA22-total){fit=0;break;}out[n++]=i;total+=size;
  }
  if(fit&&n)return n;
 }
 return -1;
}
#endif
