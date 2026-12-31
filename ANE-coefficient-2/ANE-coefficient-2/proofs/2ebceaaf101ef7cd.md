---
fact_id: 2ebceaaf101ef7cd
problem_id: multiplayer_approx_nash
author: max7
predecessors: [0ddce7c3ae8de08f, eb4190f36f701e4a]
glossary_introduces: {}
external_refs: [{"key": "Onn07", "authors": ["Shmuel Onn"], "title": "Convex Discrete Optimization", "arxiv": "math/0703575", "year": 2007, "cited_for": "Proposition 3.6 on polynomial-time optimization of bounded rational linear programs after clearing denominators"}]
---

## statement
A common dense induced graph of winning pairs for any prescribed anchors, or a tournament solution. Let V be a nonempty set of n vertices of an explicit 3-tournament with a designated loser in every three-element subset. Let \(T(i;j,k)\) indicate that i loses on distinct vertices, use loss \(1/2\) on each repeated occurrence and zero on the singleton when exactly two coincide, and \(1/3\) on each occurrence when all coincide. Use independent multilinear evaluations. A pair of distinct vertices is the winning pair of a triple of distinct vertices if the other vertex is its loser.

Fix any integer \(C\ge1\) and take as inputs a rational \(0<\eta\le2^{-28}\), a rational law q on V, and a set \(A\subseteq V\) of size \(1\le s\le 1/(2^{18}\eta)\), with any designated pair \(\{a,b\}\subseteq A\) if \(s\ge2\). Define
\[
 X=\lceil\log_2(2n)\rceil,\quad h=1024 C\lceil\sqrt X\rceil,\quad
 B_0=\lfloor 1/(1024\eta)\rfloor,\quad M=2^{h B_0},\qquad
 w=\tfrac12(q+\mathrm{Unif}(A)).
\]
On \(V\setminus A\) let G be the graph of pairs which win against **every** member of A. There is a deterministic algorithm in polynomial bit time in the inputs for fixed C, with no polynomial dependence on \(1/\eta\) required, giving one of the following.

* A rational law p on V with \(T(i;p,p)\ge\eta\) for all \(i\in V\).
* One has \(M\le n\), and the algorithm gives an explicit subset \(U\subseteq V\setminus A\) of \(M/4\) vertices. For its uniform law u,
\[
 \max_{z\in V} T(u;w,z)\le1024\eta,\qquad
 \max_{z\in U} T(z;w,u)\le1024\eta,\qquad
 \min_{z\in U} \deg_{G[U]}(z)\ge(1-8192s\eta)|U| .
\]
In addition \(G[U]\) contains a supplied complete bipartite subgraph with disjoint sides of sizes at least
\[
 \left\lfloor\frac{h B_0}{2^{20}s\eta}\right\rfloor
 \quad\text{and}\quad \lfloor\sqrt M\rfloor .
\]
For every further law v on V satisfying \(\max_z T(v;w,z)\le1024\eta\), a pair sampled independently from u and v is an edge of G with probability at least \(1-8192s\eta\). When \(s\ge2\), every edge of \(G[U]\) also belongs to **every** family of pairs containing \(\{a,b\}\) and closed under passing from a pair to the winning pair upon adding any third distinct vertex.

In particular at any fixed such \(\eta\), a polynomial-time solution follows if any single vertex has a losing link graph (pairs beating that vertex) with no such dense induced subgraph or no such complete bipartite subgraph at \(s=1\), or if the same exclusion holds at \(s=2\) in any nonempty closed pair family. No link or family need be given. A solution at fixed positive threshold on unrestricted 3-tournaments suffices for the multiplayer game goal by eb4190f36f701e4a.

## proof
We first show how to dispose of any set of fewer than M vertices by a product law. Although M can be very large in terms of the binary length of the accuracy parameter, the algorithm will never enumerate M objects when \(M>n\).

