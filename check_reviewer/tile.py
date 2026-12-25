import glob,re
ch=[]
for f in glob.glob('/tmp/rev141b/logs/*.txt'):
    t=open(f).read()
    m=re.search(r'lo (\d+) hi (\d+) cnt (\d+)',t)
    lo,hi,cnt=map(int,m.groups())
    d={}
    for k,w,b,fi in re.findall(r'k (\d+) win (\d+) blk (\d+) first (\d+)',t):
        d[int(k)]=(int(w),int(b),int(fi))
    name=f.split('/')[-1]
    if name.startswith('c_'): assert int(name[2:-4])==hi,(name,hi)
    ch.append((lo,hi,cnt,d,name))
ch.sort()
print(len(ch))
prev=0
for lo,hi,cnt,d,name in ch:
    if lo!=prev: print('GAP/OVERLAP',prev,lo,name)
    prev=hi
print('end',prev)
def tot(sel):
    W={k:sum(c[3][k][0] for c in sel) for k in range(3,12)}
    B={k:sum(c[3][k][1] for c in sel) for k in range(3,12)}
    P=sum(c[2] for c in sel)
    return W,B,P
for X in [10**13,10**14]:
    sel=[c for c in ch if c[1]<=X]
    W,B,P=tot(sel)
    print(X,'pi',P,'W',[W[k] for k in range(3,8)],'B',[B[k] for k in range(3,8)])
    print('  blocks from W:',[W[k]-2*W[k+1]+W[k+2] for k in range(3,8)])
sel=[c for c in ch if c[0]>=10**13]
W,B,P=tot(sel); print('new part',len(sel),'pi',P,[W[k] for k in range(3,8)],[B[k] for k in range(3,8)])
# per chunk
bad=0
for lo,hi,cnt,d,name in ch:
    W={k:d[k][0] for k in d}; B={k:d[k][1] for k in d}
    W[12]=W[13]=0
    for k in range(3,12):
        if W[k]-2*W[k+1]+W[k+2]!=B[k]: bad+=1; print('perchunk mismatch',name,k,W[k]-2*W[k+1]+W[k+2],B[k])
    # first sanity
    for k in range(3,12):
        f=d[k][2]
        if W[k]>0 and not (lo < f+0 and f<=hi): print('first out of range?',name,k,f)
        if W[k]==0 and f!=0: print('first nonzero with zero win',name,k)
print('perchunk mismatches',bad)
