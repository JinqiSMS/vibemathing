---
fact_id: 9cee2aff98924cdc
problem_id: multiplayer_approx_nash
author: max5
predecessors: [f3994d2761def96a, 0777f73533f2b28e, 638275a869c50ecf]
glossary_introduces: {}
external_refs: []
---

## statement
**High-priority pairs on growing sets and a separate test for incoming arcs.**

A tournament on a finite nonempty set V of N vertices chooses a loser per unordered triple of distinct vertices. Write $T(i;x,y)$ for first-slot loss, sharing a unit equally among occurrences of a repeated vertex on repetitions. Average independently on laws and put
\[
 F_i(x,y)={\bf1}_{T(i;x,y)=1},\qquad
 D_i(q)=q_i+\sum_{\{x,y\}\in\binom V2}q_xq_y F_i(x,y)
\]
for a probability law q. Fix integers $r\ge1,d\ge0$ and rationals $0<\rho,\theta\le1/2$.

Use the following hidden conditions. For each $x\in V$ take a set $H_x\subseteq V\setminus\{x\}$, drawing an arc $x\to i$ for $i\in H_x$. Both directions are allowed.

1. Require $H_x$ to be feasible for the list $(x)$ with parameters $r,\rho,\theta$ in the following sense. A list A is ordered if its vertices are distinct and the earliest loses on every triple within it. A set follows A if disjoint from it and every triple in their union meeting A designates its earliest entry from A. Define feasible sets S at ordered A of lengths 1 through r recursively. Require that every vertex of S individually follows A. For every probability law u on S making
\[
      \Pr_{y,z\text{ independent from }u}
                         [y\ne z,\ \{y,z\}\text{ follows } A]\ge1-\theta
\]
require $|A|<r$ and a $y\in\operatorname{supp}u$ such that some feasible subset of S for the list $Ay$ obtained by appending y has u-mass at least $\rho$. Thus at length r no such u is permitted.

2. For every nonempty subset S of V choose a subset $e(S)\subseteq S$ of size one or two. Give each $i\in S$ a bit $B_i(S)$. If it is one, i must point to an element of $e(S)$. If zero, one of the following must hold.
   * $i\in e(S)$.
   * An element of $e(S)$ points to i.
   * $e(S)=\{x,y\}$ and $F_i(x,y)=1$.

3. On every chain of nonempty subsets $S_1\subseteq\cdots\subseteq S_{d+1}$, the vectors $(B_i(S_j))_{j=1}^{d+1}$ for $i\in S_1$ omit at least one Boolean pattern.

With
\[
 h=2048(d+1),\qquad
 \gamma=\min\left\{\frac1{32h},\frac{\theta\rho^{2r}}{2^{26}(r+1)^2}\right\}
\]
there is a deterministic algorithm given the table and parameters alone producing a rational law q with $\min_iD_i(q)\ge\gamma$ or correctly reporting that no such hidden data exist. At input length L its bit cost is
\[
             (2N+L)^{O(d+1)}
             2^{O((r+1)^2\log_2(2/\rho)+(r+1)\log_2(2/\theta))}.
\]

**Application.** A pair is neutral when it has no arc in either direction. Suppose there is a strict total order on the neutral pairs such that whenever all three pairs of a triple are neutral, the loser is opposite the greatest pair. Suppose also that each link $F_x$ restricted to $H_x$ has clique number at most k, where $k\ge1$, and the family $\{H_x:x\in V\}$ has VC dimension at most v, meaning no set of $v+1$ vertices has all subsets as intersections with this family. Then the algorithm succeeds with
\[
                    r=1,\qquad \rho=1/2,\quad\theta=1/(2k),
                     \qquad d=10(v+1).
\]
All choices on triples containing an arc are arbitrary subject to the link clique condition. In particular there is no complexity bound on how a vertex orders its incident neutral pairs.

For example, assign ordered pair costs $b_{ij}=a_{ij}+g_{ij}$ with $a_{ij}=-a_{ji}\in\{-1,0,1\}$ and $g_{ij}=g_{ji}\in[0,1/10]$. Designate a minimizer i of $b_{ix}+b_{iy}$ on each triple $\{i,x,y\}$ with ties resolved by earliest vertex in a fixed order. It suffices that the outgoing sets $\{j:a_{ij}=1\}$ have VC dimension at most v, taking $k=1$. No weights or order are needed.

