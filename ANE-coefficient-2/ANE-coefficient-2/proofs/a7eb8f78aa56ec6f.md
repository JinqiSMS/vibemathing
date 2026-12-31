---
fact_id: a7eb8f78aa56ec6f
problem_id: multiplayer_approx_nash
author: max5
predecessors: [b2b022f5555b582f, e7d55a927933d78f, 0777f73533f2b28e, 638275a869c50ecf]
glossary_introduces: {}
external_refs: []
---

## statement
**Fractional covers by neighborhoods, low sign rank away from exceptional triples, and a common weak discrepancy witness.**

A tournament on a nonempty finite set V designates one vertex per three-element subset. Write $T(b;x,z)$ for first-slot designation, splitting one unit equally among the occurrences of the repeated label on repetitions. Average independently on laws except when a joint law W of the last two slots is specified. Write
\[
 F_b(x,z)={\bf1}_{T(b;x,z)=1},\quad R(y,p)=\max_{z\in V}T(y;p,z),\quad
 D_b(q)=q_b+\sum_{\{x,z\}\subset V,\ x\ne z}q_xq_z F_b(x,z)
\]
with unordered pairs. The sign rank of a Boolean matrix is the least dimension giving it by signs of nonzero real inner products with positive for one. For a real matrix D let $\Gamma(D)$ be the supremum of the absolute pairing with matrices of inner products of real unit-ball vectors in a common finite-dimensional space.

Fix integers $r,d,s\ge1$. Set $a_0=1$ and for $0\le j<r$ set
\[
 k_j=a_j^3/1024,\quad \beta_j=k_j^2/(1024s),\quad a_{j+1}=\beta_j/8,
 \quad \gamma=\beta_{r-1}/(128r^2).
\]
Here $\gamma$ is taken after the recursion. Give a rational prior w on V and a full rooted tree with levels $0,\ldots,r-1$. The root has set V. At each node with set S give a simple graph E on S, empty at the last level. Every node at level $j<r-1$, including one with empty S or E, has exactly one child indexed by each $x\in V$, carrying set $N_E(x)$, taken empty for $x\notin S$. All leaves are at level $r-1$. Different nodes can have the same set. Both the tree and w may be prescribed by a polynomial bit procedure from the tournament.

Put $E_w=\{(x,z):T(w;x,z)\ge1-1/(4s)\}$. At a node $(S,E)$ and $b\in S$, let $U_b$ consist of the pairs in $E_w\cap S^2$ such that $b,x,z$ are distinct and **none** of their three pairs is in E.

A deterministic polynomial bit algorithm for these fixed parameters finds a rational law q with $D_b(q)\ge\gamma$ throughout V or gives the following data.

* One node $(S,E)$ at level j, a symmetric joint pair law W on V with marginal p, and a law y supported in S on at least $s/k_j$ distinct labels. These laws are rational. Write $k=k_j$, $\beta=\beta_j$, $L=\lceil(100(d+1)^3/k)^4\rceil$, $K=(2(L+2d))^d$, $\theta=\min(\beta,k/K)$, $p^2=p\otimes p$. Then
\[
 R(p,w)\le2\beta,\qquad R(y,p),R(y,w)\le\beta/(32k),\qquad
 \Gamma(W-p^2)\le\theta,\qquad (W+p^2)(E_w^c)\le28s\beta.
\]
* For **each** $b\in\operatorname{supp}y$,
\[
 W(U_b\cap\{F_b=1\})\ge64k,\qquad T(b;p,p)\le k,
 \qquad (W+p^2)\{(x,z)\in U_b:C(x,z)\ne F_b(x,z)\}> 32k
\]
for **every** Boolean matrix C on V of sign rank at most d.

Thus the algorithm succeeds if each indicated link has a sign-rank-d or lower completion on $U_b$ at each node. For w uniform on up to s prescribed distinct vertices, $E_w$ tests designation of all of them against the same pair. One may also use the stronger hypothesis of a completion on all distinct E-free triples at each node, without any anchor restriction.

