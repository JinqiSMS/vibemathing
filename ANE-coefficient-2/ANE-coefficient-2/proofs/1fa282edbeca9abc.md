---
fact_id: 1fa282edbeca9abc
problem_id: multiplayer_approx_nash
author: max5
predecessors: [329e1c795a5ac785, 638275a869c50ecf]
glossary_introduces: {}
external_refs: []
---

## statement
**A common negative comparison for every designated incidence of a random ordered list and antichain tree.**

In a tournament on a nonempty finite V, each triple of distinct vertices has one designated loser. Write $T(i;x,z)$ for loss of the first slot, splitting unit loss equally among occurrences of the repeated vertex on repetitions. Use independent extensions on laws unless a joint law W of the opponents is specified. Put
\[
 F_i(x,z)={\bf1}_{T(i;x,z)=1},\quad
 R(v,p)=\max_z T(v;p,z),\quad
 D_i(q)=q_i+\sum_{\{x,z\}\subset V,\ x\ne z} q_x q_z F_i(x,z)
\]
with unordered pairs. Call a list ordered when distinct with the earliest member designated in every triple. A set follows a list when disjoint from it and every triple of their union meeting the list designates its earliest list member. Write $\Gamma$ for the supremum of the absolute matrix pairing with inner products of real unit-ball vectors in any common finite dimension. Sign rank at most d means realization by signs of nonzero inner products in dimension d, positive for ones.

Fix integers $d,D,k\ge1$, $r,l\ge2$ and rational $0<\lambda\le1/4$. Take any positive integer h and any set I of $s\ge1$ prescribed anchors, with uniform law u. Define
\[
\begin{gathered}
 n=r^D,\quad M=l(n+2^n),\quad e=2^{-20}/M^4,\quad H=h+s+1,\quad
 \beta=e^2/(128 M H),\\
 K=(2(\lceil(12800(d+1)^3)^4\rceil+2d))^d,\qquad
 \theta=1/(128K),\quad \delta=\lambda/(128M^3),\quad
 \rho=\min\{\delta,\beta/(2M)\}.
\end{gathered}
\]
Use the first integer $t\ge1$ with
\[
 (2t+1)^k\le L,\qquad L=\left\lfloor (\delta/128)2^{\lfloor\delta^2t/2^{15}\rfloor}\right\rfloor.
\]
Set
\[
 \gamma=\min\{e^2/(2^{16} M^2 H^3),\rho/1024,1/(200t^2)\}.
\]
There is a deterministic polynomial bit algorithm, with exponent independent of h and s, to find a rational law q with $D_i(q)\ge\gamma$ on V or output all the following data. All output laws are rational with polynomial-size support.

**Shared comparisons.** There is a nonempty set B of labels with one symmetric law W on ordered pairs of vertices, marginal p, such that
\[
  R(p,u)\le4\beta,\qquad \Gamma(W-p\otimes p)\le\theta,\qquad
  T(b;W)\ge1/8,\quad T(b;p,p)\le e\quad (b\in B).
\]
Let E be the unordered pairs of distinct vertices of B on which every anchor in I loses. A law $\nu$ on $B\times E$ is supported on $(i,\{x,z\})$ with $i,x,z$ distinct and $F_i(x,z)=0$.

**Structures.** A single law $\mu$ supplies an ordered list A of length h and a set $Z\subseteq B\setminus I$ following A, with every pair in Z in E. Each atom contains the following structure on Z. There are l distinct vertices at each leaf of a full r-ary tree of depth D. For each antichain J of internal nodes, including the empty antichain, there are l testers $Y_{J,1},\ldots,Y_{J,l}$. All these positions are distinct and constitute Z. An antichain has no two nodes in strict ancestor-descendant relation.
* For two different leaf vertices x,z let v be the least common ancestor of their leaves, the leaf itself if the same. For $b=Y_{J,j}$, $F_b(x,z)=1$ if no member of J lies in the subtree at v including v. If x lies below $a\in J$ and z is outside the child subtree of a containing x then $F_b(x,z)=0$.
* In that last situation of x below $a\in J$, $F_b(x,Y_{J',t'})=0$ for any other tester $Y_{J',t'}$ with $J'$ containing no strict descendant of a. For $i<j$, $F_{Y_{J,j}}(Y_{J,i},z)=0$ for every z in Z different from these two testers. Thus for each J its l testers in index order form an ordered list.

