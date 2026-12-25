// Independent CPAP census for last terms in (lo,hi].
// usage: mycount lo hi src outfile   src = own | ps
// own: my own segmented odd-only sieve; ps: primesieve generate_primes per segment.
// Logic: primes are generated on [lo-M, hi+M]; for each prime with index i we compare gaps directly.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cmath>
#include <vector>
#include <string>
#include <primesieve.hpp>
typedef uint64_t u64;
static std::vector<uint32_t> small;
static void mk_small(u64 lim){ std::vector<char> c(lim+1,1); c[0]=c[1]=0; for(u64 i=2;i*i<=lim;i++) if(c[i]) for(u64 j=i*i;j<=lim;j+=i) c[j]=0; for(u64 i=2;i<=lim;i++) if(c[i]) small.push_back(i); }
// sieve [a,b) (a odd-aligned arbitrary) and append primes
static void own_seg(u64 a,u64 b,std::vector<u64>&out){
  // represent odd numbers in [a,b)
  if(a%2==0) a++;
  if(a>=b) return;
  u64 n=(b-a+1)/2; // odd numbers a, a+2, ..., < b
  static std::vector<unsigned char> s; s.assign(n,1);
  for(size_t t=1;t<small.size();t++){ u64 p=small[t]; if(p*p>=b) break;
    u64 st=p*p; if(st<a){ st=((a+p-1)/p)*p; if(st%2==0) st+=p; }
    for(u64 j=(st-a)/2;j<n;j+=p) s[j]=0; }
  for(u64 j=0;j<n;j++) if(s[j]){ u64 x=a+2*j; if(x>1) out.push_back(x);} // assumes a>2
}
int main(int argc,char**argv){
  u64 lo=strtoull(argv[1],0,10), hi=strtoull(argv[2],0,10); bool own=!strcmp(argv[3],"own"); FILE*L=fopen(argv[4],"w");
  const u64 M=1000000; u64 A=lo>M+3?lo-M:3, B=hi+M;
  if(own) mk_small((u64)sqrtl((long double)B)+10);
  // ring of recent primes
  const int R=64; u64 ring[R]; u64 nidx=0; // nidx = number of primes seen
  u64 W[16]={0},Bk[16]={0},cnt=0; u64 maxrun=0;
  auto P=[&](u64 back)->u64{ return ring[(nidx-1-back)%R]; }; // back=0 newest
  auto gapb=[&](u64 back)->u64{ return P(back)-P(back+1); }; // gap ending at P(back)
  std::vector<u64> buf;
  const u64 SEG=1ULL<<24;
  for(u64 a=A;a<B;a+=SEG){ u64 b=a+SEG<B?a+SEG:B; buf.clear();
    if(own) own_seg(a,b,buf); else { primesieve::generate_primes(a,b-1,&buf); }
    for(u64 p:buf){ ring[nidx%R]=p; nidx++;
      if(nidx<20) continue;
      u64 q=P(0);
      if(q>lo && q<=hi){ cnt++;
        // windows ending at q: k primes => k-1 equal gaps ending at q
        u64 g=gapb(0); int e=1; while(e<15 && gapb(e)==g) e++; // e = number of equal gaps ending at q
        for(int k=3;k<=e+1&&k<16;k++) W[k]++;
        if(e+1>=6) fprintf(L,"%lu %lu %d\n",q-(u64)e*g,g,e+1);
      }
      // block ending at P(1): gap(1)==gap(2) and gap(0)!=gap(1)
      u64 r=P(1);
      if(r>lo && r<=hi){ u64 g=gapb(1); if(gapb(2)==g && gapb(0)!=g){ int e=1; while(e<15 && gapb(1+e)==g) e++; int len=e+1; if(len>=16) len=15; Bk[len]++; } }
    }
  }
  // sanity: the last prime must exceed hi so every block ending <=hi was closed
  if(P(0)<=hi+10000){ fprintf(stderr,"margin too small\n"); return 1; }
  fclose(L);
  printf("lo %lu hi %lu cnt %lu\n",lo,hi,cnt);
  for(int k=3;k<=8;k++) printf("k %d win %lu blk %lu\n",k,W[k],Bk[k]);
}
