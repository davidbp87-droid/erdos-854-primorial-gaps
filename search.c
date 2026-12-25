#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

static uint64_t rngstate;
static uint64_t rnd64(void){ rngstate ^= rngstate<<13; rngstate ^= rngstate>>7; rngstate ^= rngstate<<17; return rngstate; }
static int rndint(int n){ return (int)(rnd64() % (uint64_t)n); }
static double rnd01(void){ return (rnd64()>>11) * (1.0/9007199254740992.0); }

static int G;
static int primes[64]; static int P;
static int res[64];
static int covercnt[8192];
static int unc;
static int unclist[4096]; static int uncidx[8192];
static int *poslist[64][256];
static int poslen[64][256];
static int mark[8192]; static int markgen=1;
static double weight[8192];

static int allowed(int pi,int r){
  int p=primes[pi];
  if(r==0) return 0;
  if(r==((p - (G%p))%p)) return 0;
  return 1;
}
static void unc_add(int pos){ uncidx[pos]=unc; unclist[unc++]=pos; }
static void unc_remove(int pos){
  int i=uncidx[pos]; int last=unclist[--unc];
  unclist[i]=last; uncidx[last]=i; uncidx[pos]=-1;
}
static int delta_move(int pi,int newr){
  int oldr=res[pi]; if(oldr==newr) return 0;
  markgen++;
  for(int j=0;j<poslen[pi][newr];j++) mark[poslist[pi][newr][j]]=markgen;
  int delta=0;
  for(int j=0;j<poslen[pi][oldr];j++){
    int pos=poslist[pi][oldr][j];
    if(mark[pos]!=markgen && covercnt[pos]==1) delta++;
  }
  markgen++;
  for(int j=0;j<poslen[pi][oldr];j++) mark[poslist[pi][oldr][j]]=markgen;
  for(int j=0;j<poslen[pi][newr];j++){
    int pos=poslist[pi][newr][j];
    if(mark[pos]!=markgen && covercnt[pos]==0) delta--;
  }
  return delta;
}
static double delta_move_w(int pi,int newr){
  int oldr=res[pi]; if(oldr==newr) return 0;
  markgen++;
  for(int j=0;j<poslen[pi][newr];j++) mark[poslist[pi][newr][j]]=markgen;
  double delta=0;
  for(int j=0;j<poslen[pi][oldr];j++){
    int pos=poslist[pi][oldr][j];
    if(mark[pos]!=markgen && covercnt[pos]==1) delta+=weight[pos];
  }
  markgen++;
  for(int j=0;j<poslen[pi][oldr];j++) mark[poslist[pi][oldr][j]]=markgen;
  for(int j=0;j<poslen[pi][newr];j++){
    int pos=poslist[pi][newr][j];
    if(mark[pos]!=markgen && covercnt[pos]==0) delta-=weight[pos];
  }
  return delta;
}
static void apply_move(int pi,int newr){
  int oldr=res[pi]; if(oldr==newr) return;
  /* positions becoming uncovered: in old, not new, cnt==1 */
  markgen++;
  for(int j=0;j<poslen[pi][newr];j++) mark[poslist[pi][newr][j]]=markgen;
  for(int j=0;j<poslen[pi][oldr];j++){
    int pos=poslist[pi][oldr][j];
    if(mark[pos]!=markgen && covercnt[pos]==1) unc_add(pos);
  }
  markgen++;
  for(int j=0;j<poslen[pi][oldr];j++) mark[poslist[pi][oldr][j]]=markgen;
  for(int j=0;j<poslen[pi][newr];j++){
    int pos=poslist[pi][newr][j];
    if(mark[pos]!=markgen && covercnt[pos]==0) unc_remove(pos);
  }
  for(int j=0;j<poslen[pi][oldr];j++) covercnt[poslist[pi][oldr][j]]--;
  for(int j=0;j<poslen[pi][newr];j++) covercnt[poslist[pi][newr][j]]++;
  res[pi]=newr;
}
static void rebuild(void){
  memset(covercnt,0,sizeof(covercnt));
  for(int pi=0;pi<P;pi++) for(int j=0;j<poslen[pi][res[pi]];j++) covercnt[poslist[pi][res[pi]][j]]++;
  unc=0; for(int i=0;i<8192;i++) uncidx[i]=-1;
  for(int i=2;i<=G-2;i+=2) if(covercnt[i]==0) unc_add(i);
}

