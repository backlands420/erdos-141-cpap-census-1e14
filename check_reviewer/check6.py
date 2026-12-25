import random,sys
def isp(n):
    if n<2: return False
    for p in (2,3,5,7,11,13,17,19,23,29,31,37):
        if n%p==0: return n==p
    d=n-1;s=0
    while d%2==0: d//=2;s+=1
    for a in (2,3,5,7,11,13,17,19,23,29,31,37):  # deterministic for n < 3.3e24
        x=pow(a,d,n)
        if x==1 or x==n-1: continue
        for _ in range(s-1):
            x=x*x%n
            if x==n-1: break
        else: return False
    return True
L=[tuple(map(int,l.split())) for l in open('/tmp/rev141b/cpap6_1e13_1e14.txt')]
print('lines',len(L))
# global structure checks
bad=0
for i,(s,d) in enumerate(L):
    last=s+5*d
    if not (10**13<last<=10**14): bad+=1;print('range',s,d)
    if d%30: bad+=1;print('d not mult 30',s,d)
print('sorted',all(L[i][0]<L[i+1][0] for i in range(len(L)-1)),'unique',len(set(L))==len(L),'badstruct',bad)
from collections import Counter
print('d distribution',sorted(Counter(d for s,d in L).items()))
random.seed(141)
idx=set(range(50))|set(range(len(L)-50,len(L)))|set(random.sample(range(len(L)),2500))
fail=0
def prevp(n):
    n-=1
    while not isp(n): n-=1
    return n
def nextp(n):
    n+=1
    while not isp(n): n+=1
    return n
for i in sorted(idx):
    s,d=L[i]
    ok=all(isp(s+j*d) for j in range(6))
    ok=ok and all(not isp(x) for j in range(5) for x in range(s+j*d+1,s+(j+1)*d))
    pp=prevp(s); np_=nextp(s+5*d)
    if pp==s-d or np_==s+6*d: ok=False; print('extendable',s,d)
    if not ok: fail+=1; print('FAIL',s,d)
print('checked',len(idx),'fail',fail)
