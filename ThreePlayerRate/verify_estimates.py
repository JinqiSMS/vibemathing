"""ThreePlayerRate.pdf 的辅助常数核验。所有运算使用整数和有理数。"""
from fractions import Fraction as F
from math import comb
from verify_rank import N, capacity, R, P_MIN, MU, T
from verify_sharp import verify as sharp
from tight import tighten

def check(test):
    if not test:
        raise ArithmeticError("verification failed")

def integral(poly, x, y):
    """poly 按升幂存储。"""
    return sum(F(c, k + 1) * (y**(k+1)-x**(k+1)) for k,c in enumerate(poly))

def mul(p, q):
    poly = [F(0)] * (len(p) + len(q) - 1)
    for i,a in enumerate(p):
        for j,b in enumerate(q):
            poly[i+j] += a*b
    return poly

def verify():
    half = F(1,2)
    t0 = F(2,3)
    h = [0,-2,3]
    v = [-1,2]
    g = [0,-1,1]
    # 验证第 4 节的积分恒等式。置 c=-a-b，等式两边关于 a,b 的单次次数至多 3。
    for a in range(4):
        for b in range(4):
            c = -a-b
            L = [0,1-c,c]
            val = (1-a)*integral(mul(L,v),half,1)-c*integral(mul(L,h),half,1)
            val += 2*a*b*integral(mul(mul(L,g),v),half,1)
            check(val == F(5,24)-F(5*a,24)-F(29*c,192)-F(23*a*b,480)
                  + F(a*c,32)+F(7*c*c,960)+F(a*b*c,96))
    check(F('.93')-F('.28')-F('.0196') > F('.63'))
    check(F('.57')/(64*F('.63')) < F('.015'))
    a, b = F('.07'), F('.14')
    check(F('.4')+F(1,60)-17*a/64+a*a/60+(F(7,960)+F('.015'))*(b*b+a*a)
          +b*a*a/48 < F('.3988'))
    tighten()
    sharp(R,MU)
    # Auxiliary constants for group II and group III.
    floor = F('.3989')
    check(floor<=R<=F('.4'))
    check(4*F('.1359')>(1+F('.1359')-floor)**2)
    check((1-F('.203')/2)**2<4*F('.203'))
    check(F('.797')-F('.594')*F('.4')/F('.6')**2 > 0)
    check(F('.797')-F('.594')*((1-floor)**-2-1)<0)
    check(F('.797')*floor-F('.594')*floor**2/(1-floor)<F('.1607'))
    # 第 6 节。逐项检查截断界和证书右端的公式。
    clipped = F(0)
    for r in range(1,N+1):
        for l in range(r):
            m = N-1 if l==0 else N-2
            n = r-1 if l==0 else r-2
            w = F(1,4*N) if l==0 else F(1,4*N*(N-1))
            V, W = F(n,m), F(n*(n-1),m*(m-1))
            U = -V/2 if l==0 else F((l-1)*(n-1),m*(m-1))
            delta = U-(3*W+2*V-1)/4
            cut = min(delta,7*V)
            check(-2*V <= cut <= 7*V)
            check(delta-cut <= max(F(0),F(1,4)-F(13,2)*V))
            clipped += w*(delta-cut)
            check(capacity(l,r)==tuple(F('4.8')*w*(V+t*cut) for t in (-b,a)))
    check(clipped < F('.001057'))
    error = F(1,10**10)
    check(2*F(1,10**11)+3*F('1.14')/10**14 < error)
    rhs = 3*(F(5,12)-R+error)+F('.001057')**2*F(2,3)/F('.0698')
    collision = F(2*comb(N,2),10**14)
    check(collision < F(1,10**8))
    need=F('1.6')*rhs/(1-F('1e-8'))/(3*R-1)
    print('Required weight less than',F((need*10**10).__floor__()+1,10**10))
    check(need<P_MIN)
    check(R+2*F(1,10**11)+F(5,10**10)<R+F(1,10**9))
    # Scope of the lower obstruction for the restricted analysis.
    r=F('.39547')
    d=(3*r-1)/(1+r)
    l=F('.5313')
    check(F(1,3)+l*l-4*l**3/3-d*(1-l)**2*(1+2*l)/3>r)
    check(r-(3*r-1)/2>d and 1-r>d)
    print("All auxiliary rational checks passed.")

if __name__ == "__main__":
    verify()
