"""Exact monomial checks for the four polynomial inequalities of Appendix D."""
from fractions import Fraction as F

class Poly:
    """Sparse polynomials in two variables over Q."""
    def __init__(self, a):
        self.c = a if isinstance(a, dict) else {(0,0):F(a)}

    def __add__(self, other):
        if not isinstance(other, Poly):
            other = Poly(other)
        c = self.c.copy()
        for k,v in other.c.items():
            c[k] = c.get(k,0)+v
        return Poly(c)

    __radd__ = __add__

    def __neg__(self):
        return Poly({k:-v for k,v in self.c.items()})

    def __sub__(self, other):
        return self+(-other)

    def __rsub__(self, other):
        return other+(-self)

    def __mul__(self, other):
        if not isinstance(other, Poly):
            other = Poly(other)
        c = {}
        for (i,j),u in self.c.items():
            for (h,l),v in other.c.items():
                k = i+h,j+l
                c[k] = c.get(k,0)+u*v
        return Poly(c)

    __rmul__ = __mul__

    def __pow__(self,m):
        if m != 2:
            raise ValueError(m)
        return self*self

def verify(R=F(39895620,10**8), mu=F(723,500)):
    tau = 3 - 1/R
    a = 1 - tau/2
    gamma = 1 - tau/4
    k = 1/a
    B = mu - 1/(2-tau)
    if not (F(49,100)<=tau<=F(1,2) and F(3,4)<=B<=F(4,5)):
        raise ArithmeticError("Outside the range of the proof")
    x = Poly({(1,0):F(1)})
    y = Poly({(0,1):F(1)})
    d, r, l = 1+x+y, 1+k*x+y, 1+k*x+k*y
    sn,sd = 2*a*(r**2-d**2),d**2+a*r**2
    tn,td = 2*a*(l**2-d**2),d**2+a*l**2
    Ps = [
        ((2-tau)*sn*tn,sn*td+tn*sd-sn*tn),
        ((1-B)*tn*(sd-sn)+B*(1-tau)*sn*td,td*(sd-sn))
    ]
    Fs = [
        ((r*l+k**2*d**2)**2,(r*l)**2+2*k*d*(l-r)*r*l-2*k**2*d**2*(l-r)**2),
        ((r*l+k*d**2)**2,(r*l)**2)
    ]
    for i,(L,G) in enumerate(Fs,1):
        H = (r**2+l**2-2*d**2)*G-(l-r)**2*L
        for j,(N,D) in enumerate(Ps):
            poly = a**2*H*D-2*gamma*d**2*G*N
            if any(v<0 for v in poly.c.values()):
                raise ArithmeticError((i,j,min(poly.c.values())))
            print("F%d P%d:"%(i,j),sum(v>0 for v in poly.c.values()),"positive coefficients, no negative coefficient.")

if __name__ == '__main__':
    verify()
