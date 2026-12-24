#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
static uint64_t rngs;
static uint64_t rnd(){rngs^=rngs<<13;rngs^=rngs>>7;rngs^=rngs<<17;return rngs;}
static double rndd(){return (rnd()>>11)*(1.0/9007199254740992.0);}
#define K 17
static int viol(int*a){
 int cnt[512]={0};
 for(int i=0;i<K;i++)for(int j=i;j<K;j++)cnt[a[i]+a[j]]++;
 int v=0;for(int s=0;s<512;s++)if(cnt[s]>2)v+=cnt[s]-2;
 return v;
}
int main(int argc,char**argv){
 int Dlo=atoi(argv[1]),Dhi=atoi(argv[2]);
 long long iters=atoll(argv[3]); int trials=atoi(argv[4]);
 for(int D=Dhi;D>=Dlo;D--){
  int best=999,besta[K];
  for(int tr=0;tr<trials&&best>0;tr++){
   rngs=(argc>5?strtoull(argv[5],0,10):1234567ULL)+D*1000003ULL+tr*2654435761ULL;
   int a[K],in[256]={0};a[0]=0;a[K-1]=D;in[0]=in[D]=1;int m=1;
   while(m<K-1){int x=1+rnd()%(D-1);if(!in[x]){in[x]=1;a[m++]=x;}}
   int cur=viol(a);double T=0.8;
   for(long long it=0;it<iters&&cur>0;it++){
    int i=1+rnd()%(K-2);int old=a[i];int nw=1+rnd()%(D-1);
    if(in[nw])continue;
    a[i]=nw;int v=viol(a);
    if(v<=cur||rndd()<exp(-(v-cur)/T)){in[old]=0;in[nw]=1;cur=v;}
    else a[i]=old;
    T*=0.999995;
   }
   if(cur<best){best=cur;memcpy(besta,a,sizeof a);}
  }
  for(int i=0;i<K;i++)for(int j=i+1;j<K;j++)if(besta[j]<besta[i]){int t=besta[i];besta[i]=besta[j];besta[j]=t;}
  printf("D=%d bestviol=%d set:",D,best);
  for(int i=0;i<K;i++)printf(" %d",besta[i]);
  printf("\n");fflush(stdout);
 }
 return 0;
}