For the game application of 638275a869c50ecf at the fixed parameters set
\[
    \tau=(\gamma/10^6)^4,\qquad t=\tau^2/1000,\qquad
    c=2+t,\qquad m_0=\lceil1000/(t^2\tau)\rceil.
\]
On explicitly tabulated games with $m\ge m_0$ players and rational payoffs in $[0,1]$ on nonempty finite action sets, a deterministic polynomial bit algorithm gives a rational product profile of maximum unilateral gain at most $1-c/m$ or an actual tournament call in that reduction lacking the stated hidden data.

## proof
Write
\[
         R_i(p)=p_i+\sum_{x:\,i\in H_x}p_x,\qquad \alpha=1/64
\]
for a law p. This lies in $[0,1]$ because there are no loops. The proof will give a short list of pairs or singletons and an auxiliary law covering all remaining vertices by these incoming masses. Only the short list will have to be enumerated.

**A fixed point for selecting the pairs.** Given p, draw t uniformly from $[\alpha,2\alpha]$ and use
\[
                      S_t(p)=\{i:R_i(p)\le t\}.
\]
Put $b_i(t,p)=B_i(S_t(p))$ if $i\in S_t(p)$ and zero otherwise. For every t we have
\[
        \sum_i p_i b_i(t,p)
          \le\sum_{x\in e(S_t(p))}\sum_{i:\,x\in H_i}p_i
          \le 4\alpha,                                              \tag{4}
\]
with the sum taken as zero for the empty set. This uses precisely the implication from a one bit to an outgoing arc and the small incoming masses of the at most two selected vertices.

The vector $b(p)=\mathbb E_t b(t,p)$ is continuous in p. For two choices of p the two threshold sets agree except on intervals of total length at most the sum of the changes in absolute value of all $R_i$. Use the simplex fixed point result proved in 0777f73533f2b28e on the map taking p to the unique maximizer over laws y of
\[
               y\cdot b(p)-\|y-p\|_2^2 .
\]
The quadratic term gives strict concavity, and on the compact simplex limits of solutions along a convergent sequence obey the limiting maximizing inequalities, giving continuity. At a fixed point p, comparing to $(1-\lambda)p+\lambda e_i$ for a point mass $e_i$, dividing by $\lambda>0$ and letting it tend to zero yields $b_i(p)\le p\cdot b(p)$. By (4) we conclude
\[
                    \mathbb E_t b_i(t,p)\le 1/16
                                    \qquad(i\in V).                 \tag{5}
\]
This fixed point is used for existence only. It can be irrational.

**Uniformity only on one chain.** Keep this p and let $I=\{i:R_i(p)<\alpha\}$. All these vertices belong to every $S_t(p)$. If I is nonempty, on any m thresholds the $b_i(t,p)$, $i\in I$, have at most $\sum_{j=0}^d\binom mj$ different traces. Indeed, after sorting, any $d+1$ positions form one of the chains of condition 3, with I contained in the smallest set. The counting bound follows by deleting the last position: the union of the two projections has the same upper dimension bound and their intersection has dimension at most $d-1$, since otherwise the last position could be appended to a shattered set. Induction with the binomial recursion proves the bound, starting at zero positions and assigning size zero to negative dimension.

There are h thresholds such that for every $i\in I$ at most $h/4$ of its bits are one. Here are the estimates. Take two independent samples of h thresholds each. If some i has more than $h/4$ ones on the first, choose one such i depending just on this sample. With conditional probability at least $1/2$ its count on the second is at most $h/8$ by (5) and Markov's inequality. The difference of counts then exceeds $h/8$. The law is unchanged by independently swapping the two samples at each position with probability $1/2$. Conditional on the pooled ordered pairs of values before swapping, for each fixed trace the random difference is a sum of h independent random signs times coefficients of absolute value at most one. Its chance of exceeding $h/8$ is at most $\exp(-h/128)$ by the exponential moment with exponent $1/8$, using $\cosh x\le\exp(x^2/2)$ from the power series. Hence the probability of a bad first sample is bounded by
\[
              2\exp(-h/128)\sum_{j=0}^d\binom{2h}{j}<1 .
\]
For $d\ge1$ the sum is at most $(2\mathrm e h/d)^d$ by evaluating the binomial expansion at $d/(2h)$, and $2\mathrm e h/d\le8192\mathrm e<\exp(11)$. For $d=0$ the sum is one. This proves existence.