For each position in Z its vertex lies in the support of a supplied law v on B with $R(v,p)\le2\beta$, $R(v,u)\le4\beta$ and atoms at most $6\beta$. For every b in these supports, let $U_b$ consist of pairs $(x,z)$ where $b,x,z$ are distinct outside I, their set follows A and every anchor loses against every pair of the three. Write $p^2=p\otimes p$. We have
\[
 (W+p^2)(U_b^c)\le1/128,\qquad
 (W+p^2)\{(x,z)\in U_b:C(x,z)\ne F_b(x,z)\}>1/32
\]
for every Boolean matrix C on V of sign rank at most d. The same B, W, p and $\nu$ apply to every atom, while A and the position laws may vary.

**The universal estimate.** For any Boolean table $C_i(f)$ on $B\times E$, a trace on a set of pairs is the restriction of one row to that set. If on every set of at most $2t$ pairs there are at most L different traces, then
\[
  \mathbb E_{\mu}\sum_{Q\in\binom Z3} C_{i(Q)}(Q\setminus\{i(Q)\})
       \ \le\ \lambda+20M^3\,\mathbb E_\nu C_i(f),                 \tag{1}
\]
where $i(Q)$ denotes the designated vertex. The trace hypothesis holds in particular when the family of rows has VC dimension at most k on E, meaning no $k+1$ pairs have all patterns. The estimate is simultaneous for all these tables and needs no sign rank bound on them. It tests every triple of the drawn structure, including those whose designations are unspecified by the tree rules.

Consequently, if $C_i(f)\le F_i(f)$ on distinct triples and it satisfies the trace hypothesis, with probability at least $1-\lambda$ **all** triples in Z have zero retained designation. In particular a sufficient condition for product success is that on V there exist hidden subsets of the links with row VC dimension at most k such that every ordered list of length l has at least one triple whose designated incidence belongs to the subsets. Equivalently for this condition, one can delete such low VC subsets from the links and leave no fully retained ordered list of length l. The algorithm needs none of the subsets.

For the game application at fixed h,s use any deterministic polynomial selection of I when $|V|\ge s$. Put
\[
 a=\gamma/10^6,\qquad \tau=a^4,\qquad z=\tau^2/1000,\qquad
 c=2+z,\quad m_0=\lceil1000/(z^2\tau)\rceil.
\]
For $m\ge m_0$ players, finite nonempty action sets and rational payoffs in $[0,1]$ explicitly listed in B' bits, a deterministic polynomial bit algorithm gives a rational product profile of maximum unilateral expected payoff gain at most $1-c/m$ or an actual tournament call from 638275a869c50ecf exhibiting the data above. This yields the profile guarantee when every such call with $|V|\ge s$ satisfies the sufficient condition.

## proof
We strengthen the construction of 329e1c795a5ac785 by making its last weak-response requests satisfy additional linear tests. The tests change between constructions, while the common comparison is determined before any of them. A missed label on a sample will give a distribution comparing positive and negative incidences. We average these using a learner with one coordinate per positive incidence.

Write $N=|V|$. The uniform law works if $H\ge N$, so assume $H<N$. We use $T(i;q,q)\le 2D_i(q)$ and $1-F_i\le2(1-T(i;\cdot,\cdot))$, by the two orders of a pair and the shares on repetitions. In particular for any two laws w,z,
\[
             D_i((w+z)/2)\ge T(i;w,z)/4 .                          \tag{2}
\]

