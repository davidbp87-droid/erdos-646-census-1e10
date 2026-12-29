// Adversarial second implementation, different method: flip enumeration.
// Parity of v_p(n!) flips at n iff v_p(n) is odd, i.e. n=p^e*u, e odd, p∤u.
// Enumerate those n directly per block (no division of block entries), build flip
// masks, scan maintaining oddmask, recompute counts/least/max-gap/last/FNV and
// compare against results.json values passed via a plain table file table.txt
// (t least count max_gap gap_start gap_end last, one row per t).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static const int P[25]={2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};
int main(int argc,char**argv){
 uint64_t N=argc>1?strtoull(argv[1],NULL,10):10000000000ULL;
 const char*table=argc>2?argv[2]:"table.txt";
 const uint64_t B=10000000ULL;
 uint32_t*flip=malloc(B*4); if(!flip)return 1;
 uint64_t cnt[26]={0},last[26]={0},least[26]={0},maxgap[26]={0},gs[26]={0},ge[26]={0};
 uint64_t fnv=1469598103934665603ULL; uint32_t oddmask=0;
 for(uint64_t lo=2;lo<=N;lo+=B){
  uint64_t hi=lo+B-1; if(hi>N)hi=N; uint64_t sz=hi-lo+1;
  memset(flip,0,sz*4);
  for(int j=0;j<25;j++){
   uint64_t p=(uint64_t)P[j],pe=p;
   for(int e=1;;e+=2){
    // n=pe*u, u not divisible by p, lo<=n<=hi
    uint64_t umin=(lo+pe-1)/pe, umax=hi/pe;
    for(uint64_t u=umin;u<=umax;u++) if(u%p) flip[pe*u-lo]|=(1u<<j);
    if(pe>hi/(p*p)) break; pe*=p*p;
   }
  }
  for(uint64_t i=0;i<sz;i++){
   uint64_t n=lo+i; oddmask^=flip[i];
   int L=0; while(L<25&&!(oddmask&(1u<<L)))L++;
   fnv^=(uint64_t)(L+1); fnv*=1099511628211ULL;
   for(int t=1;t<=L;t++){cnt[t]++; if(!least[t])least[t]=n;
    if(last[t]&&n-last[t]>maxgap[t]){maxgap[t]=n-last[t];gs[t]=last[t];ge[t]=n;} last[t]=n;}
  }
  if((lo/B)%100==0) fprintf(stderr,"verify2 to %llu\n",(unsigned long long)hi);
 }
 printf("verify2 N=%llu fnv=%016llx cnt15=%llu cnt20=%llu cnt25=%llu\n",
  (unsigned long long)N,(unsigned long long)fnv,(unsigned long long)cnt[15],
  (unsigned long long)cnt[20],(unsigned long long)cnt[25]);
 FILE*f=fopen(table,"r"); if(!f){perror(table);return 1;}
 int bad=0;
 for(int t=1;t<=25;t++){int tt;unsigned long long a,b,c,d,e,g;
  if(fscanf(f,"%d %llu %llu %llu %llu %llu %llu",&tt,&a,&b,&c,&d,&e,&g)!=7){printf("table parse fail t=%d\n",t);return 1;}
  if(tt!=t||a!=least[t]||b!=cnt[t]||c!=maxgap[t]||d!=gs[t]||e!=ge[t]||g!=last[t]){
   printf("MISMATCH t=%d table %llu %llu %llu %llu %llu %llu vs verify2 %llu %llu %llu %llu %llu %llu\n",t,
    a,b,c,d,e,g,(unsigned long long)least[t],(unsigned long long)cnt[t],(unsigned long long)maxgap[t],
    (unsigned long long)gs[t],(unsigned long long)ge[t],(unsigned long long)last[t]); bad=1;}
 }
 fclose(f);
 printf(bad?"verify2 FAIL\n":"verify2 PASS (all 25 rows agree)\n");
 return bad;
}
