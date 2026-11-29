#!/usr/bin/env python3
"""Exercise the actual cache header with synthetic, not original, animation data."""
import pathlib, shutil, subprocess, tempfile, os, sys
ROOT=pathlib.Path(__file__).resolve().parents[1]
HEADER=pathlib.Path(sys.argv[1]) if len(sys.argv)>1 else ROOT/'src/quest_decode83.h'
with tempfile.TemporaryDirectory() as td:
    d=pathlib.Path(td)
    shutil.copyfile(HEADER,d/'quest_decode83.h')
    (d/'quest_anim.h').write_text('''#include <stdint.h>
typedef struct {unsigned a,b,w;} QuestSample;
static inline int qa_lerp(int a,int b,unsigned w){return (a*(int)(256-w)+b*(int)w)/256;}
''')
    blob=[]; offsets=[]
    for m in range(3):
        row=[]
        for f in range(12):
            row.append(len(blob)); blob.extend([131, m*12+f, 255-(m*12+f), 128, 127, 3])
        row.append(len(blob)); offsets.append(row)
    (d/'quest_packed83.h').write_text('#define QA83_MAX 8\nstatic const unsigned qa83_stride[]={8,8,8};\nstatic const unsigned qa83_offsets[3][13]={'+','.join('{'+','.join(map(str,r))+'}' for r in offsets)+'};\nstatic const unsigned char qa83_blob[]={'+','.join(map(str,blob))+'};\n')
    (d/'test.c').write_text(r'''#include <assert.h>
#include <stdio.h>
#include "quest_decode83.h"
static unsigned yields;
static void y(void){yields++;}
static int expected(unsigned m,unsigned f,unsigned o){unsigned x=m*12+f;return o==0?(int)x:o==1?-(int)x-1:o==2?-128:o==3?127:0;}
static unsigned run(PoseCache83*c,unsigned m,QuestSample idle,QuestSample talk,unsigned blend,int cold){const int8_t*p[4]={0};unsigned f[4]={idle.a,idle.b,talk.a,talk.b},count=blend?4:2,unique=0,mask=0,old=c->decodes;unsigned pre=yields;
 for(unsigned i=0;i<count;i++){if(!(mask&(1u<<f[i])))unique++;mask|=1u<<f[i];}
 assert(qa83_prepare(c,m,idle,talk,blend,p,y));unsigned n=c->decodes-old;assert(yields-pre==n);
 for(unsigned i=0;i<count;i++)for(unsigned o=0;o<8;o++)assert(p[i][o]==expected(m,f[i],o));
 for(unsigned o=0;o<8;o++){int a=qa_lerp(expected(m,idle.a,o),expected(m,idle.b,o),idle.w);int exp=blend?qa_lerp(a,qa_lerp(expected(m,talk.a,o),expected(m,talk.b,o),talk.w),blend):a;assert(qa83_component(p,o,idle,talk,blend)==exp);}
#ifndef BASELINE
 if(cold)assert(n==unique);else assert(n<=unique);
 for(unsigned i=0;i<count;i++)for(unsigned j=0;j<i;j++)if(f[i]==f[j])assert(p[i]==p[j]);
#endif
 return n;}
int main(void){unsigned long total=0, cases=0;PoseCache83 warm={0};for(unsigned m=0;m<3;m++)for(unsigned a=0;a<12;a++)for(unsigned b=0;b<12;b++)for(unsigned c=0;c<12;c++)for(unsigned d=0;d<12;d++){PoseCache83 cold={0};QuestSample idle={a,b,91},talk={c,d,173};total+=run(&cold,m,idle,talk,137,1);run(&warm,m,idle,talk,137,0);cases++;}
 unsigned long idle_decodes=0;for(unsigned m=0;m<3;m++)for(unsigned a=0;a<12;a++)for(unsigned b=0;b<12;b++){PoseCache83 cold={0};QuestSample idle={a,b,91},talk={0,0,0};idle_decodes+=run(&cold,m,idle,talk,0,1);}
 PoseCache83 edge={0};QuestSample same={3,3,0};unsigned n=run(&edge,0,same,same,256,1);printf("%lu cold + %lu warm blend cases, %lu cold decodes; 432 idle cases, %lu decodes; repeated-frame decodes: %u\n",cases,cases,total,idle_decodes,n);
#ifdef BASELINE
 assert(total==248832&&idle_decodes==864&&n==4);
#else
 assert(total==219420&&idle_decodes==828&&n==1);
#endif
 const int8_t*p[4];assert(!qa83_prepare(&edge,3,same,same,256,p,y));assert(!qa83_prepare(&edge,0,same,same,257,p,y));puts("All decoded bytes and blended components match reference");return 0;}
''')
    flags=['-DBASELINE'] if os.environ.get('BASELINE') else []
    subprocess.run([os.environ.get('CC','cc'),'-O2','-std=c99',*flags,str(d/'test.c'),'-o',str(d/'test')],check=True)
    subprocess.run([str(d/'test')],check=True)