**The part held fixed.** Use the proof of 329e1c795a5ac785 through the end of its section on the same comparison for an entire residual problem. We recall precisely what is used. It gives a law on records of length h, successful records being ordered A, and a set $B_0$ whose members individually follow a successful record with probability at least $1-e$. Let $w_h$ be the expected slot counts, including the extra fixed vertex of that proof, divided by $h+1$. Put $w=(u+w_h)/2$. There are at most two stored laws covering the outside of a set $B\subseteq B_0$ at scores at least
\[
       g_0=\min\{e^2/(64h^3),\beta/(32M)\}.
\]
Here and below covering at a score means every indicated vertex attains that score on at least one of the laws. If B is empty return their average. Otherwise (3) there gives W with marginal p supported on $B_0$, $R(p,w)\le 2\beta$, $T(w;W)\ge1-3\beta$, and the stated discrepancy. The set B consists of the labels passing the two score comparisons in our statement. This step also accounts for all early solution exits of that construction. In particular $g_0/9\ge e^2/(2^{16}M^2 H^3)$ by the definitions. The laws, records, B, W and p are now fixed.

**A split estimate.** For a list of $2t$ elements of E, repetitions allowed, choose a uniform subset S of t positions. Write $C_i[S]$ for the sample mean of row i on those positions. For any table in the assertion,
\[
       \mathbb E_S\max_{i\in B}\big(C_i[S^c]-C_i[S]\big)
                                  \le \delta/64 .                     \tag{3}
\]
Indeed generate a uniform random pairing of the positions and independently choose one position of each pair by a fair coin. Permutation symmetry gives the uniform S. Conditional on the pairing, a fixed difference times t is a sum of independent signed numbers of absolute value at most one. For $a>0$ each factor in the exponential moment at a is at most $\exp(a^2/2)$ by the power series of the hyperbolic cosine, using $(2j)!\ge 2^j j!$. Thus the probability of a given difference exceeding $\delta/128$ is at most $\exp(-t\delta^2/2^{15})$, by taking $a=\delta/128$. At most L traces occur. The union bound and the definition of L bound this probability for their maximum by $\delta/128$. The maximum is at most one, proving (3).

For the VC claim, on m distinct points the number of traces of VC dimension at most k is at most $\sum_{j=0}^k\binom m j$. To see this, on dropping one point count all remaining traces once, then count once more just those having both extensions. The latter family has dimension at most $k-1$ since otherwise the dropped point completes a shattered set. Induction with the empty ground set and the case of dimension zero (at most one trace) gives the sum by Pascal's identity. It is at most $(m+1)^k$ for $k\ge1$ by encoding a sorted subset with zero padding. Exponential growth in t in the definition of L ensures t exists.

**One round of the learner.** Maintain numbers $b_i(f)\in[0,1]$ on $B\times E$ with $F_i(f)=1$. Extend by zero on all other coordinates. This includes coincidences. During this round keep b fixed. Each weak request of the remaining tree construction in 329e1c795a5ac785 uses a list of at most $2M$ priors containing w and p. At a request with mean prior a, we attempt to get a law v on B with
\[
    R(v,a)\le\rho,\qquad \sum_i v_i b_i(f)\le\delta\quad(f\in E).   \tag{4}
\]
Thus $R(v,a')\le\beta$ for every listed prior $a'$. Use the following columns on B:
\[
         T(i;a,z)\ (z\in V),\qquad (\rho/\delta)b_i(f)\ (f\in E).
\]
Starting with unit weights, return their normalization v when all column averages are at most $\rho$. Otherwise take a maximum-average column g and multiply weight i by $1-g(i)/2$. After $m'=\lceil4\lceil\log_2(2N)\rceil/\rho\rceil$ updates, every row has mean chosen value at least $\rho/4$. The total weight is at most $N\exp(-m'\rho/2)$, and each weight is at least the exponential of minus its own sum of chosen values by $\ln(1-y/2)\ge-y$ on $[0,1]$.