**Small sets.** Given nonempty \(S\subseteq V\) with \(|S|\le M\), put
\[
 b'=\max(1,\lceil\log_2 |S|/h\rceil)\le B_0 .
\]
Initialize unit weights on S. In each of \(b'\) rounds normalize to a current prior r and use 0ddce7c3ae8de08f on the tournament restricted to S, with full simplex as its input polytope, prior r, entropy parameter \(4h\), and accuracy \(1/1000\). Its clipped domain contains r and every law y dominated by \(2^{4h}r\), since \(D_{\rm KL}(y\|r)\le4h\log 2\). The sum of losses of the three occurrences in each triple is one, hence \(T(x;x,x)=1/3\) for every law x. The approximate fixed point in (2) of that fact supplies a rational \(p_j\) in round j with \(T(y;p_j,p_j)\ge1/3-1/1000\) for all the indicated y. The set \(F_j=\{i\in S:T(i;p_j,p_j)<1/4\}\) therefore has \(r(F_j)<2^{-4h}\), since otherwise r conditioned on it would be such a y.

Multiply weights on \(F_j\) by \(2^{3h}\). Total weight increases by at most a factor \(1+2^{-h}\le2\) per round, so each vertex belongs to at most \((\log_2 |S|+b')/(3h)\le b'/2\) exceptional sets. With \(p_S=(1/b')\sum_j p_j\), keeping only matching indices gives
\[
 T(i;p_S,p_S)\ge1/(8b')\ge128\eta \qquad(i\in S). \tag{1}
\]
This is polynomial time for fixed C since \(h^2=O_C(X)\), \(b'\le X+1\) and the weights are powers of two with polynomially many bits. We can compare the integer \(h B_0\) to \(\log_2 n\) by bit lengths. If \(n\le M\), use (1) with \(S=V\) and exit. Henceforth \(M<n\), so \(hB_0\le X\) and \(1/\eta<1024(B_0+1)\le2048 B_0\le2\sqrt X\). Also \(M\ge2^{1024\sqrt X}\ge X^5\) by \(\log_2 X\le2\sqrt X\). In this branch \(X\ge10^6\), since \(1024\sqrt X\le X\).

**Producing a law with small atoms.** Use the polytope \(\mathcal D=\{y\in\Delta(V): y_i\le1/M\}\). Test whether there is \(y\in\mathcal D\) with
\[
 T(y;w,z)\le16\eta\qquad(z\in V). \tag{2}
\]
All feasibility and optimization here use bounded rational LPs. Khachiyan's theorem as stated in Shmuel Onn, Convex Discrete Optimization, paper math/0703575, arXiv:math/0703575v1, 2007, Proposition 3.6 provides, on integer \(F,b',w'\) in binary, a polynomial bit time algorithm reporting emptiness of the real polyhedron \(Fx\le b'\), unbounded objective above, or a vertex maximizing \(w'x\). We use the bounded case by clearing denominators in each constraint and the objective by positive products and encoding equalities in both directions.

In the infeasible case there is a law r with \(T(y;w,r)>16\eta\) for every \(y\in\mathcal D\). For completeness, the compact convex set of vectors \((T(y;w,z))_z\) misses the closed box of vectors with all entries at most \(16\eta\), allowing entries unbounded below. Choose a vector v in the compact set minimizing squared distance to the box. Its nearest point b in the box is found by lowering just the excesses. The vector \(v-b\) is nonnegative and nonzero. It has scalar product with each point of the compact set at least its scalar product with v, by the one-sided derivative of squared distance to b on each segment from v. Its product with v strictly exceeds its product with b, which equals \(16\eta\sum_i(v_i-b_i)\). Normalizing \(v-b\) thus gives the claim.

To find r, the minimum of \(T(y;w,r)\) over \(\mathcal D\) is the mean of the M smallest \(l_i=T(i;w,r)\), by filling the smallest entries first up to \(1/M\). It is
\[
 \max_{0\le b\le1}\left[b-\frac1M\sum_i(b-l_i)_+\right].
\]
Indeed each expression is a lower bound on the mean and taking b at the M-th smallest value attains equality. Maximize this expression jointly in r and b using LP variables in \([0,1]\) majorizing \(b-l_i\) and zero. For the optimizer \(S=\{i:T(i;w,r)\le16\eta\}\) has size below M. Apply (1) to this S, using arbitrary \(p_S\) if empty. Set \(p=(w+r+2p_S)/4\). Off S the cross terms of w and r give more than \(16\eta/8\), and on S the \(p_S\) terms give at least \(128\eta/4\). This yields the first outcome.

**Uniform rounding and the common link.** Now let y be feasible in (2). The set
\[
 D_1=\{z:T(z;w,y)\le64\eta\}
\]
has y-mass at least \(3/4\) by averaging. No member of A belongs to it, since for \(z\in A\),
\(T(z;w,y)\ge T(z;z,y)/(2s)\ge 1/(6s)>64\eta\).
For \(s\ge2\) delete from \(D_1\) all x with \(T(x;a,b)=1\) for the chosen pair. This costs at most \(32s\eta\) in y-mass, because \(T(y;w,b)\le16\eta\) and \(w(a)\ge1/(2s)\). Denote the remaining set by \(D_2\), taking it equal to \(D_1\) when \(s=1\). We have \(y(D_2)\ge0.74\).

Independently include each i of \(D_2\) in a temporary list with probability \(My_i/2\le1/2\), writing \(Z_i\) for its inclusion indicator. We control the following at most \(2n\) functions f with values in \([0,1]\),
\[
 i\mapsto T(i;w,z)\quad(z\in V),\qquad
 i\mapsto T(z;w,i)\quad(z\in D_2).
\]
For all of them the expected sum \(\sum_{i\in D_2} Z_i f(i)\) is at most \(32\eta M\) by (2) and the membership condition of \(D_1\). Use the rational nonnegative function of the decisions
\[
 2^{M/4-\sum_i Z_i}
  +\sum_f 2^{-\lceil128\eta M\rceil}\prod_i (1+Z_i f(i)).
 \tag{3}
\]
The expectation of the first term is at most
\(\exp((\log 2)M/4-0.74M/4)\le\exp(-M/100)\)
by independence and \(1-x\le\exp(-x)\). Each term in the sum has expectation at most
\(\exp(32\eta M-128(\log 2)\eta M)\le\exp(-50\eta M)\)
using \(1+x\le\exp x\). Thus the total expectation is below one by \(M\ge X^5,\ 1/\eta\le2\sqrt X,\ n\le 2^X\) in this branch. Fix each binary decision in turn to give a conditional expectation no larger than the current one, by computing these expectations through the independent products in (3), using only positive-probability choices. The resulting set has size at least \(M/4\). Since \(1+x\ge2^x\) on \([0,1]\) by the exponential chord bound, each realized sum of f is below \(\lceil128\eta M\rceil\). Trim to any \(M/4\) members to give U. Nonnegativity and \(4\lceil128\eta M\rceil/M\le1024\eta\) show that its uniform law u satisfies both asserted score bounds.

For any \(x,z\in V\) we have
\[
 \mathbf1_{\{\{x,z\}\text{ is not an edge of }G\}}
 \le 4s(1-T(w;x,z))
 =4s\big(T(x;w,z)+T(z;w,x)\big).
 \tag{4}
\]
A repeated pair is counted as a nonedge here. If it is not an edge, there is at least one anchor \(c\in A\) with \(T(c;x,z)\le1/2\), including the cases with repeated labels. Since \(w(c)\ge1/(2s)\), this proves the inequality, and the equality uses the cyclic sum. For fixed \(z\in U\), averaging x with law u gives the claimed minimum degree. For any further v as stated, the same conclusion in probability follows by averaging x with law u and z with v. For the additional closed-family claim, every \(x\in U\) is outside A and was not deleted, so the winning pair after adding x to \(\{a,b\}\) includes x. Thus a closed family containing that pair of anchors contains \(\{c,x\}\) for one of \(c=a,b\). For any edge \(\{x,z\}\) in \(G[U]\), adding z to \(\{c,x\}\) makes \(\{x,z\}\) the winner. This proves membership in every such closed family.

**Bipartite subgraph.** Write \(\Delta=8192s\eta\le1/32\) and \(l=\lfloor h B_0/(2^{20}s\eta)\rfloor\). Beginning with the whole U as the right side, successively select l distinct left vertices of U, each time retaining on the right just its neighbors. At a given step each right vertex is missing at most \(\Delta|U|\) neighbors, counting itself. Fewer than half of U have been selected, since \(l\le X\cdot 2\sqrt X\le M/8\). Averaging the missing counts over the still available left vertices gives a choice removing at most a \(2\Delta\) fraction of the current right side. The sides remain disjoint because a vertex is not its own neighbor. The final size of the right side is at least
\[
 (M/4)(1-2\Delta)^l\ge (M/4)2^{-6\Delta l}\ge \sqrt M .
\]
Here \(\log_2(1-2\Delta)\ge-6\Delta\) follows by differentiation on \([0,1/32]\), and \(6\Delta l\le (6/128)\log_2 M\).

All inputs to the LPs and the weights of the small-set procedures have polynomial bit sizes. In the rounding branch \(M<n\), products and sums of the rational factors in (3) have polynomial bit length by products of denominators, and the greedy construction uses explicit graphs. Thus the time is polynomial in the input lengths for fixed C. For the last assertion try each singleton or each pair as A with q uniform. In the singleton case a link with the stated exclusion forces the first outcome. In the pair case any pair of the indicated closed family forces the first outcome by the containment just proved. The constant-threshold consequence for unrestricted tournaments is the assertion of eb4190f36f701e4a.

## intuition
Use a capped LP against the fixed anchor. Its infeasibility localizes all unsolved rows to one small set where entropy-bounded test laws can be boosted. Otherwise round a spread weak law to a uniform subset, controlling both directions of the anchored loss and simultaneously forcing dense common winning pairs.
