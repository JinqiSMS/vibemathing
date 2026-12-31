"""Exact arithmetic checks of isolated steps, not a replacement for a proof."""
import json
from fractions import Fraction as Q
from itertools import combinations, product
from math import prod
from pathlib import Path
import random
import unittest

from ane import Game, project


def direct_score(g, x):
    """Enumerate full profiles after each deviation, independently of action_values."""
    def utility(i, z):
        return sum(row[i]*prod(p[a] for a,p in zip(act,z))
                   for act,row in zip(g.profiles,g.rows))
    max_regret = max(utility(i, g.replace(x,w))-utility(i,x)
                     for w in g.labels for i in [w[0]])
    return g.m*(1-max_regret)


def loss(i,j,k,f):
    if i == j == k:
        return Q(1,3)
    if i == j or i == k:
        return Q(1,2)
    if j == k:
        return Q(0)
    return Q(int(f[tuple(sorted((i,j,k)))] == i))


class ExactChecks(unittest.TestCase):
    def test_projection(self):
        for y in product([Q(-2),Q(0),Q(1,7),Q(1,3),Q(2)],repeat=4):
            z = project(y)
            self.assertEqual(sum(z),1)
            self.assertGreaterEqual(min(z),0)
            cutoff = max(a-b for a,b in zip(y,z))
            self.assertEqual(z,tuple(max(0,a-cutoff) for a in y))

    def test_profiles_and_shortcut(self):
        rng = random.Random(29)
        for dims in [[1],[3],[1,1,1],[2,2],[2,3,1,2],[2,2,2,2]]:
            for _ in range(6):
                g = Game(dims,[[Q(rng.randrange(12),11) for _ in dims]
                               for _ in range(prod(dims))])
                x,_ = g.solve()
                self.assertTrue(all(sum(row) == 1 and min(row) >= 0 for row in x))
                self.assertEqual(g.score(x),direct_score(g,x))
                self.assertGreaterEqual(g.score(x),Q(g.m,max(1,sum(k>1 for k in dims))))

    def test_65_explicit_updates(self):
        raw = json.loads(Path(__file__).with_name('example-65.json').read_text())
        g = Game(raw['actions'],raw['payoffs'])
        x,steps = g.solve(force_updates=True)
        self.assertEqual(steps,5)
        self.assertEqual(x[0][0],Q(260,261)**steps)
        self.assertEqual(g.score(x),direct_score(g,x))
        self.assertGreaterEqual(g.score(x),2-Q(64,65))
        self.assertLess(65*(1-Q(260,261)**(steps-1)),2-Q(64,65))

    def test_marking_and_grid_formula(self):
        # Isolate the actual update with a fixed feasible direction in a zero game.
        g = Game([2,1,1],[[0,0,0],[0,0,0]])
        z = (Q(1,7),Q(2,7),Q(3,7),Q(1,7))
        v = (Q(1,8),Q(1,9),Q(1,4),Q(1,12))
        g.direction = lambda x,h:(z,v)
        x,h = g.update(g.start(),(Q(0),)*3)
        self.assertEqual(x[0][1], Q(82,4*3*288+42+82))
        self.assertEqual(h[0], Q(11,12)*Q(36+32,4*288))
        self.assertTrue(all(sum(row) == 1 and min(row) >= 0 for row in x))

    def test_tournament_normalizations(self):
        # All 3^4 tournaments on four vertices, including support boundaries.
        V = range(4)
        triples = list(combinations(V,3))
        samples = [(1,0,0,0),(0,2,1,0),(1,2,4,3),(1,1,1,1)]
        for choices in product(*triples):
            f = dict(zip(triples,choices))
            for weights in samples:
                q = [Q(v,sum(weights)) for v in weights]
                for i in V:
                    pair = sum((q[b]*q[c] for b,c in combinations(V,2)
                                if i not in (b,c) and f[tuple(sorted((i,b,c)))] == i), Q(0))
                    D = q[i]+pair
                    t = sum(q[j]*q[k]*loss(i,j,k,f) for j in V for k in V)
                    self.assertEqual(t,q[i]-Q(2,3)*q[i]**2+2*pair)
                    self.assertTrue(D/3 <= t <= 2*D)

    def test_seven_player_reduction(self):
        # Check 04.1 via an independent six-opponent enumeration.
        V = range(3)
        q = [Q(1,6),Q(2,6),Q(3,6)]
        for loser in V:
            for a in V:
                fail = sum(prod(q[u] for u in labels) for labels in product(V,repeat=6)
                           if a in labels or (a == loser and len(set(labels)|{a}) == 3))
                D = q[a]+(prod(q[u] for u in V if u != a) if loser == a else 0)
                self.assertLessEqual(fail,30*D)


if __name__ == "__main__":
    unittest.main(verbosity=2)

