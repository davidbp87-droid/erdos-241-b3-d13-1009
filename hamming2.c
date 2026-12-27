/* Like hamming.c but candidate-list filtering: candidates compatible with
   fixed subset precomputed; recursion filters remaining candidates.
   Usage: hamming2 r Dmax seedcsv [subset_lo subset_hi] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int seed[13], Dmax, R;
static int freq[10000], cur[13], ncur, inseed[10000];
static long long nodes=0, leaves=0, tryadds=0;
static int seen[10000]; static int seentok=0;
static int try_add(int v){
  tryadds++; seentok++;
  int s3=3*v; if(freq[s3]) return 0; seen[s3]=seentok;
  for(int i=0;i<ncur;i++){ int s=2*v+cur[i]; if(freq[s]||seen[s]==seentok) return 0; seen[s]=seentok; }
  for(int i=0;i<ncur;i++) for(int j=i;j<ncur;j++){ int s=v+cur[i]+cur[j];
    if(freq[s]||seen[s]==seentok) return 0; seen[s]=seentok; }
  return 1;
}
static void add_elem(int v,int delta){
  for(int i=0;i<ncur;i++) for(int j=i;j<ncur;j++) freq[v+cur[i]+cur[j]]+=delta;
  for(int i=0;i<ncur;i++) freq[2*v+cur[i]]+=delta;
  freq[3*v]+=delta;
}
static void rec(int depth,int *cand,int ncand){
  nodes++;
  if(depth==R){ leaves++;
    int A[13]; memcpy(A,cur,13*sizeof(int));
    for(int i=0;i<13;i++)for(int j=i+1;j<13;j++)if(A[j]<A[i]){int t=A[i];A[i]=A[j];A[j]=t;}
    printf("SOLUTION diameter=%d set=",A[12]-A[0]);
    for(int i=0;i<13;i++)printf("%d%s",A[i],i<12?",":"\n"); fflush(stdout); return; }
  int rem=R-depth;
  for(int i=0;i+rem-1<ncand;i++){
    int v=cand[i];
    if(!try_add(v)) continue;
    add_elem(v,1); cur[ncur++]=v;
    if(depth+1==R){ rec(depth+1,cand,0); }
    else {
      int next[1200]; int nn=0;
      for(int j=i+1;j<ncand;j++) if(try_add(cand[j])) next[nn++]=cand[j];
      if(nn>=rem-1) rec(depth+1,next,nn);
    }
    ncur--; add_elem(v,-1);
  }
}
int main(int argc,char**argv){
  R=atoi(argv[1]); Dmax=atoi(argv[2]);
  char *s=argv[3],*tok=strtok(s,","); int ns=0;
  while(tok){ seed[ns++]=atoi(tok); tok=strtok(NULL,","); }
  if(ns!=13) return 2;
  for(int i=0;i<13;i++) inseed[seed[i]]=1;
  int lo=argc>4?atoi(argv[4]):0, hi=argc>5?atoi(argv[5]):1000000000;
  int min0=argc>6&&strcmp(argv[6],"min0")==0;
  long long subsets=0, skipped=0;
  for(int mask=0;mask<(1<<13);mask++){
    if(__builtin_popcount(mask)!=13-R) continue;
    if(subsets<lo||subsets>=hi){subsets++;continue;}
    subsets++;
    memset(freq,0,sizeof(freq)); ncur=0; int ok=1;
    for(int i=0;i<13;i++) if((mask>>i&1)&&seed[i]>Dmax) ok=0;
    if(min0&&seed[0]==0&&!(mask&1)) ok=0; /* wlog min=0 by translation; chosen excludes seed values */
    if(!ok){skipped++;continue;}
    for(int i=0;i<13;i++) if(mask>>i&1){
      if(!try_add(seed[i])){ok=0;break;}
      add_elem(seed[i],1); cur[ncur++]=seed[i];
    }
    if(!ok){skipped++;continue;}
    int cand[1200]; int nc=0;
    for(int v=0;v<=Dmax;v++) if(!inseed[v]&&try_add(v)) cand[nc++]=v;
    if(nc>=R) rec(0,cand,nc);
    if(subsets%100==0) fprintf(stderr,"subset %lld nodes=%lld tryadds=%lld leaves=%lld\n",subsets,nodes,tryadds,leaves);
  }
  printf("DONE r=%d Dmax=%d subsets=%lld skipped=%lld nodes=%lld tryadds=%lld solutions=%lld\n",R,Dmax,subsets,skipped,nodes,tryadds,leaves);
  return 0;
}
