// verify every line "start d" with deterministic Miller-Rabin (no primesieve)
#include <stdio.h>
#include <stdint.h>
typedef unsigned __int128 u128; typedef uint64_t u64;
static u64 mulm(u64 a,u64 b,u64 m){return (u128)a*b%m;}
static u64 powm(u64 a,u64 e,u64 m){u64 r=1;a%=m;while(e){if(e&1)r=mulm(r,a,m);a=mulm(a,a,m);e>>=1;}return r;}
static int isp(u64 n){ static const u64 B[]={2,3,5,7,11,13,17,19,23,29,31,37};
  if(n<2)return 0; for(int i=0;i<12;i++){if(n%B[i]==0)return n==B[i];}
  u64 d=n-1;int s=0;while(!(d&1)){d>>=1;s++;}
  for(int i=0;i<12;i++){u64 x=powm(B[i],d,n); if(x==1||x==n-1)continue; int ok=0; for(int r=1;r<s;r++){x=mulm(x,x,n); if(x==n-1){ok=1;break;}} if(!ok)return 0;} return 1;}
int main(){ u64 s,d,n=0,fail=0;
  while(scanf("%lu %lu",&s,&d)==2){ n++; int ok=1;
    for(int j=0;j<6;j++) if(!isp(s+j*d)) ok=0;
    for(u64 x=s+1;x<s+5*d && ok;x++){ if((x-s)%d==0) continue; if(isp(x)) ok=0; }
    u64 p=s-1; while(!isp(p)) p--; if(p==s-d) ok=0;
    u64 q=s+5*d+1; while(!isp(q)) q++; if(q==s+6*d) ok=0;
    if(!ok){fail++; printf("FAIL %lu %lu\n",s,d);} }
  printf("lines %lu fail %lu\n",n,fail); }
