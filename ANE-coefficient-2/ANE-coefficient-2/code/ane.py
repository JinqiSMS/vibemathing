"""Exact reference for Algorithm A in Guide.zh.pdf, §§01.1–01.5.
Python 3.10+. Input is an explicit table, never a payoff oracle.
"""
from fractions import Fraction as Q
from itertools import product
from math import prod
import argparse
import json
import sys

ZERO = Q(0)
ONE = Q(1)


def dot(x, y):
    return sum((a*b for a,b in zip(x, y)), ZERO)


def project(y):
    """Exact Euclidean simplex projection, with a sorted active prefix."""
    ordered = sorted(y, reverse=True)
    s = ZERO
    for j, u in enumerate(ordered, 1):
        s += u
        theta = (s-1)/j
        if j == len(y) or ordered[j] <= theta:
            return tuple(max(ZERO, a-theta) for a in y)
    raise ValueError("empty simplex")


class Game:
    def __init__(self, sizes, payoffs):
        if not sizes or any(type(k) is not int or k < 1 for k in sizes):
            raise ValueError("nonempty lists of positive action counts required")
        self.sizes = tuple(sizes)
        self.m, self.n = len(sizes), sum(sizes)
        if len(payoffs) != prod(sizes) or any(len(row) != self.m for row in payoffs):
            raise ValueError("payoffs must have product(sizes) rows of length m")
        if any(isinstance(u, (float, bool)) for row in payoffs for u in row):
            raise ValueError("use integers or rational strings for payoffs")
        self.rows = tuple(tuple(Q(u) for u in row) for row in payoffs)
        if any(not 0 <= u <= 1 for row in self.rows for u in row):
            raise ValueError("payoffs must belong to [0,1]")
        self.profiles = tuple(product(*(range(k) for k in sizes)))
        self.labels = tuple((i,a) for i,k in enumerate(sizes) for a in range(k))
        self.groups = tuple(tuple(j for j,(i,a) in enumerate(self.labels) if i == h)
                            for h in range(self.m))

    def point(self, i, a):
        return tuple(Q(int(b == a)) for b in range(self.sizes[i]))

    def start(self):
        return tuple(self.point(i, 0) for i in range(self.m))

    def replace(self, x, label):
        i,a = label
        return x[:i] + (self.point(i, a),) + x[i+1:]

    def action_values(self, x):
        """All pure deviation values. Prefix/suffix products also work at zeros."""
        ans = [[ZERO]*k for k in self.sizes]
        for a, row in zip(self.profiles, self.rows):
            left = [ONE]
            for i, b in enumerate(a):
                left.append(left[-1]*x[i][b])
            right = ONE
            for i in reversed(range(self.m)):
                if row[i]:
                    ans[i][a[i]] += row[i]*left[i]*right
                right *= x[i][a[i]]
        return ans

    def deficits(self, x):
        u = self.action_values(x)
        current = [dot(xi, ui) for xi,ui in zip(x,u)]
        return tuple(1-u[i][a]+current[i] for i,a in self.labels)

    def score(self, x):
        return self.m * min(self.deficits(x))

    def small_active_set(self):
        """The recursion of §02.1, unrolled from the first active player."""
        x = list(self.start())
        active = [i for i,k in enumerate(self.sizes) if k >= 2]
        for t,i in enumerate(active,1):
            u = self.action_values(x)[i]
            best = self.point(i, max(range(len(u)), key=u.__getitem__))
            x[i] = tuple(((t-1)*a+b)/t for a,b in zip(x[i],best))
        return tuple(x)

    def direction(self, x, history):
        """§§01.3–01.4. Each column is indexed by one replacement."""
        m, n = self.m, self.n
        zero = (ZERO,)*n
        aim = 3-Q(41,m)
        gain = tuple(2-history[i] for i,a in self.labels)
        cols = []
        for j,w in enumerate(self.labels):
            col = tuple(m*d for d in self.deficits(self.replace(x,w)))
            # A direction already passing every row is a valid early exit.
            if min(col) >= aim:
                return tuple(Q(int(k==j)) for k in range(n)), zero
            cols.append(col)
        alpha = Q(1,m*n*(5*m)**2)
        rounds = 2*n*(5*m)**2*m*m
        weights = (Q(1,n),)*n
        zsum, vsum = list(zero), list(zero)
        for _ in range(rounds):
            j = next((j for j,c in enumerate(cols) if dot(weights,c) >= 5), None)
            if j is not None:
                z = tuple(Q(int(k==j)) for k in range(n))
                v, scores = zero, cols[j]
            else:
                z = weights
                v = tuple(a if g > 0 else ZERO for a,g in zip(z,gain))
                bonus = dot(gain,v)
                scores = tuple(bonus+dot(row,z) for row in zip(*cols))
            if min(scores) >= aim:
                return z, v
            for j in range(n):
                zsum[j] += z[j]
                vsum[j] += v[j]
            weights = project([a-alpha*b for a,b in zip(weights,scores)])
        return tuple(a/rounds for a in zsum), tuple(a/rounds for a in vsum)

    def update(self, x, history):
        z,v = self.direction(x, history)
        m,n = self.m,self.n
        R = 8*n*m*m
        nums = [int(a*R) for a in z]
        nums[0] += R-sum(nums)
        marks = [int(a*R) for a in v]
        newx, newh = [], []
        for i, group in enumerate(self.groups):
            den = 4*m*R + sum(nums[j] for j in group)
            newx.append(tuple((4*m*R*a+nums[j])/den for j,a in zip(group,x[i])))
            marked = sum(marks[j] for j in group)
            newh.append((1-Q(1,4*m))*(history[i]+Q(marked,4*R)))
        return tuple(newx), tuple(newh)

    def solve(self, force_updates=False):
        m = self.m
        target = 2-Q(64,m)
        active = sum(k > 1 for k in self.sizes)
        if m <= 64 or (not force_updates and active*target <= m):
            x = self.small_active_set()
            if self.score(x) < target:
                raise ArithmeticError("recursive guarantee failed")
            return x, 0
        x,hist = self.start(), (ZERO,)*m
        for t in range(2*m*m+2):
            if self.score(x) >= target:
                return x,t
            if t == 2*m*m+1:
                break
            x,hist = self.update(x,hist)
        raise ArithmeticError("outer iteration bound violated")


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('input', help='JSON with actions and payoffs')
    p.add_argument('--updates', action='store_true',
                   help='disable the optional small-active-set shortcut for m>64')
    args = p.parse_args()
    # All rationals may be longer than the interpreter's decimal conversion default.
    if hasattr(sys, "set_int_max_str_digits"):
        sys.set_int_max_str_digits(0)
    with open(args.input,encoding='utf-8') as f:
        data = json.load(f)
    G = Game(data['actions'],data['payoffs'])
    x,steps = G.solve(args.updates)
    score = G.score(x)
    print(json.dumps(dict(profile=[[str(a) for a in xi] for xi in x],
                          updates=steps, coefficient=str(score),
                          maximum_regret=str(1-score/G.m),
                          target_coefficient=str(2-Q(64,G.m))), indent=2))


if __name__ == "__main__":
    main()

