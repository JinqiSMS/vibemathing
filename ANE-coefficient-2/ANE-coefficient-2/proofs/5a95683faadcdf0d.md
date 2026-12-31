---
fact_id: 5a95683faadcdf0d
problem_id: multiplayer_approx_nash
author: max5
predecessors: [e7d55a927933d78f, b2b022f5555b582f, 638275a869c50ecf]
glossary_introduces: {}
external_refs: []
---

## statement
**Ordered thresholds with no order supplied, and a uniform obstruction to simplifying one link on another.**

Let a tournament on a nonempty finite set V designate one loser in each three-element subset. Use $T(i;x,z)$ for the first-slot loss, splitting unit loss equally between occurrences of the repeated label on repetitions, and $F_i(x,z)={\bf1}[T(i;x,z)=1]$. Write $L_i$ for the simple graph on V with adjacency $F_i$, so i is isolated. For a law q write $q^2=q\otimes q$ and
\[
                           D_i(q)=q_i+\sum_{\{x,z\}\in L_i} q_xq_z .
\]
Identify graphs with symmetric subsets of ordered pairs when evaluating laws. An induced matching of size l consists of l disjoint edges with no other edges among their endpoints. A Boolean matrix has sign rank at most d if it is given by the signs of nonzero inner products in real dimension d, positive for one.

Fix integers $A,d\ge1,\ l\ge2$, and put
\[
    a=\frac1{2^{18}l^2},\quad s=2^{16}A l^2,\quad \delta=\frac1{4096s},
    \quad v=\left(\frac a{64 A l}\right)^2,\qquad
                     \gamma=\min\{\delta/128,v/8\}.
\]
There is a deterministic polynomial bit algorithm for fixed parameters given the tournament table returning one of the following.

1. A rational law q with $D_i(q)\ge\gamma$ throughout V.
2. A rational law $\pi$ on V with this property. For **every** $i\in\operatorname{supp}\pi$ and every graph $B_i\subseteq L_i$ having no induced matching of size l, put $H_i=L_i\setminus B_i$. For a set of b of $\pi$-mass at least $1-1/(8A)$ both statements hold.
   * There is a clique of size $2l$ in $H_i$ on which $L_b$ induces precisely a matching of size l.
   * $F_b$ on the ordered edges of $H_i$ admits no Boolean completion of sign rank at most d. In fact there is a rational symmetric pair law J, from a polynomial list supplied with $\pi$, such that for every Boolean matrix C of sign rank at most d,
\[
                 J\{(x,z)\in H_i:C(x,z)\ne F_b(x,z)\}>1/64 .
\]

Here is a sufficient condition for outcome 1. Suppose one may choose such a $B_i$ for each i. Draw an arc $i\to b$ between different vertices if **either** the matching configuration is absent on $H_i$ **or** the indicated sign rank completion exists. It suffices that there is no set of $A+1$ vertices without any arcs between them.

In particular V may be partitioned into at most A classes, each with an arbitrary common real score $G(x,z)$ on unordered pairs. Within one class suppose there are thresholds $\theta_i$ and simple graphs $B_i\subseteq C_i$ on $V\setminus\{i\}$ with
\[
         L_i=B_i\ \cup\ \big\{\{x,z\}\in C_i:G(x,z)\ge\theta_i\big\}.
\]
Assume each $B_i$ has no induced matching of size l, and each $C_i$ either has no such matching or has adjacency matrix of sign rank at most d when extended by zero on i. The algorithm succeeds. This includes arbitrary monotone Boolean decoders of the threshold bit and k unary colors assigned separately by each i (monotone in the bit, symmetric in the two colors), using $l=k+1,\ d=k+1$. All partitions, orders, thresholds, graphs, scores, colors and decoders may be hidden.

**Game application.** Use
\[
       h=\gamma/10^6,\qquad \tau=h^4,\qquad t=\tau^2/1000,\quad
                   c=2+t,\qquad m_0=\lceil1000/(t^2\tau)\rceil .
\]
For $m\ge m_0$ players with nonempty finite action sets and payoffs in $[0,1]\cap\mathbb Q$ tabulated in B bits, a deterministic polynomial bit algorithm gives a rational product profile with maximum unilateral expected payoff gain at most $1-c/m$ or a tournament actually requested on ordered pairs of pure profiles in 638275a869c50ecf with outcome 2. The profile guarantee therefore holds under the sufficient condition in each such call.

## proof
We use a sequence of probes without knowing which links may simplify on others. In a round, the vertices not covered by one product must have a large discrepancy. This discrepancy will survive on nearly all other links even after discarding their exceptional edges.

