#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int K,D; int a[64]; unsigned char cnt[512]; long long nodes=0; int found=0;
int Ltab[32]={0,0,1,2,3,5,7,10,13,17,21,26,30,36,43,50,57,58,66,74,83,92,102,112,123,134,146,158,171,184,198,212};
int try_add(int idx,int x){ // a[0..idx-1] chosen, add x as a[idx]
 for(int i=0;i<idx;i++) if(cnt[x+a[i]]>=2) return 0;
 if(cnt[2*x]>=2) return 0;
 for(int i=0;i<idx;i++) cnt[x+a[i]]++;
 cnt[2*x]++; a[idx]=x; return 1;
}
void undo(int idx,int x){ for(int i=0;i<idx;i++) cnt[x+a[i]]--; cnt[2*x]--; }
void dfs(int idx,int start){
 if(found) return; nodes++;
 if(idx==K){ if(a[K-1]==D){found=1; printf("FOUND"); for(int i=0;i<K;i++)printf(" %d",a[i]); printf("\n");} return; }
 int rem=K-idx;
 // x must leave room: D-x >= Ltab[rem] if rem<=16 use exact, else weak; also x<=D-rem+1
 int xmax=D-rem+1;
 if(rem<=16){ int t=D-Ltab[rem]; if(t<xmax)xmax=t; }
 for(int x=start;x<=xmax;x++){
   if(idx==1 && x*2>=D) break; // reflection symmetry a1<D/2 (D>1)
   if(idx==K-1 && x!=D) continue;
   if(try_add(idx,x)){ dfs(idx+1,x+1); undo(idx,x); if(found)return; }
 }
}
int main(int argc,char**argv){K=atoi(argv[1]);D=atoi(argv[2]);
 if(K==1){printf("FOUND 0\n");return 0;}
 a[0]=0;cnt[0]=1; dfs(1,1);
 printf("k=%d D=%d found=%d nodes=%lld\n",K,D,found,nodes); return 0;}
