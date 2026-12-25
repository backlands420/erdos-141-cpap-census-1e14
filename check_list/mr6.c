// Independent check of every listed CPAP-6: 6 primes start+i*d, no prime strictly between consecutive terms,
// and no 7th term (previous prime is not start-d with start-d prime... i.e. start-d prime and no prime in (start-d,start); same at the end).
#include <stdio.h>
#include <stdint.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
static u64 mulm(u64 a,u64 b,u64 m){return (u128)a*b%m;}
static u64 powm(u64 a,u64 e,u64 m){u64 r=1;a%=m;while(e){if(e&1)r=mulm(r,a,m);a=mulm(a,a,m);e>>=1;}return r;}
static int isp(u64 n){ if(n<2)return 0; static const u64 sp[]={2,3,5,7,11,13,17,19,23,29,31,37}; for(int i=0;i<12;i++){if(n%sp[i]==0)return n==sp[i];}
 u64 d=n-1;int s=0;while(!(d&1)){d>>=1;s++;} for(int i=0;i<12;i++){u64 x=powm(sp[i],d,n); if(x==1||x==n-1)continue; int ok=0; for(int r=1;r<s;r++){x=mulm(x,x,n); if(x==n-1){ok=1;break;}} if(!ok)return 0;} return 1;}
static int gapfree(u64 a,u64 b){ for(u64 m=a+1;m<b;m++) if(isp(m)) return 0; return 1; }
int main(){ char tag[16]; u64 st,d,last; long n=0,bad=0;
 while(scanf("%15s start %llu d %llu last %llu",tag,&st,&d,&last)==4){ n++; int ok=1;
  for(int i=0;i<6;i++) if(!isp(st+i*d)) ok=0;
  for(int i=0;i<5;i++) if(!gapfree(st+i*d,st+(i+1)*d)) ok=0;
  if(last!=st+5*d) ok=0;
  // not extendable to 7 consecutive: either st-d not prime or a prime in (st-d,st); same after
  if(isp(st-d)&&gapfree(st-d,st)) ok=0;
  if(isp(st+6*d)&&gapfree(st+5*d,st+6*d)) ok=0;
  if(!ok){bad++; printf("BAD %llu %llu\n",st,d);} }
 printf("checked %ld bad %ld\n",n,bad); return 0; }
