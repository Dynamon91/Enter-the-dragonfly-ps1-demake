/* CD-ROM XA Mode 2 Form 1: cooked 2048-byte sectors <-> raw 2352-byte sectors.
 * No license/security sectors, subchannel data or Form 2 support. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define LIMIT 449850u
static uint32_t edc_table[256];
static uint8_t forward[256],backward[256];
static void init(void){for(unsigned i=0;i<256;i++){uint32_t x=i;for(unsigned j=0;j<8;j++)x=(x>>1)^((x&1)?0xd8018001u:0);edc_table[i]=x;unsigned f=(i<<1)^((i&128)?0x11d:0);forward[i]=f;backward[i^f]=i;}}
static uint32_t edc(const uint8_t*p,unsigned n){uint32_t c=0;while(n--)c=(c>>8)^edc_table[(c^*p++)&255];return c;}
static void ecc(const uint8_t*p,unsigned major,unsigned minor,unsigned mult,unsigned inc,uint8_t*out){unsigned size=major*minor;for(unsigned m=0;m<major;m++){unsigned i=(m>>1)*mult+(m&1);uint8_t a=0,b=0;for(unsigned k=0;k<minor;k++){uint8_t v=p[i];i+=inc;if(i>=size)i-=size;a=forward[a^v];b^=v;}a=backward[forward[a]^b];out[m]=a;out[m+major]=a^b;}}
static uint8_t bcd(unsigned n){return (uint8_t)(((n/10)<<4)|(n%10));}
static void encode(unsigned lba,const uint8_t*payload,uint8_t*r){memset(r,0,2352);memset(r+1,255,10);r[18]=r[22]=8;memcpy(r+24,payload,2048);uint32_t c=edc(r+16,2056);for(unsigned i=0;i<4;i++)r[2072+i]=(uint8_t)(c>>(8*i));ecc(r+12,86,24,2,86,r+2076);ecc(r+12,52,43,86,88,r+2248);unsigned t=lba+150;r[12]=bcd(t/4500);r[13]=bcd(t/75%60);r[14]=bcd(t%75);r[15]=2;}
static int run(FILE*iso,FILE*raw,int verify){uint8_t p[2048],expected[2352],actual[2352];unsigned lba=0;size_t n;while((n=fread(p,1,sizeof p,iso))!=0){if(n!=sizeof p||lba>=LIMIT){fprintf(stderr,"Invalid cooked length at LBA %u\n",lba);return 0;}encode(lba,p,expected);if(verify){if(fread(actual,1,sizeof actual,raw)!=sizeof actual||memcmp(expected,actual,sizeof actual)){fprintf(stderr,"Raw mismatch at LBA %u\n",lba);return 0;}}else if(fwrite(expected,1,sizeof expected,raw)!=sizeof expected)return 0;lba++;}if(ferror(iso)||ferror(raw)||!lba||(verify&&(fgetc(raw)!=EOF||ferror(raw))))return 0;printf("%u sectors %s\n",lba,verify?"verified byte-for-byte (sync, MSF, subheader, payload, EDC, ECC)":"encoded");return 1;}
int main(int argc,char**argv){if(argc!=4||(strcmp(argv[1],"encode")&&strcmp(argv[1],"verify"))||!strcmp(argv[2],argv[3])){fprintf(stderr,"Usage: raw98 encode|verify input.iso output.bin\n");return 2;}int verify=!strcmp(argv[1],"verify");FILE*iso=fopen(argv[2],"rb");if(!iso){perror(argv[2]);return 1;}/* C11 exclusive create prevents clobbering input or existing images. */FILE*raw=fopen(argv[3],verify?"rb":"wbx");if(!raw){perror(argv[3]);fclose(iso);return 1;}init();int ok=run(iso,raw,verify);if(fclose(raw))ok=0;fclose(iso);if(!ok&&!verify)remove(argv[3]);return ok?0:1;}