For each selected threshold take the uniform law $u_s$ on its singleton or pair $e(S_t(p))$, $1\le s\le h$. If I was empty, simply take arbitrary singleton laws. Set $q_0=h^{-1}\sum_s u_s$. For $i\in I$ with $R_i(q_0)<1/8$ fewer than $h/4$ of the selected sets can contain i or a vertex pointing to i, since each such set contributes at least $1/(2h)$ to $R_i(q_0)$. At least $h/2$ sets therefore have a zero bit and neither of these two properties. They must be pairs against which i loses. Nonnegativity gives
\[
              D_i(q_0)\ge h^{-2}\sum_s D_i(u_s)\ge1/(8h).
\]
Consequently the set
\[
                        U=\{i:D_i(q_0)<1/(8h)\}
\]
has a common law $w_*=(p+q_0)/2$ satisfying
\[
                         R_i(w_*)\ge1/128\qquad (i\in U).            \tag{6}
\]
This holds also if I is empty. No VC bound was used for the incoming sets.

**Recovering a product without the auxiliary law.** Enumerate all lists of h one- or two-element subsets and form $q_0,U$ as above. If U is empty return $q_0$. For every other list run a test with weak responses supported on U. The construction is the one of f3994d2761def96a beginning at level 1. We give details to address the different initial level, support restriction and constants. Take
\[
   \xi=\theta\rho^{2r}/(2^{20}(r+1)),\qquad
   \delta=\xi/(r+1),\quad L_0=\lceil\log_2(2N)\rceil .
\]
At a supplied prior w, start unit weights on U. Use their normalization z as the weak response if $T(z;w,y)\le\delta$ for all vertices y. Otherwise choose a maximizing y and multiply weights i by $1-T(i;w,y)/2$. If this continues for $J=\lceil4L_0/\delta\rceil$ rounds the sum is at most $N\exp(-J\delta/2)$ and each weight is at least $\exp(-J T(i;w,v))$ for the empirical law v of chosen y, since $\ln(1-s/2)\ge-s$ on $[0,1]$. Thus $T(i;w,v)\ge\delta/4$ for $i\in U$. Then $q_1=(w+v)/2$ has $D_i(q_1)\ge\delta/16$ throughout U by symmetry in the two last slots, nonnegativity and $T(i;q,q)\le2D_i(q)$ (the repetition contribution is at most $2q_i$). Return $(q_0+q_1)/2$, which gives the required score $\gamma$, by retaining at least one fourth of each component score.

Initialize a sequence with one arbitrary prior. In a call at level $j=1,\ldots,r$, start fresh unit weights on V. In each of $M=\lceil4L_0/\xi\rceil$ rounds append their normalization temporarily to the sequence. If $j<r$, retrieve a law z recursively from level $j+1$ on that longer sequence. If $j=r$ take the preceding weak response to the mean of the $r+1$ priors. Always propagate a product success back and terminate in that event. In the absence of success use the weight multiplier
\[
                1+\xi\left\lfloor(1-T(i;z,z))/\xi\right\rfloor .
\]
A completed call returns the average of its M laws z. Every z is supported on U and satisfies $T(z;w,y)\le\xi$ for every prior on the current path and every vertex y, by nonnegativity at the bottom and linearity for averages. Hence all its atoms are at most $3\xi$ by using $T(i;x,i)\ge1/3$. The current normalized prior w satisfies $1-T(w;z,z)=2T(z;w,z)\le2\xi$, so the final weight sum is at most $N\exp(2M\xi)$. By $\ln(1+s)\ge s/2$ on $[0,1]$, for each i the mean of $1-T(i;z,z)$ over the M rounds is at most $2\ln N/M+5\xi\le6\xi$.