In particular a single supplied graph of clique number at most r allows arbitrary behavior on triples meeting one of its edges, requiring these last completions only on triples avoiding its edges. **No graph need be supplied** in the following model. Fix a nonnegative integer h. With $r=3h+2$ it suffices that outside some hidden set of pairs each occurring positively in at most h links, each link agrees with its own arbitrary sign-rank-d or lower matrix. Agreement is required only on distinct triples with none of their pairs in the hidden set. For $h=0$ this includes arbitrary hidden graphs G with
\[
              F_b(x,z)={\bf1}_{\{x,z\}\in G} C_b(x,z)
\]
on distinct triples and such individual sign-rank masks $C_b$.

**Game application.** Use any fixed tree and prior procedures as above, for example the one for h with w uniform on V. Set
\[
     u=\gamma/10^6,\quad \tau=u^4,\quad t=\tau^2/1000,\quad
     c=2+t,\qquad m_0=\lceil1000/(t^2\tau)\rceil .
\]
For $m\ge m_0$ players with nonempty finite action sets and rational payoffs in $[0,1]$ explicitly listed in B bits, a deterministic algorithm polynomial in B gives either a rational product strategy profile with maximum unilateral expected gain at most $1-c/m$ or a tournament actually requested in 638275a869c50ecf with the displayed discrepancy witness. In particular the guarantee holds under the sufficient hypotheses at all such calls.

## proof
For any law q we have $T(b;q,q)\le 2D_b(q)$ by counting both orders of distinct pairs and charging repetitions with nonzero loss to the two chances to draw b. Also
\[
       T(w;p,p)=1-2T(p;w,p),\qquad T(v;u,z)\ge v_z/3
\]
for laws w,p,v,u and a pure z, by the sum of the three shares and the rule when the first and third slots coincide.

**One stage.** At level j we have a nonempty set B of still required vertices and a probability distribution $\mu$ over the nodes of this level such that
\[
                \Pr_\mu(i\in S)\ge a_j\qquad (i\in B).
\]
Start with $B=V$ and the root. Expectations over nodes always retain their graphs. Abbreviate $a=a_j,k=k_j,\beta=\beta_j$. Use subprobabilities on taking restrictions, without normalizing. Put
\[
 c_f(i)=\mathbb E_{(S,E)\sim\mu}{\bf1}_{i\in N_E(f(S,E))},
 \qquad \Psi(q)=\max_f q\cdot c_f
             =\mathbb E_\mu \max_{x\in V}q(N_E(x)).
\]
Here f chooses one vertex for each node (distinguishing duplicate nodes). The maximization is separate at every node. On laws q supported on B use the compact convex set
\[
          \mathcal P=\{q:\Psi(q)\le\beta,\ R(q,w)\le\beta\}.
\]

Define the payoff $A_i(x,z)$ as $T(i;x,z)$ multiplied by the probability under $\mu$ that $i,x,z$ are all in S and no pair of those three entries forms an edge of E. This test permits repetitions. For any $q\in\mathcal P$,
\[
       A(q;q,q):=\sum_i q_i A_i(q,q)
           \ge \tfrac13\mathbb E_\mu q(S)^3-3\Psi(q)
           \ge a^3/3-3\beta>256k.                                      \tag{1}
\]
Indeed before removing the E-touched triples, symmetry of three independent samples and the sum of the slot losses give exactly the first term. For any specified pair of slots, the probability of an E-edge at a given node is $\sum_{i\in S}q_i q(N_E(i))\le\max_x q(N_E(x))$. The cubic bound follows by convexity and $\mathbb E_\mu q(S)\ge a$.

If $\mathcal P$ is nonempty, there exists $X\in\mathcal P$ with
\[
              A(v;X,X)\ge256k\qquad (v\in\mathcal P).                 \tag{2}
\]
Use the fixed point argument of e7d55a927933d78f, based on the continuous simplex fixed point result in 0777f73533f2b28e. Map a law u on B to the minimizer of $A(v;u,u)+\|v-u\|_2^2$ over $v\in\mathcal P$. Compactness gives existence and strict convexity uniqueness. Every limit of a convergent subsequence of minimizers as inputs tend to u obeys the minimizing inequalities for u by continuity, giving continuity of the map by compactness. At a fixed point X, comparison with $(1-t)X+tv$ for $0<t\le1$, division by t and passage to zero give $A(v;X,X)\ge A(X;X,X)$. Apply (1).