int main(int argc,char**argv){
  G = argc>1?atoi(argv[1]):634;
  long iters = argc>2?atol(argv[2]):2000000;
  uint64_t seed = argc>3?strtoull(argv[3],0,10):1;
  int restarts = argc>4?atoi(argv[4]):200;
  double walkp = argc>5?atof(argv[5]):0.05;
  rngstate = seed*2654435761ULL + 12345;
  int plim = argc>6?atoi(argv[6]):197;
  int iscomp[512]={0};
  for(int i=2;i<=plim;i++) if(!iscomp[i]){ if(i>2) primes[P++]=i; for(int j=i*i;j<=plim;j+=i) iscomp[j]=1; }
  for(int pi=0;pi<P;pi++){ int p=primes[pi];
    for(int r=0;r<p;r++){
      int target=(p-r)%p; int buf[4096]; int n=0;
      for(int i=2;i<=G-2;i+=2) if(i%p==target) buf[n++]=i;
      poslist[pi][r]=malloc(sizeof(int)*(n?n:1));
      memcpy(poslist[pi][r],buf,sizeof(int)*n);
      poslen[pi][r]=n;
    }
  }
  printf("G=%d oddprimes=%d maxprime=%d walkp=%.3f\n",G,P,primes[P-1],walkp); fflush(stdout);
  int best_global=1000000; int best_res[64];
  for(int restart=0; restart<restarts; restart++){
    memset(covercnt,0,sizeof(covercnt));
    for(int idx=P-1; idx>=0; idx--){
      int pi=idx; int p=primes[pi]; int bestr=-1; double bestscore=-1e100;
      for(int r=0;r<p;r++){ if(!allowed(pi,r)) continue;
        int gain=0; for(int j=0;j<poslen[pi][r];j++) if(covercnt[poslist[pi][r][j]]==0) gain++;
        double score=gain + rnd01()*3.0;
        if(score>bestscore){bestscore=score;bestr=r;}
      }
      res[pi]=bestr;
      for(int j=0;j<poslen[pi][bestr];j++) covercnt[poslist[pi][bestr][j]]++;
    }
    unc=0; for(int i=0;i<8192;i++) uncidx[i]=-1;
    for(int i=2;i<=G-2;i+=2){ weight[i]=1.0; if(covercnt[i]==0) unc_add(i); }
    int best=unc; int best_local[64]; memcpy(best_local,res,sizeof(res));
    long since_best=0;
    for(long it=0; it<iters && unc>0; it++){
      since_best++;
      if(since_best>200000){
        memcpy(res,best_local,sizeof(res)); rebuild();
        int k=2+rndint(6);
        for(int t=0;t<k;t++){ int pi=rndint(P); int nr; do{nr=rndint(primes[pi]);}while(!allowed(pi,nr)); apply_move(pi,nr); }
        since_best=0;
        continue;
      }
      int pos=unclist[rndint(unc)];
      if(rnd01()<walkp){
        int done=0;
        for(int trial=0;trial<30 && !done;trial++){
          int pi=rndint(P); int p=primes[pi]; int nr=(p-(pos%p))%p;
          if(nr!=res[pi] && allowed(pi,nr)){ apply_move(pi,nr); done=1; }
        }
        if(!done) continue;
      }else{
        double bestd=1e100; int cand_pi[64]; int cand_r[64]; int nc=0;
        for(int pi=0;pi<P;pi++){ int p=primes[pi]; int nr=(p-(pos%p))%p;
          if(nr==res[pi] || !allowed(pi,nr)) continue;
          double d=delta_move_w(pi,nr);
          if(d<bestd-1e-9){bestd=d; nc=0; cand_pi[nc]=pi; cand_r[nc]=nr; nc++;}
          else if(d<bestd+1e-9 && nc<64){cand_pi[nc]=pi; cand_r[nc]=nr; nc++;}
        }
        if(nc==0) continue;
        int c=rndint(nc);
        if(bestd<0){
          apply_move(cand_pi[c],cand_r[c]);
        }else{
          /* breakout: raise weights of uncovered positions */
          for(int j=0;j<unc;j++) weight[unclist[j]]+=1.0;
          if(rnd01()<0.5) apply_move(cand_pi[c],cand_r[c]);
          if(it%5000==4999){
            for(int i=2;i<=G-2;i+=2){ weight[i]*=0.5; if(weight[i]<1.0) weight[i]=1.0; }
          }
        }
      }
      if(unc<best){best=unc; memcpy(best_local,res,sizeof(res)); since_best=0;}
    }
    printf("restart %d best_uncovered %d\n",restart,best); fflush(stdout);
    if(best<best_global){best_global=best; memcpy(best_res,best_local,sizeof(res));
      printf("NEW BEST %d residues:",best_global);
      for(int pi=0;pi<P;pi++) printf(" %d:%d",primes[pi],best_res[pi]);
      printf("\n"); fflush(stdout);
      if(best_global==0) break;
    }
  }
  printf("FINAL best_uncovered %d\nresidues:",best_global);
  for(int pi=0;pi<P;pi++) printf(" %d:%d",primes[pi],best_res[pi]);
  printf("\n");
  return best_global==0?0:1;
}