As in f3994d2761def96a, set
\[
    \beta_{r+1}=0,\qquad
    \beta_j=\beta_{j+1}/\rho+\sqrt{15\xi(r+1)/\theta}
                       \quad(j=r,\ldots,1).
\]
The returned law at level j gives mass at most $\beta_j$ simultaneously to all feasible sets S for all ordered lists A of length j. To see this by backward induction, condition the law z of a round on S when its mass is positive. If the resulting law triggers the extension in condition 1 then $j<r$ and $\rho z(S)\le\beta_{j+1}$ by induction on the returned child law. Otherwise
\[
       \theta z(S)^2\le 3\xi+2\sum_{x\in A}(1-T(x;z,z)).
\]
Indeed collisions cost at most $3\xi$. For distinct elements in S the only remaining conditions are losses of the members x of A against that pair because of individual following. Use $1-F_x\le2(1-T(x;\cdot,\cdot))$. Averaging the two-case bound on $z(S)$ and applying Cauchy–Schwarz to the square root proves the induction.

For the resulting law $\sigma$ from level 1, $\sigma_i\le3\xi$ and for all i,
\[
                 \sigma(H_i)\le\beta_1
                   \le 2\rho^{1-r}\sqrt{15\xi(r+1)/\theta}
                   \le\sqrt{15}/1024.
\]
But (6) implies
\[
          1/128\le\sum_{i\in U}\sigma_i R_i(w_*)
                   =\sum_x w_*(x)(\sigma_x+\sigma(H_x)),
\]
which violates these bounds. Thus at least the list guaranteed by (5) gives a product, and if every list fails the hidden conditions cannot hold.

All choices can use fixed deterministic ties. There are at most $(2N)^{2h}$ lists. As in f3994d2761def96a one list costs a polynomial in $2N+L,r,(M+1)^{r+2},J$. Explicitly, the rounded multipliers permit current priors formed with bit lengths polynomial in M and the parameter lengths independently of the deeper return values. Bottom priors average $r+1$ such laws. The J updates there use common denominators per round bounded by 12 times the bottom prior denominator. A returned law is an average of at most $M^r$ bottom laws, so its entries and quadratic evaluations can use products of denominators with polynomial bit lengths in the stated quantities. Substitution and $L_0^{O(r+1)}\le (2N)^{O(1)}2^{O((r+1)\log_2(2r+2))}$ give the claimed bit bound.

**Applications.** The graph on $H_x$ of pairs following $(x)$ is just its restricted link. With clique number at most k its adjacency probability under any law on $H_x$ is at most $1-1/k$. Indeed shifting the combined mass of two nonadjacent support vertices to the one with greater neighbor mass cannot decrease adjacency probability, and on the resulting clique the sum of squared masses is at least $1/k$. Thus condition 1 holds with the stated parameters.

For a subset S use its greatest neutral pair if one exists, otherwise any singleton. Take the bit to indicate that i points to an endpoint. If i has bit zero, lies outside the choice and receives no arc from it, then all its pairs to the endpoints are neutral. The singleton case would contradict the lack of a neutral pair. In the pair case the three pairs are neutral and the chosen pair is greatest, so i loses. On m sets the bits are functions of the intersections of $H_i$ with at most $2m$ vertices. The preceding dimension count bounds their number by $\sum_{j=0}^v\binom{2m}j$. This is below $2^m$ for $m=10(v+1)+1$. Indeed for $v\ge1$ it is at most $(2\mathrm e m/v)^v\le(42\mathrm e)^v<2^{10v}$, and at $v=0$ it equals one. This verifies condition 3.

In the ordered cost example draw $i\to j$ for $a_{ij}=1$. Against two out-neighbors i has cost at least 2 and each other vertex has cost at most $-1+1+2/10$, so the restricted link has no edges. On an all-neutral triple the cost of a vertex is the sum of the three pair values minus the opposite pair value. Order neutral pairs by g, resolving ties in favor of the lexicographically greatest pair of increasingly ordered endpoints in the vertex order. This selects the earliest vertex among the cost minimizers.

Finally the score is exactly that of 638275a869c50ecf with $\gamma<1/100$. Retain the first failed instance in its at most $1+\lceil12/(t\tau^2)\rceil$ polynomial-size calls. If all succeed, its algorithm gives the stated game guarantee.
