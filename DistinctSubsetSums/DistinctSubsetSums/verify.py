#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""互异子集和上下界的有限复核，适用于 Python 3.10+，只用标准库。

    python3 verify.py                   # 与同目录 bounds.tex 对照并复算全部项目
    python3 verify.py --part lower      # 仅下界
    python3 verify.py --part upper      # 仅上界
    python3 verify.py --tex other.tex   # 改用另一份同格式稿件

所有断言使用精确整数、有理数或严格单侧界。float 仅用于打印。
H9a/H9b 的逐行比对仅验证指定表格，正文的其他公式须另行比对。
需要人工审阅的部分列在文稿 V3，包括 H2/H3c 的取极限，H6–H12 的换位与
截断，B4–C3 的误差求和以及 D2–D8 对任意图和所有大维数的推导。
"""
import argparse
from pathlib import Path
import re
from itertools import product

if not __debug__:
    raise SystemExit("本程序使用断言，请去掉 -O 或 -OO 并禁用 PYTHONOPTIMIZE。")

from fractions import Fraction as F
from math import comb, isqrt
# 10^7 times coefficients, in ascending order.
P7 = [-4930755, 91283596, -92670255, 67759743, -37442610, 13154080, -1098385]
Q7 = [-17849305, 90409693, -101100129, 66968091, -37720819, 11397374, -1088991]
B7 = {
    (1, 0) : [-38246970, 246300503, -600000000, 398957534, 330663684, -600000000, 301359880, -51887868] ,
    (2, 0) : [-91466604, 90629125, 6379095, -146727804, 199935121, -111807153, 22520425] ,
    (2, 1) : [-91466604, 170687678, 99125193, -579816081, 600000000, -246428842, 35240179] ,
    (3, 0) : [84361311, 31907107, -193649989, 243459840, -131819979, 26143264] ,
    (3, 1) : [79525378, 100792273, -475349098, 600000000, -321056979, 62677529] ,
    (3, 2) : [27941965, 309824528, -600000000, 75896051, 309429132, -122417783] ,
    (4, 0) : [-67294635, 37315343, -10918400, 722053, 60537] ,
    (4, 1) : [-73819388, 97048168, -125571904, 83853614, -19782236] ,
    (4, 2) : [-67439132, 75970463, -36157020, 5346541, 193155] ,
    (4, 3) : [-68188968, 156440775, -96174671, -2837873, 10748250] ,
    (5, 0) : [37554655, -11480249, 1079255, 3689] ,
    (5, 1) : [37706847, -13988273, 1599582, 18036] ,
    (5, 2) : [37706847, -16997424, 1584437, 391667] ,
    (5, 3) : [37706847, -19624428, -5801909, 4635071] ,
    (5, 4) : [33207108, -3087456, -51315125, 26048234] ,
    (6, 0) : [-11415853, 1071367, 0] ,
    (6, 1) : [-11091000, 1284608, 0] ,
    (6, 2) : [-10604402, 1603578, 3] ,
    (6, 3) : [-9795578, 2132879, -196] ,
    (6, 4) : [-8185278, 3171558, 18036] ,
    (6, 5) : [-3661201, 8294325, -3372099] ,
}
B7.update({(7,j):[1084294] for j in range(7)})
A7 = (0,1,1,85850,1,37710,1440,1090)  # 10^4 times upper bounds
def broad_transfer7(N=512):
    """Exact integer Bernstein checks. Returns a positive upper bound on
    the maximum negative coefficient at each k, in units of 10^-7."""
    R = 10**7
    # w = 37(i+t)/(20N), 0 <= t <= 1. All Bernstein degrees are 8.
    # Scale including input precision.
    G = 280*(20*N)**8
    assert all(280%comb(8,j)==0 for j in range(9))
    M = G*R
    def dot(m,b):
        return sum(x*y for x,y in zip(m,b))
    def deriv(b):
        # 1000 (w + .001) B'(w)
        return [1000*j*t+(j+1)*s for j,(t,s) in enumerate(zip(b,b[1:]+[0]))]
    H = {ij:deriv(b) for ij,b in B7.items()}
    E = [0]*8
    min_wB=0
    for i in range(N):
        V = [[37**s*(20*N)**(8-s)*comb(s,l)*i**(s-l)*(280//comb(8,l))
              for l in range(s+1)] for s in range(9)]
        for h in range(9):
            # m[s] = G times Bernstein coefficient h of w^s
            m = [sum(t*comb(h,l) for l,t in enumerate(row)) for row in V]
            assert m[0]==G
            b={ij:dot(m,a) for ij,a in B7.items()}
            wb={ij:dot(m[1:],a) for ij,a in B7.items()}
            min_wB=min(min_wB, wb[1,0])
            assert 10000*wb[1,0]>=-12911*M
            z={}
            for (k,j),t in b.items():
                assert -10*M<=t and 10000*t<=A7[k]*M
                # z is in units M * 10^6
                z[k,j]=1001*abs(dot(m,H[k,j]))+860000*(
                    j*abs(b.get((k,j-1),0)-t)+(k-1-j)*abs(b.get((k,j+1),0)-t))
            for k in range(1,8):
                for j in range(k+1):
                    # c is in units M * 4 * 10^12 * k
                    v=b.get((k,j),0)
                    c=4*10**12*(G*(j*P7[k-1]-k*Q7[k-1])-(k-j)*v+k*wb.get((k+1,j),0))
                    c-=4*1444*k*k*10**6*max(0,b.get((k+1,j),0))
                    c+=8664*(j*(4*10**6*b.get((k,j-1),0)-2*z.get((k,j-1),0))
                              -(k-j)*(2*10**6*max(v,0)+3*z.get((k,j),0)))
                    E[k]=max(E[k],-(c//(4*10**12*k*G)))
    print('upper bounds on coefficient deficits in 1e-7:',E[1:],
          'lower for w B10:',float(F(min_wB,M)))
    return E[1:]


def broad_comparison7():
    """Polynomial test on v in [.227,1], done entirely over the rationals."""
    def mul(a,b):
        c=[0]*(len(a)+len(b)-1)
        for i,x in enumerate(a):
            for j,y in enumerate(b):
                c[i+j]+=x*y
        return c
    def sub(a,b):
        c=a+[0]*max(0,len(b)-len(a))
        for i,t in enumerate(b):
            c[i]-=t
        return c
    def check(a,l,u,N=256):
        # Integer-rescaled Bernstein coefficients of the affine restriction.
        from math import lcm
        n=len(a)-1
        D=lcm(*(F(x).denominator for x in a))
        W=lcm(*(comb(n,i) for i in range(n+1)))
        den=1000*N
        a=[int(x*D)*den**(n-i) for i,x in enumerate(a)]
        for k in range(N):
            base=l*N+(u-l)*k
            tmp=[sum(a[i]*comb(i,j)*base**(i-j) for i in range(j,n+1))
                 *(u-l)**j*(W//comb(n,j)) for j in range(n+1)]
            for h in range(n+1):
                assert sum(comb(h,j)*tmp[j] for j in range(h+1))>=0
    p=[]
    for t in P7[::-1]:
        p=sub(mul(p,[-1,2]),[-F(t,10**7)])
    square=mul(p,p)
    h=sub([0,0,0]+square,mul([1,-4,4],[1,12]))
    bound=sub([F('2.41')**2,12*F('2.41')**2],[0]+square)
    check(h,227,500)
    check([-x for x in p],227,520)
    check([-x for x in h],520,1000)
    check(bound,227,1000)
    print('polynomial comparison passed')


# 先核验公共的 Bernstein 系数，再以两组参数分别检查常数。
DELTA = F(".0000252")
OLD_DELTA = F(".000025")


def broad_bound7(delta):
    def root_lower(x):
        return F(isqrt(x*10**32),10**16)
    m=1/root_lower(13)
    mu=root_lower(14)/(14*(1+delta))
    Q=F(sum(Q7),10**7)
    Ar=F(sum(A7),10000)
    D=F('.019')
    loss=D**2*(F(144,13)+24*(1-(1+delta)**-2))*Ar
    L=(Q-F('1.2911')-loss-7*F('.000020'))*m+F('1.2911')*mu-70*F('1e-12')
    assert Q-F('1.2911')-loss-7*F('.000020')<0
    print('certified wide-window lower:',float(L))
    assert L>(F('.27846725') if delta==DELTA else F('.27846733'))>F('.2784')
    return L

def sqrt_bounds(x):
    x=F(x)
    t=10**24
    m=isqrt(x.numerator*t*t//x.denominator)
    return F(m,t), F(m+1,t)

def exp_bounds(x):
    x=F(x)
    if x<0:
        lo,hi=exp_bounds(-x)
        return 1/hi,1/lo
    assert x<=30
    term=total=F(1)
    for i in range(1,101):
        term*=x/i
        total+=term
    return total,total+term*x/(101-x)

def log_bounds(x):
    x=F(x)
    if x<1:
        lo,hi=log_bounds(1/x)
        return -hi,-lo
    if x>2:
        n=0
        while x>2:
            x/=2
            n+=1
        l,u=log_bounds(2)
        a,b=log_bounds(x)
        return n*l+a,n*u+b
    v=(x-1)/(x+1)
    a=2*sum(v**(2*j+1)/(2*j+1) for j in range(32))
    return a,a+2*v**65/(65*(1-v*v))

def atan_bounds(v):
    v=F(v)
    assert 0<v<1
    l=sum((-1)**j*v**(2*j+1)/(2*j+1) for j in range(24))
    return l,l+v**49/49


def cert(delta, gain, wide):
    lo=lambda x: sqrt_bounds(x)[0]
    hi=lambda x: sqrt_bounds(x)[1]
    def ex(x):
        return exp_bounds(x/8)[1]**8
    a,b=atan_bounds(F(1,5))
    c,d=atan_bounds(F(1,239))
    pilo,pihi=16*a-4*d,16*b-4*c
    D=F('.019');E=F('.020')
    r=1/(1+delta)
    beta=F('.22705')
    h2=(-beta*log_bounds(beta)[0]-(1-beta)*log_bounds(1-beta)[0])/log_bounds(2)[0]
    assert h2+beta<F('.9999') and 1-(1-beta)*(1+delta)**2>F('.227')
    assert log_bounds(10)[0]>F(9,4) and ex(F(1))<3
    assert F(2)*ex(F(-1))<F('.86')**2
    c=hi(2*delta)/D
    central=c*ex(c*c/4)*(hi(pihi)/2-lo(2*delta)/(2*D)+c**3/24)

    top=(1+delta)**2*central+2*D**2
    print('H3 midpoint upper bound',float(top))
    cap = F(".27219") if delta==DELTA else F(".27132")
    gain_floor = F(".02020") if delta==DELTA else F(".01970")
    assert top < cap and gain > gain_floor
    assert top-gain < cap-gain_floor < F(".252")
    print("H3d: midpoint upper after both gains", float(top-gain))
    assert pihi < F(22,7)
    left = F(".797904667493797") if delta==DELTA else F(".797904507916885")
    assert left < (1+delta)*lo(2/pihi)
    assert (1+delta)*hi(2/pilo) < left+F(1,10**15)
    print("H1: 10^15 times the lower coefficient lies strictly between",
          int(left*10**15), "and", int(left*10**15)+1)
    h=F('1.85'); q=106; u=12; j=6
    b=4*h/q*(F('1.001')/h)**q*ex(D**2*(2*q*(q-1+2*j)+F('1.001')**2*q*q*u/2))
    print('H6 transfer tail',float(b))
    assert b<F('1e-12')
    U=144
    assert D**-2-E**-2>=2*(U-u)
    def up(t): # upward rounding with 15 correct decimal places
        n=10**15
        return F(-((-t*n)//1),n)
    X=up(F('1.001')*ex(54*E**2))
    for s,t,k,l,M,Y in [(0,16,28,13,'.0068395','.9122'),(16,64,13,8,'.0009464','.7407'),(64,144,8,1,'.0002870','.000670')]:
        assert 1/lo(1+t)-r/hi(t+2)<F(M)
        M,Y=F(M),F(Y)
        X=up(X*ex((E*F('1.001'))**2*k*(t-s)/2))
        # Compare X*M^(1/l-1/k) with the printed rational cap.
        assert X**(k*l)*M**(k-l)<(Y-(F('.001') if l>1 else 0))**(k*l)
        X=Y
    print('H11a heat bounds verified')
    q=E**2*U
    m0,m1=sqrt_bounds(F(1,U+1))
    a=U/(U+1/F('.227'))
    c0=(a+F(U,U+1))/2
    C=X+q*(2-a)*m1+q*q/lo(U)
    I1=(C+q*(2-c0)*m1*(1-r*r))/(1+q*(2-c0))
    assert I1<F('.005547')
    assert r*r*m0>3*F('.005547')
    R=E**2*(U+1)/m1*(r*r*m0-3*F('.005547'))**2
    assert R>F('.003079')
    I=(C+q*(3-c0/2)*m1*(1-r*r)-q*(1+c0/2)*F('.003079'))/(1+q*(2-c0))
    assert I<F('.005298')
    L=r**3*(1-1/lo(1+2*E**2*(U+2)))/hi(U+2)
    assert L>F('.004446') and I-L<F('.000852')
    print('initial I upper, R lower, final I upper, central lower',*(float(x) for x in (I1,R,I,L)))
    B=F('.2784')-F('2.41')*hi(U+1/F('.227'))*(E/D)*F('.000852')
    assert wide>F('.2784') and B>F('.252')>top-gain
    print('H12 midpoint lower bound',float(B))
    print('rational certificates passed')


def lag_bounds(delta):
    # Check: for every [l,r], lower estimates for the integrands.
    # Taylor's lower bound exp(-x)>=sum through odd order 17 at x/32.
    # Take 32nd power, rounding down onto the fixed-point grid.
    def down(x):
        return F(x*10**16//1,10**16)
    sigma=F(19,1000)
    lam=delta*(1/(4*sigma**2*F('.99')**2)+6)
    p = F('.149') if delta==DELTA else F('.1484')
    ratio = F('.0502') if delta==DELTA else F('.05')
    assert ratio**2>=100*delta   # t=1/10, 上估 (C2) 的四次扣除项
    assert delta*16**2 <= F('.0064512')
    assert p*p*(sigma**2)*F(22,7)<delta
    def f(r):
        x=lam*r*r/32
        assert x<1
        y=F(1)
        for i in range(17,0,-1):
            y=1-x*y/i
        assert y>0
        y=down(y)
        for i in range(5):
            y=down(y*y)
        return down(p*y)
    def a(l,r):
        return 2*(l*l/(l*l+2))**2*(1-delta*(1+r*r))**3
    def G(z):
        return 2/(2+z*z)+delta*z*z
    assert delta < F(2, (2+8**2)**2)   # G 在 [0,8] 递减
    assert delta*(1+16**2)<1 and F('1.42')**2>2
    N=500
    low=mid=F(0)
    for j in range(N):
        l,r=F(j,N),F(j+1,N)
        gain=F(0)
        for k in range(2,9):
            quad=F(2*k,1)+(k*(k*k-1)*r*r*delta)*F(200,3)
            cost=delta*((k+1)*r*r+2)*100
            cost+=F(k-1,400*k)*(1+(k-2)*r*ratio)**4
            cost+=(2-G(k*r))/(400*k*F('.227'))
            gain=max(gain, G(r)-1+2*(1-G(k*l))/quad-cost)
        low+=down(gain*f(r))/N
    for j in range(71*N//50,8*N):
        l,r=F(j,N),F(j+1,N)
        b=2*(1-delta*(2*r)**2)-a(2*r,2*l)
        extra=F(0)
        if 2*r<=8 and b>0:
            extra=b*a(4*l,4*r)*f(4*r)/4
        w=a(2*l,2*r)*f(2*r)/2+extra
        gap=2/(2+r*r)-1/(l*l)+delta*(3*l*l+2)
        mid+=down(max(0,gap)*w)/N
    print('short, medium lag certified gains',float(low),float(mid))
    print('combined gain',float((low+mid)*F('.997')))
    assert (1+delta)**2-1 < F('.003')*(F('.99')**-2-1)
    if delta==DELTA:
        assert low>F('.00435') and mid>F('.01592')
        assert F('.997')*(F('.00435')+F('.01592'))>F('.02020')
    else:
        assert delta==OLD_DELTA
        assert low>F('.00434') and mid>F('.01595')
    return (low+mid)*F('.997')


def check_table(filename):
    """检查稿件 H9a/H9b 的精确数据。凡表格丢失或格式异常均停止。"""
    src = Path(filename).read_text(encoding="utf-8")
    assert r"记 $\delta=2.52\cdot10^{-5}$" in src and DELTA==F("2.52e-5")
    assert r"f(z)=.149\exp" in src and r"<.27219-.02020<.252" in src
    assert src.count(r"\titleline{H9b}")==1, "无法唯一定位 H9b"
    before, after = src.split(r"\titleline{H9b}",1)
    section = before.split(r"\titleline{H9a}",1)[1]
    A = re.search(r'10\^\{-4\}\(([0-9, ]+)\)', section)
    assert A and tuple(map(int, A[1].split(',')))==A7[1:], "H9a 的 A 系数有差异"
    rows = after.split(r"\begin{array}{r|l}",1)[1].split(r"\end{array}",1)[0]
    parsed = {}
    for row in rows.splitlines():
        if not row.strip() or row.strip()==r'\midrule':
            continue
        key, rest = row.strip().split('&')
        assert rest.endswith('\\\\'), row
        values = list(map(int, rest[:-2].split(',')))
        if key==r"7,\,0\ldots6":
            keys = [(7,j) for j in range(7)]
        else:
            keys = [key if key in ('P','Q') else tuple(map(int, key.split(',')))]
        for k in keys:
            assert k not in parsed, ("重复行", k)
            parsed[k] = values
    expected = {'P':P7, 'Q':Q7, **B7}
    assert set(expected)==set(parsed), "H9b 的表格行不一致"
    for key in expected:
        assert expected[key]==parsed[key], ("H9b 系数不一致", key)
    print("H9a/H9b: A, P, Q and all 28 B polynomials match the LaTeX source.")


def lower_extras():
    """C1 逐位不等式与 H8a 的导数符号。"""
    for k in range(2,9):
        for seq in product((0,1), repeat=k+1):
            assert sum(x*y for x,y in zip(seq,seq[1:])) <= seq[0]*seq[-1]+sum(seq[1:-1])
    def deriv(b):
        return 4-16*b+16*b*b-3*b**3
    signs = [deriv(F(t)) for t in ('.39','.40','.82','.83','4','5')]
    assert all(x*y>0 for x,y in zip(signs, [1,-1,-1,1,1,-1]))
    assert (4-F('.82'))/(4-3*F('.82'))>2
    assert F('.83')**2 < 2*(F(1,3)+F(1,81))
    print("C1 and H8a: all binary strings for 2 <= k <= 8 and root brackets passed.")

# ===== 上界的精确有限核验（全部运算均使用整数或有理数） =====
# 数值核对不能代替 B2–B7 中的一致渐近估计或其余解析论证。
from fractions import Fraction as up_Q
from itertools import product as up_product
from math import gcd as up_gcd


def up_wave(z, J):
    """A2–A3. 以指定的有理端点 z 计算增量，检查有限能量恒等式。"""
    B = {i: up_Q(0) for i in range(-4, 0)}
    B[0] = z/(1-z)
    for i in range(J+1):
        B[i+1] = (5*B[i]-2-2*B[i-1]-B[i-3])/2
    A = [B[i]-(B[i-1]-B[i-4])/2 for i in range(J+2)]
    for i in range(J+1):
        assert 2*A[i] == 1+A[i+1]+B[i-4]
        assert 2*B[i] == 1+A[i+1]+B[i-1]
    deviations = [1-(A[i]-B[i-3]) for i in range(J+1)]
    deviations += [1-(B[i]-A[i]) for i in range(1, J+1)]
    energies = []
    for shift in (-3, 0):
        d = [up_Q(0)] + [B[i+shift] for i in range(J+1)] + [A[J+1]]
        energies.append(sum((u-v)**2 for u, v in zip(d, d[1:])))
    loss = 2*J+1-sum(B[i] for i in range(J-2, J+1))-(energies[1]-energies[0])/2
    assert loss == sum(r*r for r in deviations)
    return 2*B[0]-up_Q(5, 3), deviations


def up_constants():
    """单调三次多项式二分。换向递推的每个有限增量关于 B[0] 为仿射函数。"""
    lo, hi = up_Q(1, 2), up_Q(1)
    for _ in range(540):
        z = (lo+hi)/2
        if z**3+z**2+3*z-2 < 0:
            lo = z
        else:
            hi = z
    assert lo**3+lo**2+3*lo-2 < 0 < hi**3+hi**2+3*hi-2
    J = 120
    cl, dl = up_wave(lo, J)
    ch, dh = up_wave(hi, J)
    # 二阶系数的立方等于 C^3/81。此区间不依赖下面的截断核对。
    assert up_Q("0.525957480649296") < lo < hi < up_Q("0.525957480649297")
    assert up_Q("0.5523641551") < cl < ch < up_Q("0.5523641552")
    assert 81*up_Q("0.127662638177254")**3 < cl**3 < ch**3
    assert ch**3 < 81*up_Q("0.127662638177255")**3 < 81*up_Q("0.127663")**3
    assert up_Q("0.640999809025514")**3 < up_Q(64, 243) < up_Q("0.640999809025515")**3
    # 逐个仿射项求平方的上下界。这里只比较截断和与已推导的闭式。
    low = sum(min(x*x, y*y) for x, y in zip(dl, dh) if x*y > 0)
    high = sum(max(x*x, y*y) for x, y in zip(dl, dh))
    assert max(abs(high-cl), abs(low-ch)) < up_Q(1, 10**60)
    print("A2–A3: 0.127662638177254 < C/9^(2/3) < 0.127662638177255")
    print("A3: J = 120, |truncated loss - C| < 10^(-60)")


def up_heat(K):
    """D5–D7. 每批结束后，逐坐标检验前缀和及平方和。"""
    h = [up_Q(0)]*(K+1)
    h[1] = up_Q(1)
    last = 0
    for L in range(1, K):
        H = L+1
        num = [2*H*L*x - (2*L+1)*x*x for x in range(1, H)]
        demand = [(v+2*L*L-1)//(2*L*L) for v in num]
        assert up_Q(sum(num), 2*L*L) == up_Q(L*L, 6)+up_Q(L, 3)+up_Q(1, 12)-up_Q(1, 12*L)
        for step, level in enumerate(range(max(demand), 0, -1)):
            sites = [j for j, v in enumerate(demand, 1) if v >= level]
            assert sites == list(range(sites[0], sites[-1]+1))
            if step % 2:
                sites.reverse()
            for end in (sites[0], sites[-1]):
                while last != end:
                    last += 1 if last < end else -1
                    h[last] = h[last+1] = (h[last]+h[last+1])/2
        q = up_Q(0)
        for j in range(1, H+1):
            q += h[j]
            assert q <= up_Q(H*H-(H-j)**2, H*H)
        assert q == 1
        assert sum(x*x for x in h) <= up_Q(4*H*H-1, 3*H**3)
    print("D5–D7: exact prefix and energy checks through width", K)


def up_batch(L, i):
    """B1. 保留重复端点，调用方另行检查去重。"""
    y, unit = up_Q(0), up_Q(1, 4)
    while i:
        y += (i & 1)*unit
        unit /= 2
        i //= 2
    R = int(L)+1
    p = min(int(L*y/3)+1, R//6-1)
    assert p >= 1
    left = 1
    for k in range(1, p+1):
        right = R-3*(p-k)
        assert right > left
        yield from range(left, right+1)
        left = 1+3*(p-k)
        yield from range(right, left-1, -1)


def up_energy():
    """A1、B1. 在真实有限扫描和一条刻意加残差的比较轨道上核验恒等式。"""
    L0, batches = 18, 16
    h = [up_Q(0)]*40
    for j in range(1, L0+1):
        h[j] = up_Q(2*L0-2*j+1, L0*L0)
    trial = h.copy()
    last, count, repeats = 0, 0, 0
    err, projection, residual = up_Q(0), up_Q(0), up_Q(0)
    for i in range(batches):
        L = L0+up_Q(2*i, 3)
        a = 2/L**2
        E = sum(x*x for x in h)
        M = sum((2*j-1)*x/2 for j, x in enumerate(h))
        loss, size = up_Q(0), 0
        from collections import Counter
        seq = list(up_batch(L, i))
        visits = Counter(seq)
        R = int(L)+1
        p = max(visits.values())//2
        assert min(seq)==1 and max(seq)==R and len(seq)%2==0
        for j in range(1, R+1):
            distance = min(j, R+1-j)
            assert visits[j] == 2*min(p, (distance+2)//3), (i, j)
        for j in seq:
            assert abs(j-last) <= 1
            delta = (h[j]-h[j+1])/2
            if last == j:
                assert delta == 0
                repeats += 1
            else:
                loss += (1-delta/a)**2
                size += 1
            last = j
            # 合成有理残差只用来检验投影恒等式，不用于模拟 B2 的卷积。
            e = up_Q((3*j+count) % 7 - 3, 2**12)
            u, v = h[j]-trial[j], h[j+1]-trial[j+1]
            adj = (trial[j]-trial[j+1])/2 - e
            assert delta-adj == (u-v)/2+e
            h[j] -= delta
            h[j+1] += delta
            trial[j] -= adj
            trial[j+1] += adj
            after = (h[j]-trial[j])**2+(h[j+1]-trial[j+1])**2
            assert after + (u-v)**2/2 == u*u+v*v+2*e*e
            err += after - u*u-v*v
            projection += (u-v)**2/2
            residual += 2*e*e
            count += 1
        assert last == 1
        dE = sum(x*x for x in h)-E
        dM = sum((2*j-1)*x/2 for j, x in enumerate(h))-M
        assert size == 2*dM/a + dE/(2*a*a) + loss
        assert err == sum((x-y)**2 for x, y in zip(h, trial))
        assert err+projection == residual
    print("A1/B1: exact identities for", batches, "batches,", count-repeats, "steps after merging")


def up_det(rows):
    """Bareiss 无分数消元，按行主元换位。"""
    a = [list(row) for row in rows]
    n = len(a)
    sign, prev = 1, 1
    for k in range(n-1):
        p = next((i for i in range(k, n) if a[i][k]), None)
        if p is None:
            return 0
        if p != k:
            a[p], a[k] = a[k], a[p]
            sign = -sign
        pivot = a[k][k]
        for i in range(k+1, n):
            for j in range(k+1, n):
                t = pivot*a[i][j]-a[i][k]*a[k][j]
                a[i][j], rem = divmod(t, prev)
                assert rem == 0
        prev = pivot
    return sign*a[-1][-1]


def up_graph(word, L, exhaustive):
    """D1–D4. 由相邻路径构造列矩阵，独立计算全部最大阶余子式。"""
    m, M = len(word), len(word)+L
    killed, kept, star, prefix = -1, -2, -3, -4
    edges = [(i+1 if i+1 < L else prefix, L) for i in range(L)] + [None]*m
    seen = {0: killed}
    for j, x in enumerate(word):
        i = M-1-j
        edges[i] = seen.get(x-1, kept), seen.get(x+1, kept if j else star)
        seen[x] = i
    assert edges[-1] == (killed, star)
    assert all(pair.count(i+1) == 1 for i, pair in enumerate(edges[:-1]))
    # 零误差均分流，以 2^M 为输入，算出 R 与 2^M H。
    stock = [1 << M]+[0]*(M-1)+[0]*4
    for i, (l, r) in enumerate(edges):
        assert stock[i] % 2 == 0
        stock[l] += stock[i]//2
        stock[r] += stock[i]//2
    R, Hnum = (1 << M)-stock[killed], stock[star]
    odd = R//(R & -R)
    b = 0
    while up_gcd(odd, Hnum+(b << m)) != 1:
        b += 2
    T = max(L, b.bit_length())
    n = M+T+2
    cols = []
    for col in range(n-1):
        k, *rest = [int(i == col) for i in range(n-1)]
        z, s = rest[:M], rest[M:]
        stock = [k]+[0]*(M-1)+[0]*4
        e = []
        for i, (l, r) in enumerate(edges):
            e.append(2*z[i]-stock[i])
            stock[l] += z[i]
            stock[r] += stock[i]-z[i]
        g = [2*s[0]-stock[star]]
        g.extend(2*s[j]-s[j-1]-((b >> j) & 1)*stock[prefix] for j in range(1, T))
        cols.append(e+g+[2*(k-stock[killed]), s[-1]-sum(e[L:])])
    mat = list(zip(*cols))
    a = [(-1)**i*up_det(mat[:i]+mat[i+1:]) for i in range(n)]
    assert abs(a[-1]) == R << (T+1)
    assert all(sum(x*y for x, y in zip(col, a)) == 0 for col in cols)
    assert up_gcd(*a) == 1 and 0 not in a and len(set(map(abs, a))) == n
    # 直接对前缀和做平均，检验 W' 和 W 的关系。
    q = [up_Q(0)]+[up_Q(1)]*(max(word)+1)
    for x in word:
        q[x] = (q[x-1]+q[x+1])/2
    assert R == ((1 << M)-(1 << m))*q[2]+(1 << m)
    if exhaustive:
        assert n <= 21
        sums = {0}
        for weight in map(abs, a):
            new = {x+weight for x in sums}
            assert sums.isdisjoint(new)
            sums.update(new)
        assert len(sums) == 1 << n
    return q[2]


def up_verify():
    """上界有限核验入口，所有断言以启用 Python assert 为前提。"""
    if not __debug__:
        raise RuntimeError("Run without -O or -OO.")
    up_constants()
    up_heat(24)
    up_energy()
    total = 0
    # 穷举小图时取短附加链 L=2，只查整数性与互异性，不用渐近常数。
    for m in (2, 4, 6, 8, 10):
        for ds in up_product((-1, 1), repeat=m-1):
            word = [1]
            for step in ds:
                word.append(word[-1]+step)
            if min(word) >= 1 and word[-1] == 2:
                up_graph(word, 2, exhaustive=True)
                total += 1
    assert total == 64
    # 另取 D1 指定的链长，并独立检验镜像关系 W=2||h||²。
    for half in ([1, 2], [1, 2, 1], [1, 2, 3, 2]):
        full = list(half) + list(half[-2:0:-1])
        W = up_graph(full, (len(full)**6-1).bit_length(), exhaustive=False)
        h = [up_Q(0), up_Q(1)]+[up_Q(0)]*max(half)
        for x in half:
            h[x] = h[x+1] = (h[x]+h[x+1])/2
        assert W == 2*sum(x*x for x in h)
    print("D1–D4: all cofactors and subset sums for 64 small graphs, 3 full-prefix mirror checks")


def main():
    parser = argparse.ArgumentParser(description="复算 bounds.tex 的有限证书和构造算例")
    parser.add_argument("--part", choices=["all", "lower", "upper"], default="all",
                        help="选择全部、下界或上界，默认全部")
    parser.add_argument("--tex", type=Path, default=Path(__file__).resolve().with_name("bounds.tex"),
                        help="同格式的 LaTeX 稿件，下界对照需要 H9a 和 H9b 两节")
    args = parser.parse_args()
    if args.part in ("lower", "all"):
        print("[下界] 系数表、区间运算和有理证书")
        check_table(args.tex)
        lower_extras()
        # 两行共用同一组 Bernstein 证书，各自重新包围解析常数。
        assert broad_transfer7()==[55,103,89,8,4,1,1]
        broad_comparison7()
        for delta in (DELTA, OLD_DELTA):
            print("本稿" if delta==DELTA else "前稿对照", "delta =", delta)
            gain = lag_bounds(delta)
            wide = broad_bound7(delta)
            cert(delta, gain, wide)
    if args.part in ("upper", "all"):
        print("[上界] 代数常数、局部递推、有限扫描与小型整数矩阵")
        up_verify()
    print("PASS: 所选有限核验已通过。解析证明与一致渐近估计仍需独立审阅，见文稿 V3。")


if __name__ == "__main__":
    main()