If we reach this update bound, let z be the empirical law of the chosen vertices, padding nonvertex steps arbitrarily. The labels in B with $T(i;a,z)\ge\rho/8$ are covered at $\rho/32$ by (2). Let J be the remaining labels in B. If J is nonempty, pair columns must have been chosen and the uniform law P on their occurrences has
\[
                         P b_i\ge\delta/8\quad (i\in J).            \tag{5}
\]
If J is empty the request has given a solution with the stored laws. When J is nonempty look for t pairs from the support of P, allowing repetitions, such that for each $i\in J$ some such pair $f=\{x,z'\}$ has $T(i;x,z')>0$. If they exist, use their $2t$ endpoints uniformly with multiplicity. A disjoint pair selecting i contributes at least $1/(4t^2)$ to $D_i$, and coincidence gives at least $1/(2t)$ directly. This law, the law of (2) and the stored laws give a solution by averaging. Indeed all scores retain at least $1/16$ from their own law, $g_0/16\ge e^2/(2^{16} M^2 H^3)$, and the constants in $\gamma$ suffice. With no pairs needed one may instead use just the at most three available laws.

If no such t pairs exist, stop the round with a **split**. Take $2t$ independent pairs from P and a uniform half S. Choose the first i in J missed by all the pairs of S, using only that subsample, with role as first slot. Take $\nu_0$ to be the law of i and a uniform pair in S. All its incidences have $i,x,z'$ distinct and $F_i(x,z')=0$. Let $c_0$ be the law of i and a uniform pair outside S restricted, without normalization, to $F_i=1$. On the positive coordinates the update vector is $g=-c_0$. By independence of the fresh pairs and (5),
\[
               g\cdot b\le-\delta/8,\qquad
           c_0\cdot C\le \mathbb E_{\nu_0} C+\delta/64              \tag{6}
\]
for every table under consideration. For the second bound apply (3) conditional on the full list and use nonnegativity to restrict to the positive incidences. These laws can be computed directly by enumeration.

If every needed weak request returns (4), the round produces a **structure**. For precision we explain how to select it with small b-score. Run the tree and extraction in the proof of 329e1c795a5ac785, now using (4). All of its estimates on the weak laws still hold. In particular each such v satisfies $R(v,w),R(v,p)\le\beta$ and $\max_i v_i\le3\beta$ by $v_i\le3T(v;w,i)$. The auxiliary tree uses successive child priors as in that proof, and every position law is formed before drawing vertices, conditional on the images of nodes. The tester requests still use only the selected image paths and earlier laws for that antichain. Indeed we may process all possible maps with a fixed deterministic rule in (4). This preserves the independence from unexposed child choices used in the positive and negative incidence estimates. All position laws before the final truncation satisfy the b bounds in (4).

Use the random map, independent draws conditional on the map and independent prefix record as there. The sum of the failure bounds through (6) and the good-label truncation in that proof is
\[
    3M^2\beta+8M^3e+Me+16M^2 H\beta+3072Me<1/4 .
\]
The inequality follows from $M\ge2$, $e=2^{-20}M^{-4}$ and $\beta=e^2/(128 M H)$. In particular the required prefix, tree tests and all support and discrepancy conditions of our statement hold on the successful outcomes, using the same final restriction to labels good for A. That restriction changes the position laws supplied with the structure and retains its drawn vertices.

Before the restriction, sum b over the draws in every choice of a tester position and unordered two opponent positions, meaning here any of the positions may take the role of tester. Use three distinct positions, taking b zero on undefined entries. Conditional on the map the draws are independent, so (4) bounds each expectation by $\delta$ after fixing the opponent draws. The unconditional expectation of the sum is at most $M^3\delta$. Some successful outcome has this sum at most $2M^3\delta$, by the preceding probability bound. Find it by enumeration as in 329e1c795a5ac785. On this outcome every pair is in E and only the designated incidence can have nonzero b for any triple. Let U count the positive incidences in Z, one per triple. Save this structure and use the update vector $g=U/M^3$. We have
\[
                         g\cdot b\le2\delta .                         \tag{7}
\]

