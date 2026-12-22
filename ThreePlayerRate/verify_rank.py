"""Exact verification of the rank certificate. Only Python 3.9+ required."""
from fractions import Fraction as F
from itertools import combinations, product
from pathlib import Path
from lzma import open as open_xz
from math import lcm
from verify_adaptive import COEFF

N=448
R=F(39895620,10**8)
P_MIN=F(43189893,10**8)
SCALE=10**15
T=3-1/R
K=R/(1-R)
MU=F(723,500)
C=4*T/(4+T)
U=K*R
ARCS=[
 [12,12,23,23,24,34,45], [12,12,23,24,24,34,45],
 [12,12,23,24,25,34,45], [12,13,23,24,34,34,45],
 [12,13,23,24,34,35,45], [12,14,23,24,34,45,45],
 [12,23,23,24,34,34,45], [12,23,23,24,34,35,45],
 [12,23,24,24,34,45,45], [12,23,24,34,34,45,45]]
E4=((0,1),(0,2),(1,2),(2,3))
E5=((0,1),(0,2),(0,3),(1,2),(1,4),(2,3),(3,4))
BASE={0:0,1:0,2:50,3:70,5:30,6:45,7:60,8:65,9:75,10:80,11:85}
DIRECT=[0,20,30,40,45,50,60,70,80,90]
def check(test):
    if not test:
        raise ArithmeticError("verification failed")

def check_arcs():
    for arcs in ARCS:
        for a in product(range(3),repeat=5):
            score=sum((0,4,7)[max(2-a[z//10-1],a[z%10-1])] for z in arcs)
            check(score>=28)

def rows(code):
    j,q=divmod(code,2)
    if j in BASE or 23<=j<=32:
        direct=j>=23
        t=F(DIRECT[j-23] if direct else BASE[j],100)
        # Roles are numbered 0=B, 1=C, 2=A.
        if direct:
            a=b=U
        elif j==1:
            a,b=(U+F('.1359'))/2,(U+U*R/(1-2*R))/2
        elif j>=5:
            a,b=(U+F('.1607'))/2,U
        else:
            a=b=(U+R/2)/2
        if t==0:
            edges,roles,base=E4,(0,0,1,2),(a,b,R,R)
        else:
            edges,roles=E5,(0,0,0,2,2,1,2)
            base=(a*t,b,a*(1-t),R*t/(2-t),R*t*(1-t)/(1/R-1-t),R,R*(1-t))
        for (s,v),role,w in zip(edges,roles,base):
            if direct:
                rho=F(int(role==q+1))
            else:
                rho=F(1-q) if role==0 else F(q,2)
            yield s,v,3*rho*w,F(3,2)*(1-rho)*w
    elif 12<=j<=22 and q==0:
        if j==22:
            edges=((1,2),(2,3),(3,4),(1,3),(2,4))
            w=[R*d/(2+C/2) for d in (1,C,1,1-C/2,1-C/2)]
        else:
            edges=[divmod(e,10) for e in ARCS[j-12]]
            w=[R*(2-T/2)/7]*7
        for (s,v),d in zip(edges,w):
            yield s,v,d,d
            yield 0,s,d*MU*K,d*MU*K
    elif 33<=j<33+len(COEFF) and q==0:
        beta=COEFF[j-33][2]
        for (s,v),pair in zip(E5,beta):
            w=F(sum(pair),2*10**6)
            yield s,v,w,w
    else:
        raise ValueError(code)

def capacity(i,j):
    m = N-1 if i==0 else N-2
    b = j-1 if i==0 else j-2
    V = F(b,m)
    H = F(b*(b-1),m*(m-1))
    U0 = -V/2 if i==0 else F((i-1)*(b-1),m*(m-1))
    delta = min(7*V, U0-(3*H+2*V-1)/4)
    base = F(6,5*N*(1 if i==0 else N-1))
    return base*(V-F('.14')*delta),base*(V+F('.07')*delta)

def prepare():
    codes=([2*i+b for i in [*BASE,*range(23,33)] for b in (0,1)]
           +[2*i for i in [*range(12,23),*range(33,33+len(COEFF))]])
    tbl={k:list(rows(k)) for k in codes}
    den=lcm(*(f.denominator for row in tbl.values() for e in row for f in e[2:]))
    lookup={}
    for code,row in tbl.items():
        p={}
        for i,j,c,d in row:
            a,b=p.get((i,j),(0,0))
            p[i,j]=(a+int(c*den),b+int(d*den))
        lookup[code]=(max(j for i,j in p)+1,[(i,j,a,b) for (i,j),(a,b) in p.items()])
    return den,lookup

def verify():
    check_arcs()
    den,lookup=prepare()
    acc={(i,j):[0,0] for i,j in combinations(range(N+1),2)}
    total=count=0
    with open_xz(Path(__file__).with_name("rank_packing.txt.xz"),"rt") as f:
        for line in f:
            code,*indices,w=map(int,line.split())
            n,edges=lookup[code]
            if w<=0 or len(indices)!=n or not (0<=indices[0] and indices[-1]<=N and
                all(i<j for i,j in zip(indices,indices[1:]))):
                raise ValueError(line)
            total+=w
            count+=1
            for i,j,c,d in edges:
                a=acc[indices[i],indices[j]]
                a[0]+=c*w
                a[1]+=d*w
    for (i,j),pair in acc.items():
        for v,cap in zip(pair,capacity(i,j)):
            if F(v,den*SCALE)>cap:
                raise ArithmeticError((i,j,v,cap))
    print('Verified',count,'rows and',2*len(acc),'inequalities')
    print('P =',F(total,SCALE))
    check(F(total,SCALE)>=P_MIN)

if __name__=='__main__':
    verify()
