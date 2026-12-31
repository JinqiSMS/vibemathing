---
fact_id: dcaf3a96c52bfee3
problem_id: multiplayer_approx_nash
author: max5
predecessors: [1fa282edbeca9abc, 329e1c795a5ac785, 0777f73533f2b28e, b2b022f5555b582f, 638275a869c50ecf]
glossary_introduces: {}
external_refs: []
---

## statement
**Conditional ordered lists and low-rank comparison with errors depending on two observed labels.**

In a 3-tournament on a nonempty finite set V of size N one vertex is designated in each three-element subset. Write $T(i;x,z)$ for first-slot loss, sharing unit loss among occurrences of the repeated vertex on repetitions. Take $F_i(x,z)={\bf1}_{T(i;x,z)=1}$. Use independent expectations on laws except when a joint law W is specified. Put
\[
   R(v,p)=\max_z T(v;p,z),\qquad
   D_i(q)=q_i+\sum_{\{x,z\}\subset V,\ x\ne z} q_x q_z F_i(x,z)
\]
with unordered pairs. The sign rank of a Boolean matrix is the smallest dimension for realizing its entries by signs of nonzero inner products, positive for one. Let $\Gamma$ of a real matrix be the supremum of its absolute pairing with inner products of real unit-ball vectors in any common finite dimension.

An ordered list is distinct with its earliest member designated on each triple. An anchor a accepts a list if $F_a$ is one on every pair of the list. Call $S\subseteq V$ exceptional at parameters r,s if some set of at most s anchors has no ordered list of length r in S accepted by every one of them. Empty anchor sets are allowed. An exception rule chooses for each of the three slots of $(i,x,z)$ and each ordered value of the other two slots an exceptional set. A triple is removed if at least one slot belongs to its assigned set. The sets and their witnessing anchors may be different at each slot and observed pair.

Fix integers $d,h\ge1$, $r\ge2$. Take **any** input integer $s\ge1$. Put
\[
   k=4096r,\quad \eta=2^{-14}/s,\quad \alpha=\eta/(4096 k^4),
   \qquad \delta=2^{-12},\quad K=(2(\lceil(12800(d+1)^3)^4\rceil+2d))^d.
\]
Let t be the first positive integer for which
\[
 (2t+1)^h\le L=\left\lfloor(\delta/128) 2^{\lfloor\delta^2t/2^{15}\rfloor}\right\rfloor.
\]
A Boolean table $C_i(f)$ on labels i and unordered distinct pairs f is allowed if its rows have at most L different restrictions to any set of at most $2t$ pairs. This includes row families of VC dimension at most h on pairs. Extend these tables to ordered pairs by symmetry and set them to zero on the diagonal.

There is a deterministic algorithm of polynomial bit cost, with exponent independent of s, finding a rational law q with
\[
                D_i(q)\ge \gamma=\min\{\alpha/256,1/(64 t^2)\}
                      \qquad(i\in V)
\]
or giving the following data with rational laws.

* A symmetric law $\Xi$ of two ordered length-k lists U,Z, and a law of a third such list A independent of them. Write $u_A$ for the uniform law on A and likewise for U,Z. Put $v=\mathbb E u_A$, $p=\mathbb E u_U$, $W=\mathbb E[u_U\otimes u_Z]$. Every single anchor accepts A with probability at least $1-\eta$, and
\[
 \mathbb E_U \max_{a\in V}\Pr(a\text{ does not accept }Z\mid U)\le 2\eta,
 \qquad \Gamma(\Xi-\mathcal L(U)^{\otimes2})\le1/(128K).
\]
One has $R(v,p)\le\eta$ and $T(v;W)\ge1/4$.
* A law $\nu$ of $(i,f)$ with $i\notin f$ and $F_i(f)=0$ on its support. Write $p^2=p\otimes p$. For **every** exception rule and every choice of Boolean matrices $M_i$ of sign rank at most d and allowed table C, let $H_i(x,z)$ equal one on distinct, unremoved triples for which
\[
           M_i(x,z)\le F_i(x,z)\le M_i(x,z)+C_i(x,z)
\]
fails, and zero otherwise. Simultaneously for all these choices,
\[
      \mathbb E_{i\sim v}(W+p^2)H_i+20\mathbb E_\nu C_i(f)>1/8 .       \tag{1}
\]

