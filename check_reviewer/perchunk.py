import glob,re
from collections import Counter
C=Counter()
for l in open('/tmp/rev141b/cpap6_1e13_1e14.txt'):
    s,d=map(int,l.split()); last=s+5*d
    C[(last-1)//(5*10**11)]+=1
mm=0;n=0
for f in glob.glob('/tmp/rev141b/logs/c_*.txt'):
    t=open(f).read(); lo,hi=map(int,re.search(r'lo (\d+) hi (\d+)',t).groups())
    if lo<10**13: continue
    w6=int(re.search(r'k 6 win (\d+)',t).group(1)); n+=1
    f6=re.search(r'k 6 win \d+ blk \d+ first (\d+)',t).group(1)
    key=lo//(5*10**11)
    if C[key]!=w6: mm+=1; print('mismatch',hi,C[key],w6)
print('chunks',n,'mismatches',mm,'keys',len(C))
# first-start check
first={}
for l in open('/tmp/rev141b/cpap6_1e13_1e14.txt'):
    s,d=map(int,l.split()); k=(s+5*d-1)//(5*10**11); first.setdefault(k,s)
bad=0
for f in glob.glob('/tmp/rev141b/logs/c_*.txt'):
    t=open(f).read(); lo=int(re.search(r'lo (\d+)',t).group(1))
    if lo<10**13: continue
    f6=int(re.search(r'k 6 win \d+ blk \d+ first (\d+)',t).group(1))
    if first.get(lo//(5*10**11),0)!=f6: bad+=1; print('first mismatch',lo,f6,first.get(lo//(5*10**11)))
print('first mismatches',bad)