**The common comparison.** Initialize all b at zero. Use step size $\xi=\delta/256$ and
\[
                      m_*=\lceil 2^{16} N^3/\delta^2\rceil
\]
rounds unless a solution is found. After each round replace b by the coordinatewise clipping of $b+\xi g$ to the unit cube. For any comparator c in that cube, summing the squared distance inequalities gives
\[
     \sum_{\rm rounds} g\cdot c
      \le \sum_{\rm rounds}g\cdot b
             +\frac{N^3}{2\xi}+\frac{m_*\xi}2
      \le \sum_{\rm rounds}g\cdot b +m_*\delta/128 .               \tag{8}
\]
Indeed each g has sum of absolute values at most one and projection only decreases the distance. There are at most $N^3$ coordinates. Here b in each summand denotes the value before the update.

Let A' count structure rounds and S' split rounds, so $m_*=A'+S'$. Using zero as comparator in (8), with (6),(7), yields
\[
               (1/8-1/128)S'\le (2+1/128) A' .
\]
In particular $A'>0$ and $S'\le18A'$. Take $\mu$ uniform on the saved structures with multiplicities. Apply (8) to C restricted to the positive incidences. By (6) and (7),
\[
 \frac{A'}{M^3}\mathbb E_{\mu} U\cdot C
 \le 2\delta A'+m_*\delta/128
            + \sum_{\rm splits}(\mathbb E_{\nu_0} C+\delta/64)
 \le 3\delta A'+\sum_{\rm splits}\mathbb E_{\nu_0} C .
\]
If there were no splits, the constant table one would give $1\le3M^3\delta$, since Z contains at least three vertices. Thus take $\nu$ the average of the split laws $\nu_0$. The last display implies (1) by the choice of $\delta$. For $C_i\le F_i$ on distinct triples the right hand side is at most $\lambda$. The probability of even one retained incidence is bounded by that expectation, proving the claim for subsets. The ordered tester list follows from the two later testers being unable to lose on any triple of testers of the same J. This gives the stated sufficient condition by restricting the hidden subsets to $B\times E$.

**Bit bounds.** All uses of the construction of 329e1c795a5ac785 have fixed tree parameters and the same h and s as in that result. In particular its checks avoid enumerating length-h lists by using the compressed record law. The number of rounds here is polynomial and all choices of at most $2t$ pairs and their splits have polynomial enumeration cost for the fixed parameters. Split vectors have denominators dividing
\[
          t\binom{2t}{t} (n')^{2t}
\]
where $n'\le m'$ counts pair steps at that request. Structure vectors have denominator dividing $M^3$. Clipping and adding these increments times $\xi$ for polynomially many rounds gives polynomial bit lengths, even using products of these denominators. Each call of (4) uses at most $m'$ updates, multiplying weights using fixed column data within the call. The tree computation has the same polynomial bounds as in 329e1c795a5ac785 with these polynomial-bit inputs. More explicitly, within a node its child priors use weights updated by exact halving. Leaves do not inherit earlier leaf response denominators through such updates. Taking averages up the tree uses polynomially many laws and fixed depth. Tester requests passing earlier laws to later ones have fixed chain length l. No numerical output of the tree is needed as input to a later learner round except the bounded-denominator update vectors. This gives polynomial bit cost with exponent independent of h and s.

Finally apply 638275a869c50ecf at the stated $\gamma\le1/100$, in its unordered score convention. For fixed parameters it uses at most $1+\lceil 12/(z\tau^2)\rceil$ calls of polynomial size. The uniform law handles $N<s$ since $1/N\ge\gamma$ there. Otherwise return a failed call's data or use the solutions in that reduction, proving the game claim.

## intuition
A label distribution can be required to have low current prediction against every pair, in addition to its weak responses. Failure gives a sample comparison between unseen entries and true zeros. A learner on positive incidences balances that comparison against whole antichain trees. The resulting domination holds for all low trace tests, even if the tester has false positives. The earlier discrepancy law does not change between trees.