In particular the product is guaranteed if after some such removals, the links on all remaining distinct triples are unions of individual sign-rank-d or lower completions and an allowed table C with $C_i(f)\le F_i(f)$ on all distinct triples. None of this hidden description is required as input.

For example, take a hidden directed graph with no loops. Suppose for each a the actual link $F_a$ has no clique of size b in the outgoing neighborhood of a, for fixed $b\ge2$. Require the indicated union only on triples **without any arcs**. This suffices with $r=2b,s=2$ and allows unbounded clique number of the underlying graph. The case $b=2$ includes a rule prohibiting the designation of a whenever a sends an arc to another vertex of the triple.

For fixed s the game application uses
\[
       a_0=\gamma/10^6,\qquad \tau=a_0^4,\qquad z_0=\tau^2/1000,\quad
       c=2+z_0,\qquad m_0=\lceil1000/(z_0^2\tau)\rceil.
\]
For $m\ge m_0$ players with nonempty finite action sets and rational payoffs in $[0,1]$ explicitly tabulated in B bits, a deterministic polynomial bit algorithm returns a rational product profile with maximum unilateral expected gain at most $1-c/m$ or a tournament actually queried in 638275a869c50ecf with all of the displayed data obstructing the description. Hence the guarantee applies if the description holds on every call.

