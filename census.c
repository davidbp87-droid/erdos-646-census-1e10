// Erdős #646 finite census: A_t = {n>=2: v_p(n!) even for first t primes}, t=1..25, n<=N.
// Method: segmented division. In each block, rem[i]=n; for each prime p_i<=97 divide
// p_i out of multiples, recording flip bit i iff v_{p_i}(n) is odd. Scanning n in order,
// oddmask ^= flip[n] gives parity vector of v_p(n!) (since v_p(n!)-v_p((n-1)!)=v_p(n)).
// L(n)=number of initial even parities (capped 25); n in A_t iff L(n)>=t.
// Checkpoint (atomic rename) after every block; --resume continues.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static const int P[25]={2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};
static uint64_t cnt[26],last[26],least[26],maxgap[26],gs[26],ge[26];
static uint64_t snap5m[26],snap100m[26],snap1g[26]; static int have5=0,have100=0,have1g=0;
static uint64_t fnv=1469598103934665603ULL;
static FILE *listf=NULL;
static void save_ckpt(const char*path,uint64_t next,uint32_t oddmask){
 char tmp[512]; snprintf(tmp,sizeof tmp,"%s.tmp",path);
 FILE*f=fopen(tmp,"w"); if(!f){perror("ckpt");exit(1);}
 fprintf(f,"%llu %u %llu %d %d %d\n",(unsigned long long)next,oddmask,(unsigned long long)fnv,have5,have100,have1g);
 for(int t=1;t<=25;t++) fprintf(f,"%llu %llu %llu %llu %llu %llu %llu %llu %llu\n",
  (unsigned long long)cnt[t],(unsigned long long)last[t],(unsigned long long)least[t],
  (unsigned long long)maxgap[t],(unsigned long long)gs[t],(unsigned long long)ge[t],
  (unsigned long long)snap5m[t],(unsigned long long)snap100m[t],(unsigned long long)snap1g[t]);
 fclose(f); rename(tmp,path);
}
static int load_ckpt(const char*path,uint64_t*next,uint32_t*oddmask){
 FILE*f=fopen(path,"r"); if(!f) return 0;
 unsigned long long nx,fn; unsigned om;
 if(fscanf(f,"%llu %u %llu %d %d %d",&nx,&om,&fn,&have5,&have100,&have1g)!=6){fclose(f);return 0;}
 *next=nx;*oddmask=om;fnv=fn;
 for(int t=1;t<=25;t++){unsigned long long a,b,c,d,e,g,h,i,k;
  if(fscanf(f,"%llu %llu %llu %llu %llu %llu %llu %llu %llu",&a,&b,&c,&d,&e,&g,&h,&i,&k)!=9){fclose(f);return 0;}
  cnt[t]=a;last[t]=b;least[t]=c;maxgap[t]=d;gs[t]=e;ge[t]=g;snap5m[t]=h;snap100m[t]=i;snap1g[t]=k;}
 fclose(f); return 1;
}
int main(int argc,char**argv){
 uint64_t N=10000000000ULL; const char*ckpt="checkpoint.txt"; int resume=0;
 for(int i=1;i<argc;i++){
  if(!strcmp(argv[i],"--resume")) resume=1;
  else if(!strcmp(argv[i],"--ckpt")&&i+1<argc) ckpt=argv[++i];
  else N=strtoull(argv[i],NULL,10);
 }
 const uint64_t B=10000000ULL;
 uint64_t *rem=malloc(B*8); uint32_t *flip=malloc(B*4);
 if(!rem||!flip){fprintf(stderr,"oom\n");return 1;}
 uint64_t start=2; uint32_t oddmask=0;
 // parity at n=1: all v_p(1!)=0 even, oddmask=0. Scan starts at n=2 applying flip[2]...
 if(resume&&load_ckpt(ckpt,&start,&oddmask)) fprintf(stderr,"resumed at %llu\n",(unsigned long long)start);
 listf=fopen(resume?"elements_t19plus.csv":"elements_t19plus.csv",resume?"a":"w");
 if(!resume) fprintf(listf,"n,L\n");
 for(uint64_t lo=start;lo<=N;lo+=B){
  uint64_t hi=lo+B-1; if(hi>N)hi=N; uint64_t sz=hi-lo+1;
  for(uint64_t i=0;i<sz;i++){rem[i]=lo+i;flip[i]=0;}
  for(int j=0;j<25;j++){
   uint32_t p=(uint32_t)P[j];
   uint64_t first=((lo+p-1)/p)*p;
   for(uint64_t m=first;m<=hi;m+=p){
    uint64_t i=m-lo; uint64_t r=rem[i]; int c=0;
    while(r%p==0){r/=p;c^=1;}
    rem[i]=r; if(c) flip[i]|=(1u<<j);
   }
  }
  for(uint64_t i=0;i<sz;i++){
   uint64_t n=lo+i; oddmask^=flip[i];
   int L=0; while(L<25&&!(oddmask&(1u<<L))) L++;
   fnv^=(uint64_t)(L+1); fnv*=1099511628211ULL;
   for(int t=1;t<=L;t++){
    cnt[t]++; if(!least[t])least[t]=n;
    if(last[t]&&n-last[t]>maxgap[t]){maxgap[t]=n-last[t];gs[t]=last[t];ge[t]=n;}
    last[t]=n;
   }
   if(L>=19) fprintf(listf,"%llu,%d\n",(unsigned long long)n,L);
   if(n==5000000ULL){memcpy(snap5m,cnt,sizeof cnt);have5=1;}
   if(n==100000000ULL){memcpy(snap100m,cnt,sizeof cnt);have100=1;}
   if(n==1000000000ULL){memcpy(snap1g,cnt,sizeof cnt);have1g=1;}
  }
  fflush(listf);
  save_ckpt(ckpt,hi+1,oddmask);
  fprintf(stderr,"block to %llu cnt25=%llu\n",(unsigned long long)hi,(unsigned long long)cnt[25]);
 }
 fclose(listf);
 FILE*o=fopen("results.json","w");
 fprintf(o,"{\n\"N\": %llu,\n\"fnv_L\": \"%016llx\",\n\"rows\": [\n",(unsigned long long)N,(unsigned long long)fnv);
 for(int t=1;t<=25;t++)
  fprintf(o,"%s{\"t\":%d,\"p_t\":%d,\"least\":%llu,\"count\":%llu,\"count_5m\":%llu,\"count_100m\":%llu,\"count_1g\":%llu,\"max_gap\":%llu,\"gap_start\":%llu,\"gap_end\":%llu,\"last\":%llu}",
   t>1?",\n":"",t,P[t-1],(unsigned long long)least[t],(unsigned long long)cnt[t],
   (unsigned long long)snap5m[t],(unsigned long long)snap100m[t],(unsigned long long)snap1g[t],(unsigned long long)maxgap[t],
   (unsigned long long)gs[t],(unsigned long long)ge[t],(unsigned long long)last[t]);
 fprintf(o,"\n]}\n"); fclose(o);
 printf("DONE N=%llu fnv=%016llx cnt15=%llu cnt20=%llu cnt25=%llu\n",(unsigned long long)N,
  (unsigned long long)fnv,(unsigned long long)cnt[15],(unsigned long long)cnt[20],(unsigned long long)cnt[25]);
 return 0;
}