Use independent evaluation of T on laws unless a joint law replaces the last two slots. Write $R(u,w)=\max_z T(u;w,z)$. Put $N=|V|$ and
\[
           n=64 A\lceil\log_2(2N)\rceil .
\]
Start with unit weights on V. In each round use their normalization w in the algorithm of e7d55a927933d78f with d,s as here. If that algorithm gives a product, it suffices since $\gamma\le\delta/32$. Otherwise keep its W and p. We spell out the properties used:
\[
 \begin{split}
    &W\text{ is symmetric with marginal }p,\quad R(p,w)\le2\delta,\quad
         T(w;W)\ge1-3\delta,\qquad T(w;p,p)\ge1-4\delta,\\
    &T(u;W)\ge1/3-\delta\quad\text{if }R(u,w)\le\delta,\\
    &WC-p^2C\le1/32\qquad\text{for every Boolean matrix C of sign rank at most d}.
 \end{split}                                                         \tag{1}
\]
Here $WC$ denotes an expectation. The first line uses the specific search in the proof of e7d55a927933d78f, whose second target in (2) gives $T(w;W)\ge1-2\delta-\theta$ with $\theta\le\delta$, and $T(w;p,p)=1-2T(p;w,p)$. The last line is the bound proved there using (5) of b2b022f5555b582f at tolerance $1/64$ and the resulting $\Gamma(W-p^2)$ bound. In particular these conclusions for a single W hold simultaneously for all such C.

**One product for the complement.** In this round put
\[
             Q=\{b:T(b;W)\ge1/8,\ T(b;p,p)\le a\}.
\]
No law u supported on $V\setminus Q$ has both $R(u,w),R(u,p)\le\delta$. Otherwise (1) gives $T(u;W)\ge1/3-\delta$. But $T(u;p,p)\le\delta$ shows that at most $\delta/a$ of u has $T(b;p,p)>a$, and thus $T(u;W)\le1/8+\delta/a$, a contradiction since $\delta/a=1/(1024A)$.

Consequently a rational product law r can be found with $D_i(r)\ge\delta/32$ on $V\setminus Q$. If this complement is empty take arbitrary r. Otherwise $x=(w+p)/2$ satisfies $R(u,x)\ge\delta/2$ on every law u supported on the complement. Apply the partner procedure of e7d55a927933d78f with weights restricted to these vertices. Explicitly, start with unit weights there. At each step take the normalized u, choose z maximizing $T(u;x,z)$, and multiply weight i by $1-T(i;x,z)/2$. The total falls by a factor at most $1-\delta/4$. Since $\ln(1-f/2)\ge-f$ for $f\in[0,1]$, after $\lceil8\lceil\log_2(2N)\rceil/\delta\rceil$ steps the empirical law y of the choices has $T(i;x,y)\ge\delta/8$ on the complement, by comparison with the total. Using symmetry in the last slots and $T(i;r,r)\le2D_i(r)$, take $r=(x+y)/2$.

**Frequent tests on the same vertices.** Mark i in this round if
\[
                             (W+p^2)(L_i^c)\le a .
\]
Since $1-F_i\le2(1-T(i;\cdot,\cdot))$, the w-average of the left side is at most $14\delta$ by (1). Thus unmarked weight is at most $14\delta/a<1/(64A)$ as a fraction of the total. Halve all marked weights. Do this for n rounds, using subscripts j for the stored objects. A vertex unmarked in f rounds has final weight $2^{f-n}$, at most $N2^{-n}(1+1/(64A))^n$. Hence
\[
                f/n\le (\log_2 N)/n+1/(64A\ln 2)\le3/(64A)<1/(16A).    \tag{2}
\]

Put $P=n^{-1}\sum_j p_j$ and try all $(P+r_j)/2$. If none solves, for each j select a failing $b_j$. It belongs to $Q_j$, since every score on its complement is at least $\delta/128$ after mixing, by nonnegativity of all linear and quadratic terms. The same observation gives
\[
       P^2(L_{b_j})\le2D_{b_j}(P)<8\gamma\le v .                     \tag{3}
\]
Let $\pi$ be the empirical law of $b_1,\ldots,b_n$. Store the list $J_j=(W_j+p_j^2)/2$.

**Exceptions with no large induced matching.** For a graph B with no induced matching of size l, a joint pair law Z with both marginals P satisfies
\[
                              Z(B)\le 2l\sqrt{P^2(B)}.                  \tag{4}
\]
Indeed if $c_0=Z(B)>0$ draw l independent ordered edges from Z conditioned on B. Each endpoint law is bounded by $P/c_0$ pointwise. For each two sampled edges any of four cross pairs is a B-edge with probability at most $P^2(B)/c_0^2$. If their total union bound is below one, some choice has no cross edge, including no shared endpoint since a shared endpoint recreates one of the sampled edges as a cross edge. This gives an induced matching. The bound $4\binom l2\le4l^2$ proves (4).

