from fractions import Fraction as F

def check(condition):
    if not condition:
        raise ArithmeticError("verification failed")

def tighten():
    d0=F(5,12)-F('.3989')+F('1e-8')
    K=F(7,960)+F('.015')
    check(-(F(17,64)-d0-F(1,60)+K)/F('1.07')
          +(K+F('.07')/144)*(3+6*F('.07')**2/F('.93')) <= -F('.1678'))
    # 用六点闭式求积精确核验五次及以下的多项式积分。
    def quad(fun,l,r):
        return (r-l)*sum(w*fun(l+(r-l)*i/5)
                    for i,w in enumerate((19,75,50,50,75,19)))/288
    for j in range(6):
        check(quad(lambda t:t**j,F(0),F(1))==F(1,j+1))
    def term(t):
        v=2*t-1
        h=t*(3*t-2)
        H=v**2/4 if v<=F(1,2) else F(1,8)-(1-v)**2/4
        J=t/3-F(1,12)+v**2/4-H/2
        return abs(h)*J+max(-h,0)*(t+F(1,2)-v**2/2)
    breaks=[F(1,2),F(2,3),F(3,4),F(1)]
    B=sum(quad(term,l,r) for l,r in zip(breaks,breaks[1:]))
    C=quad(lambda t:-2*(t**2-t)*(2*t-1)*(t-F('.15')*(t**2-t))/3,F(1,2),F(1))
    check(B==F(185723,2488320) and C==F(19,1152))
    check((B+C)/F('.93')<F('.098'))
    check(F('.1678')-F('.098')==F('.0698'))

if __name__=="__main__":
    tighten()
    print("Section 4 and 5 checks passed")
