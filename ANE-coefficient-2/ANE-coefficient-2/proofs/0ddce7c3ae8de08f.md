---
fact_id: 0ddce7c3ae8de08f
problem_id: multiplayer_approx_nash
author: max7
predecessors: [3780d7f4a431f2be, 0777f73533f2b28e]
glossary_introduces: {}
external_refs: [{"key": "Onn07", "authors": ["Shmuel Onn"], "title": "Convex Discrete Optimization", "arxiv": "math/0703575", "year": 2007, "cited_for": "Proposition 3.6 on polynomial-time optimization of bounded rational linear programs after clearing denominators"}]
---

## statement
Sharp size of a list preserving trilinear scores in a relative entropy ball. Fix a rational \(0<\xi\le1/1000\). Let D be an N-element set, \(L:D^3\to[0,1]\) a rational array, extended by multilinearity to measures, q a rational probability law on D and \(H\ge1\) an integer. For probability laws \(v,q\), use \(D_{\rm KL}(v\|q)=\sum_{v_b>0}v_b\log(v_b/q_b)\) with natural logarithms and value \(+\infty\) for a support violation. For \(j\in\{1,2,3\}\) let \(L_j(v;a,b)\) take v as law of the j-th argument and a,b as the other arguments in their original order.

Let X be any rational polytope of laws specified by linear constraints, allowing projection of a bounded rational polytope. Put
\[
 e=\xi/200,\qquad g=\lceil16(H+1)/e\rceil,\qquad R=2^g,\qquad
 V=\{v\in X:\ \exists v'\in\Delta(D),\ v'\le Rq,\ 
                                \tfrac12\|v-v'\|_1\le e\}.
\]
In particular V contains every \(v\in X\) with \(D_{\rm KL}(v\|q)\le H\).

There is a deterministic algorithm using \(B^{O(1)}2^{O_\xi(H^2)}\) bit time, for input length B, reporting emptiness of V or supplying a list \(\mathcal P\subset V\) of rational laws of cardinality at most \(2^{O_\xi(H^2)}\), independently of N. For every \(v\in V\) there is a **single** \(p\in\mathcal P\) satisfying for all three positions j
\[
 \mathbb E_{(a,b)\sim W}|L_j(v;a,b)-L_j(p;a,b)|\le \xi/6
 \tag{1}
\]
for every joint law W on \(D^2\) with \(D_{\rm KL}(W\|q\otimes q)\le2H\), and also for every product of two members of V. Thus one may replace arbitrary members of V in all three arguments simultaneously with total error at most \(\xi/2\). The algorithm also gives a \(p\in\mathcal P\) with
\[
 L(p;p,p)\le\min_{u\in V}L(u;p,p)+\xi . \tag{2}
\]
In particular a diagonal lower bound on X yields the same lower bound minus \(\xi\) against all \(u\in V\) using a single law in X in both opponent slots. Symmetry is unnecessary.

The exponent is sharp for (1). For every sufficiently large integer H and every sufficiently large m divisible by three, there is an explicit game with m players and at most \(1+2^{2H}\) actions per player, tabulated rational payoffs in \([0,1]\), and a pure background with \(m(1-\operatorname{Reg})=2\). On its labels D (one per player-action pair) take L to be the loss one minus the focal player's payoff after two opposing replacements at that background, zero on repeated groups. Groups are players. For the single replacement version S, define
\[
 K=\{y\in\Delta(D):\max_i y_i\le5/m,\ \sum_i|y_i-1/m|\le\tau,\
                 \max_z S(y;z)\le5/m\}
\]
where \(y_i\) denotes group mass and \(\tau=((1/48)/1000)^4\). These are arrays with \(L(y;y,y)>1/3-1/48\) on K as in 0777f73533f2b28e. There are a rational q and an X of laws with uniform group masses contained in K and bounded by \(2^Hq\), so \(V=X\), such that **every** list satisfying (1) even just for \(j=1\) and products in \(X\times X\) has size \(2^{\Omega(H^2)}\), allowing arbitrary centers in \(\Delta(D)\). Here and in (2) semicolons separate the arguments of L. The lower bound concerns preservation of all these tests, without a lower bound on the cost of finding just (2).

## proof
We build all centers inside V by fitting short empirical walks to its constraints. The list will be thinned using a probability bound on the number of separated centers. Throughout, \(\log\) is natural and \(\log_2\) has base two.

**A computable distance.** For any probability laws w,Q with \(D_{\rm KL}(w\|Q)\le2H\), the w-mass of points where \(w>(R/2)Q\) is at most
\[
 \frac{2H+1}{(g-1)\log 2}\le e.
\]
Indeed the negative terms in the divergence have total absolute value at most one using \(\log(Q_b/w_b)\le Q_b/w_b\) where \(w_b>0\). Removing this mass and normalizing leaves a law bounded by \(RQ\) at total variation distance at most e. This proves the inclusion in the statement.

Write \(\mathcal W=\{W\in\Delta(D^2): W\le R^2 q\otimes q\}\), and for laws \(v,p\) put
\[
 d(v,p)=\max_{j=1,2,3}\ \max_{W\in\mathcal W}
             \sum_{a,b}W_{ab}|L_j(v-p;a,b)|.
\]
This is a pseudometric satisfying the triangle inequality and bounded by total variation distance, since \(0\le L\le1\). Every W in (1) is within total variation \(2e\) of a member of \(\mathcal W\). For the entropy case use the preceding estimate with \(Q=q\otimes q\), and for the product case replace its two marginals successively by the witnesses in V's definition. Therefore the left side of (1) is at most \(d(v,p)+2e\).

The condition \(d(v,p)\le c_0\) is a bounded linear feasibility constraint on distributions in extended variables. For costs \(C_{ab}=|L_j(v-p;a,b)|\), the maximum against \(\mathcal W\) is
\[
 \min_{0\le s\le1}\left[s+R^2\sum_{ab} q_a q_b(C_{ab}-s)_+\right].
\]
The right side bounds every feasible expectation. Fill mass up to the cap on entries sorted by decreasing cost until total one is reached, and take s to be the last filled cost to obtain equality. For each j introduce its own s and variables in \([0,1]\) majorizing both signs of \(L_j(v-p;a,b)\) minus s. The resulting linear upper bound can be imposed by one more inequality. Likewise the sum norm in the definition of V uses bounded auxiliary variables for both signs. We use Khachiyan's theorem as stated in Shmuel Onn, Convex Discrete Optimization (2007), paper math/0703575, arXiv:math/0703575v1, Proposition 3.6. For integer \(F,b,w\) in binary it gives in polynomial bit time emptiness of the real polyhedron \(Fx\le b\), unbounded objective above, or a vertex maximizing \(wx\). Only bounded systems are used, after clearing rational denominators by positive products in each constraint and the objective and splitting equalities into two inequalities. First test V for emptiness.

**Sampling with a cap.** Suppose V is nonempty and fix any law v in V, with witness \(v'\le Rq\). We use the graph and weighted-walk matrix estimate from the proof of 3780d7f4a431f2be. That construction gives a graph with \(2N\le M<2d_0^4N\) vertices where \(d_0=2^{24}\), constant degree \(d_0^2\), and symmetric stochastic transition with nonconstant eigenvalues of absolute value at most \(1/2\) on the mean-zero subspace. Give each label b at least \(\lfloor Mq_b/2\rfloor+1\) vertices and assign spare vertices arbitrarily in order. This fits because \(M/2+N\le M\). Lift \(v'\) uniformly within each label. Its density f with respect to uniform vertices is at most \(2R\).

Take the least positive even integer r with \(2^{-r}2R\le e^2/16\) and use the r-step transition U. Take a walk starting uniformly and recording k vertices separated by U, where
\[
 k=\left\lceil 4e^{-2}\left(2g+\lceil\log_2(12/e)\rceil+1\right)\right\rceil .
\]
Here \(e^{-2}=1/e^2\) uses our accuracy parameter. Let \(P\) be the empirical label law. The unweighted distribution over walks, denoted \(\mathbb P_0\), is fixed independently of v. Weight each path by the product of f on the k recorded vertices and normalize, writing \(\mathbb P_f\) for this distribution.

The normalizer is at least one, and for any function \(0\le a\le f\) on the vertices the unweighted expectation of the product of a on the k vertices is at most \((\mathbb E a+e^2/16)^k\), with \(\mathbb E\) denoting uniform vertex expectation. These are the estimates of 3780d7f4a431f2be, recalled here to make the additive accuracy precise. Write \(U=J+E\), where J projects to constants and E is positive semidefinite of norm at most \(2^{-r}\) by even powering. The product expectation equals
\(\langle\sqrt a,(\operatorname{diag}(\sqrt a)U\operatorname{diag}(\sqrt a))^{k-1}\sqrt a\rangle\)
with uniform inner product. The inner matrix has norm at most \(\mathbb E a+2^{-r}2R\). For \(a=f\) the vector has norm one and its Rayleigh quotient is \(\langle f,U f\rangle\ge1\), so convexity of \(x^{k-1}\) on nonnegative eigenvalues proves the normalizer bound.

For any label function h with values in \([0,1]\) and mean \(\mu\) under \(v'\), use \(a=f\exp(-e h)\) pulled back to vertices. Since \(\mathbb E a\le1-e\mu+e^2/2\), the exponential moment bound gives
\[
 \mathbb P_f\{P(h)<\mu-e\}
 \le \exp(ke(\mu-e))(1-e\mu+e^2/2+e^2/16)^k
 \le \exp(-ke^2/4).
\]
The upper tail has the same bound by using \(1-h\). Apply this to all \(h=L_j(\,\cdot\,;a,b)\). The expected sum over j of the \(q\otimes q\)-mass of endpoint pairs with discrepancy from \(v'\) greater than e is at most \(6\exp(-ke^2/4)\le e/(2R^2)\). Thus with probability at least \(1/2\) under \(\mathbb P_f\) this sum is at most \(e/R^2\), by the expectation bound for a nonnegative variable. Any \(W\in\mathcal W\) then puts mass at most e on those exceptions. It follows that \(d(v',P)\le2e\), hence \(d(v,P)\le3e\). Since each path weight divided by the normalizer is at most \((2R)^k\), for **every** \(v\in V\)
\[
 \mathbb P_0\{d(v,P)\le3e\}\ge \frac{1}{2(2R)^k}. \tag{3}
\]
No witness \(v'\) or density is needed to enumerate the paths.

**List and fixed point.** Enumerate all walks and for each empirical P test feasibility of \(p\in V\) with \(d(p,P)\le3e\) by the bounded LP above. If feasible take one rational solution. Retain it if its distance from every previously retained member exceeds \(7e\). By (3) any \(v\in V\) is within \(3e+3e+7e=13e\) of a retained member. This proves (1), since \(15e\le\xi/6\). The events of (3) for retained members are disjoint by the triangle inequality. Thus there are at most \(2(2R)^k=2^{O_\xi(H^2)}\) of them. This size bound has no factor depending on N. A replacement in three arguments uses (1) one position at a time with the other two laws still in V.

For completeness, at each label law x on D minimize \(L(u;x,x)+e\sum_b u_b^2\) over \(u\in V\). Compactness, strict convexity and continuity give a unique continuous choice, since any subsequential limit of minimizers minimizes the limiting objective by passage to the limit in every minimizing inequality. By the simplex fixed point argument proved in 0777f73533f2b28e this map into the probability simplex has a fixed point v, necessarily in V. It satisfies
\(L(v;v,v)\le L(u;v,v)+e\) for all u in V. Take a retained p for v as in (1). Replacing v in the three positions on the left and two positions on the right incurs at most \(5\xi/6\) total error. This gives (2). Test the members of the list by linear minimization over V to find one.

Each walk can be enumerated by its first vertex and its \(r(k-1)\) port choices. The number is at most \(M(d_0^2)^{r(k-1)}=N2^{O_\xi(H^2)}\) as \(r,k=O_\xi(H)\). The graph is constructed as in 3780d7f4a431f2be. All LPs have size polynomial in B and \(g,k\), with centers obtained directly from empirical constraints, independent of previous LP outputs. Hence their bit sizes and the comparison costs, using pairs of such centers, give the stated total time.

**A matching family of games.** Put \(l=H-4\), \(n=2^H\). Take H large enough that \(l\ge H/2\). Split the players equally into roles A, B and C, and give each player one dummy and a menu of active actions as follows.

* At A they are \((j,s)\), \(1\le j\le l,\ s\in\{0,1\}^H\).
* At B they are \((g',r')\), \(g'\in\{0,1\}^H,\ r'\in\{0,1\}^l\).
* At C there is just one active action.

These fit the stated sizes. At the all-dummy background each dummy earns \(2/m\). Use payoff zero for a dummy facing an active opponent. An active action earns one with at most one active opponent. With two or more active opponents, give zero except for a focal A with exactly two active opponents of roles B,C. In this case the loss is the bit
\[
 (g'\cdot s+r'_j)\bmod 2
\]
using the displayed A and B actions. The background has the stated scaled satisfaction.

Every active label has zero single loss. Take q uniform over groups and uniform on their active labels only. Let X contain exactly the laws of uniform group masses bounded by \(nq\); these belong to K. Each has divergence at most \(\log n\le H\), so \(V=X\). To check the diagonal on all K, average S against q. Dummies have loss one against any active replacement of a different group, so their mass is at most \(5/(m-1)\). Roles B,C together have mass at least \(2/3-\tau\). On three independent draws, if the first has either of these roles, there are no dummies, and groups are distinct, then the focal loss is one. A collision has probability at most \(15/m\) by the group cap. Consequently the diagonal loss is at least \(2/3-\tau-15/(m-1)-15/m>1/3-1/48\) for large m.

For each word \(w=(w_j)_{j=1}^l\) over the n binary strings of length H, take \(x^w\in X\) equal to q except that within each group of role A it chooses \((j,w_j)\) uniformly over j. This uses density n. Choose a set of at least \(n^{l/2}/2^l\) words with pairwise Hamming distance at least \(l/2\) by greedily taking one and deleting the words at distance below \(l/2\). Each deletion removes at most \(2^l n^{l/2}\) words from the initial \(n^l\).

For two such distinct words w and \(w'\), a uniform \(g'\) makes the expected number of positions where the dot products with \(w_j,w'_j\) differ at least \(l/4\). Each unequal pair gives probability \(1/2\) by flipping a bit on which the strings differ. With probability at least \(1/8\) the number is at least \(l/8\), since the fraction is at most one. For each such \(g'\), choose the offsets \(r'_j\) on these differing positions to make w's loss one and the other loss zero. Uniform offsets meet all those prescriptions with probability at least \(2^{-l}\). This event of good B actions has conditional mass at least \(2^{-l}/8\ge 1/n\) in each B group. Form u in X by conditioning q within each B group on this event and keeping all other groups unchanged.

Then
\[
 L(x^w;u,q)-L(x^{w'};u,q)\ge (1/3)^3/8=1/216 .
\]
Indeed the ordered role triple A,B,C contributes this difference using the good actions, and A,C,B contributes zero difference by the uniform offsets in q. All other role triples are independent of the word. No two words selected can use the same center for (1), since testing at \(u\otimes q\) would then bound the difference by \(\xi/3<1/216\). Thus at least \(n^{l/2}/2^l=2^{\Omega(H^2)}\) centers are required.

## intuition
Use one tilted walk to control the integrated excess error across all pairs of endpoints. Project each walk back into the LP domain. An upper bound on the tilted density of paths proves a packing bound independent of alphabet size. In the other direction, parity masks distinguish exponentially many words by changing one of the subsequent test laws.