**A cap and weak-response test.** Given any trial p on V, start unit weights on B. At each step, form their normalization v and check
\[
                    \Psi(v), R(v;w), R(v;p)\le\beta,                    \tag{3}
\]
where $R(v;u)$ denotes $R(v,u)$. If so return v. Otherwise choose a column $g(i)$ with $v\cdot g>\beta$ among $c_f(i),T(i;w,z),T(i;p,z)$, and multiply weight i by $1-g(i)/2$. If no v returns after $n=\lceil4\lceil\log_2(2|V|)\rceil/\beta\rceil$ updates, for every $i\in B$ the mean column is at least $\beta/4$. Indeed total weight is at most $|V|\exp(-n\beta/2)$ and weight i is at least $\exp(-\sum g(i))$ by $\ln(1-x/2)\ge-x$ for $0\le x\le1$.

Record a choice f and a vertex z at every update, filling unused choices arbitrarily. Write $\bar c$ for the mean of the n columns $c_f$ and u for the empirical law of z. Nonnegativity gives
\[
             \bar c(i)+T(i;w,u)+T(i;p,u)\ge\beta/4\quad(i\in B).
\]
The stage then ends with the law $q_j=(p+w+u)/3$. On each i with $\bar c(i)<\beta/8$ the two cross terms and their reversals give $T(i;q_j,q_j)\ge\beta/36$, hence $D_i(q_j)\ge\beta/72$. Keep as the next B just those i in the current B with $\bar c(i)\ge\beta/8$. To obtain the next distribution of nodes choose a current node by $\mu$, an update uniformly, and go to the child chosen by that update's f at the node. The probability of containing each retained i is exactly $\bar c(i)\ge a_{j+1}$. At the last level $\bar c=0$ so no further level is needed.

**Obtaining the comparisons.** First run this test with $p=w$. If it ends the stage use that result. Otherwise $\mathcal P$ is nonempty, so (2) holds. Use the search of b2b022f5555b582f with two letters in B, one group, $M=1$, tolerance $\theta$ in the statement. Consider the following lower targets at an independent law X:
\[
 \begin{split}
  1-X\cdot c_f&\ge1-\beta \quad(\text{all } f),\\
  1-T(X;w,z)&\ge1-\beta \quad(z\in V),\qquad T(w;X,X)\ge1-2\beta,\\
  A(v;X,X)&\ge256k .
 \end{split}                                                       \tag{4}
\]
In the last line take as v all laws in $\mathcal P$ obtainable from unit weights by at most n updates of (3) in which the two types using w,p as arguments can use **any rational trial p**. We explain below how to use a finite family instead. All targets hold for the X of (2), using its membership in $\mathcal P$ for the first two lines. Unary tests use one slot.

Here are the implementation details for the last line and early termination. The proof of the search principle in b2b022f5555b582f uses a violated test at the current law W for one update or branches on a vector discrepancy, tracking the relative entropy of $X^2$ from W on at least one branch. It rounds every test to a fixed mesh for updates, and its one-group two-letter run has constant branching and depth $O_\theta(\log(2|V|))$. Use separation of the first line by the maximizing f. Check the second line by enumeration. When these pass to tolerance and the discrepancy check certifies $\Gamma(W-p^2)\le\theta$ for the marginal p, run (3) on this p. If (3) ends the stage use that result. If (3) gives v with $A(v;W)<256k-\theta$ return this violated test to the search. Otherwise use W and v below. This procedure requires just the last test actually returned by (3) at any node. Equivalently the last line of (4) can use the finite family of all v so generated for p from any possible W in the bounded search tree with the fixed update mesh. There are finitely many rounded tests on a finite alphabet and a finite depth. No exhaustive listing is used. The entropy decrease along a suitable branch in the cited proof needs only that each test returned is violated and valid at $X^2$, and the discrepancy branches are unchanged. Hence unless the stage ended, W and v as stated are reached. We extend laws on B by zero outside B, preserving the discrepancy bound.