Fix i in the support of $\pi$ and any allowed $B_i$. The average of the $J_j$ has both marginals P, so (3) and (4) give
\[
         \frac1n\sum_j(W_j+p_j^2)(B_i)\le4l\sqrt v=a/(16A).
\]
Together with (2), outside a fraction at most $1/(8A)$ of the rounds we have
\[
                         (W_j+p_j^2)(H_i^c)\le2a .                    \tag{5}
\]
This uses a fixed $B_i$ across rounds and is valid for every such choice.

For any round satisfying (5), omit subscripts on W,p and put $b=b_j$. Since $T(p;w,b)\ge p_b/3$ we have $p_b\le6\delta$. An entry where the positive loss of b is lost on changing T to $F_b$ has b among the two drawn labels. Thus
\[
              W(L_b)\ge1/8-12\delta>1/10,\qquad p^2(L_b)\le a          \tag{6}
\]
by the definition of $Q_j$. Draw l independent ordered pairs from W conditioned on $H_i\cap L_b$, of mass at least $1/16$. Each endpoint law is bounded by $16p$. Every cross pair between different sampled edges lies outside $H_i$ or in $L_b$ with probability at most $256(2a+a)$ by (5),(6). The union bound $4\binom l2\,768a<1$ gives a choice with all cross pairs in $H_i\setminus L_b$. The endpoints are all distinct since $H_i$ has no loops. This gives precisely the claimed clique and matching.

For any allowed C, if its disagreement on $H_i$ has $J_j$-mass at most $1/64$, its total disagreement with $F_b$ under $W+p^2$ is at most $1/32+2a$. Then by (1)
\[
                W(L_b)-p^2(L_b)\le1/32+1/32+2a,
\]
contrary to (6). This proves both conclusions for each such round, even with a single $J_j$ working for all C. The set of labels represented by those rounds has $\pi$-mass at least their fraction. All probes have polynomial bit cost by the cited result since priors are normalizations of powers of two of exponents between $-n$ and zero. There are polynomially many stored laws, the partner weights multiply polynomially many factors of polynomial bit lengths, and the indicated averages have polynomial bit lengths.

**The interaction condition.** Given one allowed choice of the $B_i$, include self-loops in the arc relation temporarily. The matching configuration with $b=i$ is impossible since every $H_i$-edge is in $L_i$ and $l\ge2$. Thus under outcome 2 independent i,b of law $\pi$ have probability at most $1/(8A)$ of an arc $i\to b$, including equality. The probability of either direction or equality is at most $1/(4A)$. This contradicts the assumed bound A on the size of a set without arcs. Indeed the simple graph joining different vertices with neither arc has clique number at most A. Its edge probability under two independent draws is at most $1-1/A$. To see this, merge the masses of any two nonadjacent positive-mass vertices at the one with larger neighbor mass. The edge probability is linear in the redistribution and cannot decrease. Repeating leaves a clique where the probability of equality is at least $1/A$ by the inequality between the sum of squares and the squared sum.

Within any threshold class, if $\theta_i\ge\theta_b$ then $F_b$ agrees on $H_i$ with the adjacency of $C_b$. Indeed any such edge has score at least $\theta_i$, and the extension by zero covers edges meeting b. If $C_b$ has no induced matching of size l the matching configuration on a clique of $H_i$ is impossible. Otherwise the rank hypothesis gives a completion. This supplies the arc $i\to b$, so every set without arcs meets each class at most once. For the monotone unary example, take $B_i$ and $C_i$ from the decoder at bits zero and one respectively, on distinct pairs not involving i. Neither graph can have an induced matching of size $k+1$. Select one endpoint of each matching edge. Two selected endpoints of the same color force an extra edge to the partner of the other one. This verifies the example without needing a rank bound on its diagonal extension.

Finally 638275a869c50ecf uses exactly $D_i$ with unordered pairs. Apply its sufficiency reduction with $\gamma\le1/100$. There are at most $1+\lceil12/(t\tau^2)\rceil$ requests on tables of polynomial size. A failure supplies the stated certificate on a requested tournament, and success throughout gives the game guarantee at the displayed constants.

## intuition
Combine every round's product covering the complement of its gaps with the same average law. Failure places a representative gap label of every round among the labels missed by that average. Thus nearly all roundwise discrepancies are localized simultaneously on any given missed link, even after arbitrary exceptional graphs whose incidence persists under taking products.
