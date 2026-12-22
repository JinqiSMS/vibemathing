"""Exact certificate for continuous choices of theta. Python 3.9+."""
from functools import lru_cache
from itertools import combinations_with_replacement
from pathlib import Path
import json

LEVEL = 13
SCALE = 10**10 * 2**LEVEL
R = SCALE * 39895620 // 10**8
B = 3*R-SCALE
Z = 10**8
M = 10**6
ROLES = ((1,2),(1,2),(1,2),(0,2),(0,2),(0,1),(0,2))
COEFF = json.loads(Path(__file__).with_name("coeff.json").read_text())

# Coefficients of homogeneous polynomials in three barycentric coordinates.
# Keys (i,j) denote powers of the first two coordinates. The third power
# is determined by the total degree of the polynomial.
def times(p, linear):
    a,b,c = linear
    out = {}
    for (i,j),v in p.items():
        out[i+1,j] = out.get((i+1,j),0) + a*v
        out[i,j+1] = out.get((i,j+1),0) + b*v
        out[i,j]   = out.get((i,j),0) + c*v
    return out

def certify(item):
    h,g,beta = item
    if len(beta)!=7 or any(len(row)!=2 or min(row)<=0 for row in beta):
        raise ValueError("beta")
    @lru_cache(None)
    def vertex(q):
        b,x,y = [R-v for v in q]
        assert (x-y)%100==0
        t=(h*SCALE+g*(x-y))//100
        u=SCALE-t
        if min(t,u)<=0 or 100*t!=h*SCALE+g*(x-y):
            raise ValueError("theta")
        s=x+y
        v=y*SCALE+u*x
        # m_e = n/d at a vertex, using only integers
        arr=((t*b*x,s*SCALE**2),(b*y,s*SCALE),(u*b*x,s*SCALE**2),
             (t*x*y,v*SCALE),(t*u*x*x,v*SCALE**2),(y,SCALE),(u*x,SCALE**2))
        z=[10*Z]*3
        for row,roles,(n,d) in zip(beta,ROLES,arr):
            for i,c in zip(roles,row):
                z[i]=min(z[i],c*d*Z*9998//(10000*M*n))
        if sum(w*v for w,v in zip(z,q)) < B*Z:
            raise ArithmeticError(("vertex",h,g,q,z))
        return (b,x,y,t,u,s,*z)
    def check(V):
        b,x,y,t,u,s,*z=tuple(zip(*(vertex(q) for q in V)))
        for j,k in combinations_with_replacement(range(3),2):
            if sum(V[j][i]*z[i][k]+V[k][i]*z[i][j] for i in range(3)) < 2*B*Z:
                return False
        o=(SCALE,)*3
        c={(0,0):1}
        X,Y,S,U,O=[times(c,w) for w in (x,y,s,u,o)]
        T=times(Y,o)
        for key,w in times(X,u).items():
            T[key]+=w
        s2=times(S,o)
        s3=times(s2,o)
        v3=times(T,o)
        v4=times(v3,o)
        O2=times(O,o)
        bx=times(X,b)
        xt=times(X,t)
        # N_e,D_e of the same degree. The extra factor o accounts for
        # the linear function z_i multiplying the numerator.
        pairs=((times(bx,t),times(s3,o)),(times(Y,b),s3),
               (times(bx,u),times(s3,o)),(times(xt,y),v4),
               (times(times(xt,u),x),times(v4,o)),(Y,O2),(times(X,u),times(O2,o)))
        for row,roles,(num,den) in zip(beta,ROLES,pairs):
            for i,r in zip(roles,row):
                for key,w in times(num,z[i]).items():
                    if w*M*SCALE>den[key]*r*Z:
                        return False
        return True
    def visit(A,B0,C,depth):
        if check((A,B0,C)):
            return 1
        if depth>=LEVEL:
            raise ArithmeticError((h,g,A,B0,C))
        def mid(v,w):return tuple((x+y)//2 for x,y in zip(v,w))
        l,m,n=mid(A,B0),mid(B0,C),mid(C,A)
        return sum(visit(*tr,depth+1) for tr in ((A,l,n),(l,B0,m),(n,m,C),(l,m,n)))
    return visit((B,0,0),(0,B,0),(0,0,B),0)

def verify():
    for i,item in enumerate(COEFF):
        print('Case',i,'certified;',certify(item),'triangles',flush=True)

if __name__=='__main__':
    verify()