We now have
\[
 \Psi(p),R(p,w)\le2\beta,\quad T(w;W)\ge1-3\beta,\quad
 T(w;p,p)\ge1-4\beta,\quad A(v;W)\ge255k.
\]
The two deficits for w give $(W+p^2)(E_w^c)\le28s\beta$. Also $p_b\le6\beta$ for all b and $v_b\le3\beta$ by (3) and the repetition bound. For each $b\in S$ let
\[
                   M_b=W(U_b\cap\{F_b=1\}),
\]
taking $M_b=0$ for other b. These quantities are node-dependent. We have
\[
                  \mathbb E_\mu\sum_b v_b M_b\ge255k-12\beta-28s\beta.
\]
Indeed positive repeated losses for b require a draw equal to b, of probability at most $2p_b$, and dropping pairs outside $E_w$ costs at most $28s\beta$. Drop all nodes where $\max_x p(N_E(x))> k$ and all labels where $T(b;p,p)>k$. The decrease in the last display is at most $2\beta/k+\beta/k$ by $\Psi(p)$ and $T(v;p,p)\le\beta$. Thus there is a surviving node on which the surviving sum is greater than $200k$. Keeping just b in S with $M_b\ge64k$ leaves v-mass at least $32k$, since each term before weighting is at most one. Normalize v there to obtain y. The weak bounds follow from (3) and nonnegativity, and the atom bound gives at least $32k/(3\beta)\ge s/k$ distinct labels.

**The sign-rank conclusion.** Fix this node and a retained b. In $S^2$ the $p^2$-mass outside $U_b$ is at most
\[
                       3k+28s\beta+12\beta<4k.                         \tag{5}
\]
Each of the three possible E incidences costs at most k by the node bound, and pairs involving b cost at most $2p_b$. Pairs with $x=z$ cannot be in $E_w$, since then $T(w;x,x)\le1/3$. For an arbitrary Boolean matrix C of sign rank at most d apply the rectangle cover proved before (5) in b2b022f5555b582f with tolerance k and marginal laws p,p. It covers the ones by at most K rectangles with disjoint row sets, with $p^2$ excess at most k. Intersect the rectangles with $S^2$, preserving these bounds relative to $C{\bf1}_{S^2}$. The union indicator has row vectors of norm at most one and column vectors of norm at most $\sqrt K$, using one coordinate per rectangle. Therefore
\[
             W(C{\bf1}_{S^2})-p^2(C{\bf1}_{S^2})\le k+\sqrt K\,\theta\le2k .
\]
If the disagreement on $U_b$ under $W+p^2$ were at most $32k$, this and (5) would give
\[
        M_b\le p^2F_b + 32k+4k+2k\le39k,
\]
contrary to $M_b\ge64k$. This establishes the common witness.

**Cost and applications.** If no stage yields the witness, at most r stages have covered every label. Average the returned $q_j$ uniformly. Nonnegativity of the scores' linear and quadratic terms gives $D_i\ge\beta_{r-1}/(72r^2)$ everywhere. The tree has polynomial size for fixed r. A node distribution can use as common denominator the product of the previous update counts n, since refinement uses only uniform update choices. Tests of (3) use polynomially many rational multiplications with polynomial bit lengths, starting afresh at each trial p. In (4) the rounded factors of the search have bounded bit lengths for fixed parameters, giving rational trial data of polynomial bit length independently of all separation results. All checks after W, including the choice of node and labels, use finite sums and comparisons over the tree, V and the pair table. Thus the total bit cost is polynomial, including the input prior length. No sign-rank description is computed.

Given a graph of clique number at most r use its restriction at every node. A clique in the next neighborhood extends by its center, so the last graphs have no edges. For the hidden model compute the graph of **all** pairs occurring in at most h links. If n vertices form a clique there, $\binom n3\le h\binom n2$ by counting each designated triple within it at its opposite pair. Hence $n\le3h+2$. This graph contains the hidden set, and restricting to triples avoiding it preserves the hypothesized agreement. For the common graph G use as hidden set its nonedges, which occur in no links. On uniform w with at most s support points, any one with loss below one has deficit at least $1/2$ and thus prevents membership in $E_w$.

Finally 638275a869c50ecf with $\gamma\le1/100$ uses exactly the unordered scores here. Its sufficiency reduction asks at most $1+\lceil12/(t\tau^2)\rceil$ times on tournaments of polynomial size on ordered pairs of pure profiles. Using the procedure at those calls gives either the claimed profile or the stated witness on a requested tournament.

## intuition
The distribution of neighborhoods is a fractional cover of the unsolved rows. Average a single payoff on those restrictions. Its diagonal stays high by the cube of the least coverage probability. Capping the expected maximum neighborhood mass under the common product marginal makes arbitrary exceptional triples inexpensive. If the caps obstruct a weak reply, the dual update refines the cover through neighborhoods, reducing the exceptional clique bound.