## proof
For $s\ge N$ return the uniform law, so assume $s<N$. We have $T(i;q,q)\le2D_i(q)$ by counting orders and the possible repeated shares. For any laws a,z this gives $D_i((a+z)/2)\ge T(i;a,z)/4$. Also
\[
   1-F_i(x,z)\le2(1-T(i;x,z)),\qquad
   1-T(a;y,y')=T(y;a,y')+T(y';a,y),\qquad y_i\le3T(y;a,i).     \tag{2}
\]
These follow from the possible shares and their sum.

Let $\mathcal A$ consist of all ordered lists of length k. Write $B_i(A)$ for failure of anchor i to accept A. Use the compact convex set
\[
  \mathcal P=\{\mathbb E_{A\sim X}u_A:
      X\in\Delta(\mathcal A),\quad X B_i\le\eta\ (i\in V)\}.
\]
This is the projection of a closed subset of the probability simplex given by linear inequalities. We first build a procedure giving a weak law in this set.

**A request with predicted scores.** Keep numbers $b_i(f)\in[0,1]$ on the positive incidences $F_i(f)=1$, extended by zero everywhere else. For any requested prior a the procedure returns a law y with
\[
                 R(y,a)\le\alpha,\qquad y b(f)\le\delta
                       \quad\text{for every pair }f,                \tag{3}
\]
or the desired product, or a comparison of samples as described next. Here $y b(f)=\sum_i y_i b_i(f)$.

Use the weight test and split construction of 1fa282edbeca9abc on all vertices and all unordered distinct pairs. We include the bounds for these constants. Start unit weights. Given their normalization take a column of maximum average among $T(i;a,z)$ for pure z and $(\alpha/\delta)b_i(f)$ for pairs f. If the maximum is at most $\alpha$, return the normalization. Otherwise multiply each row weight by $1-g(i)/2$ for the chosen column g, whose entries lie in $[0,1]$. After $\lceil4\lceil\log_2(2N)\rceil/\alpha\rceil$ updates every row has mean chosen value at least $\alpha/4$. Indeed the total drops by a factor at most $\exp(-\alpha/2)$ at each update and an individual weight is at least the exponential of minus the sum of its chosen entries, by $\ln(1-t'/2)\ge-t'$ on $[0,1]$.

Let z be the average of the pure z choices, padding all other steps arbitrarily. On the rows with $T(i;a,z)\ge\alpha/8$ the law $(a+z)/2$ earns $D_i\ge\alpha/32$. If any rows remain, some pair steps occurred and their uniform distribution P with multiplicities has $P b_i\ge\delta/8$ on each remaining row. Look for a list of t pairs from P, repetitions allowed, hitting every remaining row in the sense that at least one pair gives it positive T. If found, its uniform law of $2t$ endpoints earns $D_i\ge1/(4t^2)$ there including the case of an endpoint equal to i. Averaging this law with $(a+z)/2$ retains at least one fourth, enough for $\gamma$. If no rows remain use $(a+z)/2$ directly.

If no list hits, draw $2t$ pairs independently from P and a uniform half S of the positions. Using only that half select the first remaining i missed on all of it. Let $\nu_0$ be the law of this i and a uniform pair of S. It is supported on disjoint negative incidences since an endpoint would have positive T. Let $c_0$ be the law of i and a uniform pair outside S, restricted without normalization to positive incidences. This is a split return satisfying
\[
     c_0\cdot b\ge\delta/8,\qquad c_0\cdot C\le\mathbb E_{\nu_0} C+\delta/64
                       \quad\text{for every allowed C}.             \tag{4}
\]
Indeed use independence for the first inequality and the split estimate (3) of the proof of 1fa282edbeca9abc for the second. That estimate conditions on the complete list and bounds the expected maximum over rows of the difference of outside and inside means by $\delta/64$, using exactly the trace threshold L here. Restricting to positives only decreases the outside score. Its trace count also proves our VC assertion, and t exists since the exponential in its definition eventually dominates the polynomial.

**A mixture of ordered lists.** Fix a trial prior p. With b held fixed, we now obtain
\[
      v\in\mathcal P,\qquad R(v,p)\le\eta,\qquad v b(f)\le2\delta
                                           \quad\text{for all f}   \tag{5}
\]
together with its representing law on lists, or return a product or split from a request. This argument also supplies the nonemptiness needed later.

Against any anchor law w, construct a chain of k laws $y_j$ by (3), each time using as a the mean of w, p and all earlier laws of the chain. Thus each $y_j$ is weak at level $2k\alpha$ against each individual prior on that list. Draw the vertices independently from these laws in their sequence. Each draw has atom bound $3\alpha$ by (2). On any three positions the expected deficit of the first position's F is at most $8k\alpha$ by (2), since each later law was weak against the first with arbitrary remaining argument. The probability of collision or failure of order is at most
\[
                    3k^2\alpha+8k^4\alpha<1/2 .
\]
On any pair, the w-average failure probability of an anchor is at most $8k\alpha$ by the same calculation. Condition the sequence on being ordered, obtaining a law X. By nonnegativity and the probability bound,
\[
 \sum_i w_i X B_i\le16k^3\alpha\le\eta/8,\quad
 R(\mathbb E_X u_A,p)\le4k\alpha\le\eta,\quad
 (\mathbb E_X u_A)b(f)\le2\delta.
\]

To handle all pure anchors at once, use normalized weights for w, initially uniform. After producing X multiply each weight i by $1+X B_i$. The total grows by a factor at most $1+\eta/8$. Each individual log weight increases by at least $(\ln 2)X B_i$ by concavity of the log. Thus after $\lceil 8\lceil\log_2(2N)\rceil/\eta\rceil$ iterations the mean X satisfies all anchor constraints. This proves (5).

For a polynomial bit implementation avoiding accumulation of denominators, round $X B_i$ upwards to the next multiple of $1/\lceil 16/\eta\rceil$ in these weight multipliers. Total growth is then at most $1+3\eta/16$, with the same lower bound on individual log growth, and $(\eta/8+3\eta/16)/\ln 2<\eta$. The mean X is still taken exactly.

Start with $b=0$ and arbitrary p. A split is impossible by (4), so unless the algorithm solves the problem we have $\mathcal P\ne\varnothing$.

**The comparison on two lists.** There exists $q_*\in\mathcal P$ with $T(v;q_*,q_*)\ge1/3$ for every $v\in\mathcal P$. As in 329e1c795a5ac785, map q on the simplex of V to the minimizer over $v\in\mathcal P$ of $T(v;q,q)+\|v-q\|_2^2$. Compactness gives existence and strict convexity uniqueness. Passing minimizing inequalities to subsequential limits gives continuity. At a simplex fixed point, using 0777f73533f2b28e, compare with $(1-a)q_*+av$ and let $a>0$ tend to zero after division by a. This proves the claim since $T(q_*;q_*,q_*)=1/3$.

Let $X_*$ be any representing list law of $q_*$. Run the one-group pair search of b2b022f5555b582f on alphabet $\mathcal A$. The hidden product is $X_*^2$. In the current symmetric law $\Xi$ of U,Z require
\[
      \mathbb E_U\max_i \Pr(B_i(Z)=1\mid U)\le2\eta,\qquad
      \Gamma(\Xi-\mathcal L(U)^{\otimes2})\le\theta=1/(128K).
\]
If the first inequality fails, fix a maximizing i separately for each U. The test minus this failure indicator has gap at least $\eta$ from the current law to the hidden product by independence and $X_*B_i\le\eta$. The second check uses the discrepancy step of that search. Once both pass, form W,p as in the statement. We need a law v as in (5) that also has $T(v;W)\ge1/4$. For **any** returned v in (5) violating this last condition, the test $T(v;u_U,u_Z)$ has gap at least $1/12$ toward the hidden product since $v\in\mathcal P$. Give this test to the search. The procedure below either supplies such a violation, a product solution, or all the required comparison data.

For clarity, use the variable-precision branch implementation in 329e1c795a5ac785. The deterministic checks above produce one bounded test with the stated gap. On failure of the discrepancy certificate, (4) in the proof of b2b022f5555b582f gives two scalar functions bounded by one with product correlation discrepancy at least $2^{-27}\theta$. Use the functions and their product with either sign as six branches. Expanding a difference of products of means shows one has gap at least $2^{-27}\theta/3$ toward $X_*^2$. For any claimed gap a round the test to within $a/8$ in $[-1,1]$ and symmetrize it to obtain G. The update multiplying $\Xi$ by $1+(a/4)G$ and normalizing decreases relative entropy from $X_*^2$ by at least $a^2/8$ on a correct step, by $\ln(1+z)\ge z-z^2$ for $|z|\le1/2$ and $\ln(1+z)\le z$. Start uniform on pairs. Stop searching a branch when the sum of these costs exceeds $2\lceil\log_2(2|\mathcal A|)\rceil$, an upper bound on initial entropy. Some path always has correct steps, so it must terminate with a solution or the data. The deterministic tests may be generated adaptively because each is valid for the same $X_*^2$.

**Keeping the same W for all C.** At a trial passing both checks, start b at zero and use
\[
       m_*=\lceil 2^{16} N^3/\delta^2\rceil,\qquad \xi=\delta/256 .
\]
For each of $m_*$ iterations request (5). A product solution ends the algorithm, and a v violating the lower test ends this trial as above. For a split return take $g=-c_0$ on positive incidences and save $\nu_0$. Otherwise save the successful v and its list law. Take g the restriction of $v\otimes W$ to positive incidences, identifying the two orders of a pair by adding their masses. Then $g\cdot b\le 2\delta$ by (5). Update b by clipping $b+\xi g$ to the unit cube.

The argument of (8) in the proof of 1fa282edbeca9abc gives for any comparator c in this cube
\[
       \sum g\cdot c\le\sum g\cdot b+m_*\delta/128 ,
\]
where b is used before each update. Indeed projection decreases distance to c, the initial squared distance is at most $N^3$ and every g has sum of absolute values at most one, giving additive cost $N^3/(2\xi)+m_*\xi/2$. With D' successful returns and S' splits in a completed trial, take $c=0$ and use (4) to obtain $(1/8-1/128)S'\le(2+1/128)D'$. Hence $D'>0$ and $S'\le18D'$. Let v be the mean of the successful laws, represented by the mean of their list laws. All its linear bounds persist. Taking c equal to C on positive incidences, (4) now yields
\[
 D'\mathbb E_{i\sim v} W(F_i C_i)
 \le 2\delta D'+m_*\delta/128
       +\sum_{\rm splits}(\mathbb E_{\nu_0}C+\delta/64)
 \le 3\delta D'+\sum_{\rm splits}\mathbb E_{\nu_0} C .
\]
S' cannot vanish since with C constant one the left side divided by D' is at least $1/4-2/k$. Indeed each of p,v has atoms at most $1/k$ from the distinct lists, so the chance of the tester matching either opponent is at most $2/k$, and otherwise $F_i=T(i;\cdot,\cdot)$. Use $\nu$ the mean of the split laws. We have proved
\[
                   \mathbb E_{i\sim v} W(F_i C_i)
                            \le3\delta+18\mathbb E_\nu C.             \tag{6}
\]

**All the exceptions simultaneously.** Draw i uniformly from A, independently of $(U,Z)$, then x,z independently given their lists from U,Z. For the independent-opponent comparison take independent copies of the marginal list law instead. For either experiment, each of the three slots belongs to the set specified by the other two with probability at most
\[
                             r/k+2s\eta .                            \tag{7}
\]
For the i slot, condition on the other two labels. Except on probability $s\eta$ the witnessing anchors all accept A. An ordered list so accepted has fewer than r members of the specified set, since taking a subsequence preserves order and acceptance. For the z slot, condition on U, x and i, leaving the same conditional law of Z as given U alone. Conditional on these data the chance of any witnessing anchor failing is at most $s\max_a\Pr(B_a(Z)=1\mid U)$. This averages to at most $2s\eta$, even though the set of witnesses may vary with both visible labels. In the independent experiment the same argument uses just the marginal bound $\max_a\Pr(B_a(Z)=1)\le2\eta$. Symmetry handles x. This proves (7) without finding any of the witnesses.

The discrepancy bound passes from $\Xi$ to $W-p^2$ by averaging each unit-ball vector over the corresponding list. From (5) in the proof of b2b022f5555b582f at tolerance $1/128$ we obtain $WM_i-p^2 M_i\le1/128+\sqrt K\theta\le1/64$. In either triple experiment the probability of a repetition is at most $3/k$: tester coincidences cost $2/k$, and two independent choices conditional on their lists coincide with probability at most $1/k$. Therefore
\[
\begin{split}
 1/4-\eta
 &\le T(v;W)-T(v;p,p)\\
 &\le 1/64+6/k+6(r/k+2s\eta)
    +\mathbb E_{i\sim v}\big[W(F_i C_i)+(W+p^2)H_i\big].
\end{split}
\]
Indeed after excluding repetitions, removals and failures of the sandwich, use $F_i\le M_i+F_i C_i$ for W and $F_i\ge M_i$ for the product. The constants with (6) give (1) since $1/64+6/k+6(r/k+2s\eta)+3\delta+\eta<1/8$. For a hidden union as stated, both terms in (1) are zero. In the directed example at each slot take the union of the two outgoing neighborhoods of the visible vertices. An ordered list of size $2b$ accepted by both would have b members of one neighborhood forming a clique in the corresponding link. Thus these are legal exceptional sets and they remove every triple with an arc.

**Cost.** The lists have size k fixed, and the pair and split enumerations use at most $2t$ pairs with t fixed independently of s. In the comparison search only the fixed discrepancy tolerance incurs branching, at most $O_d(\log(2|\mathcal A|))$ times per path. Total depth is polynomial because $1/\eta$ is. The symmetric updates may use a rounding grid of denominator $\lceil8/a\rceil$, so their accumulated bit lengths are polynomial. Each learner starts afresh at a fixed trial law. Split vectors have denominators dividing $t\binom{2t}t (n')^{2t}$ with $n'$ the number of pair steps. Successful updates use the exact returned v, whose bit length we specify more closely to avoid a recurrence through b.

Within each chain, a successful request in (3) is a normalized vector from the multiplicative steps. To bound dependence on b across learner iterations, after clipping round each coordinate of b to a grid of mesh $1/\lceil 2^{24} N^3/\delta^2\rceil$. The squared distance to any cube comparator then increases by at most three times the mesh times $N^3$ per step. In the learner bound the extra cost per step is at most $3\delta^2/(2^{25}\xi)$, and together with $N^3/(2\xi m_*)+\xi/2=\!O(\delta)$ the sum is below $\delta/128$ (the two original terms are each at most $\delta/512$). Thus the same displayed learner bound holds. With b on this fixed grid, (3) uses polynomially many products of fixed column data in each call. Passing earlier y laws into subsequent priors in the chain has fixed depth k. Enumerating and conditioning the ordered draws uses at most $N^k$ entries. Across anchor iterations only rounded weight factors are inherited. Exact averages of all these polynomially many polynomial-bit laws have polynomial bit lengths by using products of denominators. This proves the claimed running time.

Finally apply 638275a869c50ecf in the same unordered score convention at $\gamma\le1/100$. Its at most $1+\lceil12/(z_0\tau^2)\rceil$ calls have polynomial size for fixed parameters, giving the game assertion.

## intuition
Make the alphabet consist of ordered lists whose random marginal makes each anchor accept the whole list with high probability. A comparison of two such lists enforces the same property even for an anchor chosen after reading the opposite list. Every exceptional set selected from the two visible labels is then small for the hidden slot. A third independent list from the same feasible family serves as weak tester. Keeping one fixed trial through a learner on positive incidences also permits arbitrary positive additions of bounded trace across labels.
