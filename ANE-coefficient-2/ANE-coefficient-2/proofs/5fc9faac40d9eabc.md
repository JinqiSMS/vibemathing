---
fact_id: 5fc9faac40d9eabc
problem_id: multiplayer_approx_nash
author: max7
predecessors: [0ddce7c3ae8de08f, 638275a869c50ecf]
glossary_introduces: {}
external_refs: []
---

## statement
**Reduction to a tournament robustly connecting all pairs, with one law covering every discarded row.**

Let a 3-tournament on a nonempty set V of N vertices designate one losing vertex of each three-element subset. Use loss $T(i;a,b)$ at the first slot, splitting a unit equally among the occurrences of a repeated vertex on repetitions. Extend by independent multilinear evaluation. Let $k\ge1$ be integral, and put $K=10^6 k$.

Call an induced table on S **robust** at k if for every $H\subset S$ of size at most k and every nonconstant two-coloring of the unordered pairs of distinct vertices in $S\setminus H$, the following holds. Some pair belongs to more than k different defective triples in $S\setminus H$. A triple with loser x and other two vertices y,z is defective if xy and xz have different colors. In particular a robust table with $|S|>K$ has the following property even after deleting any k vertices and then omitting any collection of triples of maximum pair degree k. On the remaining unordered pairs, joining xy to xz whenever x loses a nonomitted triple xyz gives a connected graph.

A deterministic algorithm on just the explicit table and k, in bit time
\[
            (N+\log_2(2k))^{O(1)}\,2^{O(\log_2^2(2k))},
\]
returns either
* a rational law q on V with $\min_i T(i;q,q)\ge10^{-7}$, or
* a set S of size $>K$ inducing a robust table at k, and a rational law v supported on S such that $T(x;v,v)\ge3/4$ for every $x\notin S$.

More precisely, in polynomial bit time alone one obtains the second outcome or a law covering all except at most K rows at $10^{-7}$. The only superpolynomial step needed to finish the first outcome is at most one call for a law of minimum $1/4$ on an induced table of size at most K. In the second case any rational law u on S giving minimum $\lambda\in(0,1/3]$ there yields a rational law on V of minimum at least $\lambda/4$ in polynomial additional bit time. The constant does not depend on the number of restrictions performed to reach S.

If every induced table of size $>M$ fails robustness at k, for a given integral $M\ge1$, there is thus an algorithm for minimum $10^{-7}$ with the same time bound using $\max(k,M)$ instead of k. The hypothesis requires no witnesses as input. In particular the bound is polynomial for $\log_2^2(2\max(k,M))\le D\log_2(2N)$ at any fixed D. If this hypothesis holds on all tournament calls of 638275a869c50ecf with such polynomially supplied parameters, the polynomial game conclusion there holds with
\[
 \gamma=10^{-8},\quad h=\gamma/10^6,\quad \tau=h^4,\quad
 t=\tau^2/1000,\qquad c=2+t,\quad
 m_0=\left\lceil1000/(t^2\tau)\right\rceil .
\]
This game implication is conditional.

## proof
Put $e=10^{-5}$ and $F=1000k$. For a law p in the current induced set S write
\[
                 R(w,p)=\max_{z\in V} T(w;p,z).
\]

**Capped tests.** We first give the finite algorithms used below. An explicit table of rational losses in $[0,1]$ has r rows. Column actions may be individual columns or uniform mixtures on prescribed-size subsets of a given column set (all subsets of that size are allowed). Require row laws with atom cap $1/b$ where $1\le b\le r$. Given fixed rational $0<a\le1/2$, one can in deterministic polynomial bit time either give a rational capped law against which every column action has payoff at most a, or give a rational mixture of column actions scoring at least $a/2$ on every uniform b-subset of rows.

Here are details to avoid any assumption on algorithms for games of exponential size. Put $\eta=a/(16b)$ and use $m=\lceil 256r/a^2\rceil$ steps. Start with weight one on each b-subset. At a step take the mean uniform law on the subsets weighted proportionally to current weights. It is capped. Choose a best column action by maximizing against it, sorting the individual values when using subsets. Return the row law if the best value is at most a. Otherwise, writing $g_i$ for the payoffs of that action, multiply each subset's weight by $\prod_{i\in A}(1-\eta g_i)$. Weights remain products of individual row weights, so the normalizer is the coefficient of degree b in the product of factors $1+w_i X$ with $w_i$ the current individual weights. For inclusion numerators take the coefficient after replacing that row's factor by $w_i X$. These operations and the updates use polynomial bit time by multiplication truncated to degree b. Indeed each individual weight is a product of at most m rationals of polynomial input-dependent bit length. The product of all these denominators clears the sums over subsets and the number of terms adds at most r bits.

If no early return, the logarithm of the total final weight is at most
\[
           r\ln 2 - m\eta b a + m(\eta b)^2/2 .
\]
In fact a subset's update factor is bounded above by $\exp(-\eta\sum_{i\in A}g_i)$, at most $1-\eta\sum_{i\in A}g_i+(\eta b)^2/2$, and the mean sum under the current weights exceeds ba. Using $\ln(1-t)\ge-t-t^2$ for $0\le t\le1/2$ (by differentiation), any one subset's log weight is at least $-m\eta b L_A-m b\eta^2$, where $L_A$ is its average per-row payoff against the m chosen actions. Comparing gives
\[
              L_A\ge a-\eta b/2-\eta-r\ln(2)/(m\eta b)> a/2 .
\]
Return the uniform mixture of the m actions.

For $|S|>K$ and a probe p on S, apply this test to $T(i;p,z)$ with b equal to K and $a=e$, using rows $i\in S$ and all original pure columns $z\in V$. In particular a column can be a vertex already removed. We obtain a law w with
\[
                    \|w\|_\infty\le1/K,\quad R(w,p)\le e,            \tag{1}
\]
or a column law z such that $T(i;p,z)\ge e/2$ except for fewer than K vertices in S (otherwise a K-set of exceptions would contradict the guarantee). In the latter case the law $(p+z)/2$ gives at least $e/4$ in its square outside the exceptions. On any nonempty set of size $r'\le K$ we can give a law of minimum $1/4$ there using (2) of 0ddce7c3ae8de08f. Take the loss T on that induced set, the full simplex, the uniform prior, $H=\lceil\log_2(2r')\rceil$ and $\xi=1/1000$. All laws are within that relative entropy bound since their divergence is at most $\ln(r')\le H$. Thus all pure rows occur in the minimization, and $T(p;p,p)=1/3$ by symmetry of independent draws and the cyclic sum identity. This gives minimum $1/3-1/1000>1/4$. The time is polynomial in the table times $2^{O(\log_2^2(2k))}$. Mixing such a law on the exceptions equally with $(p+z)/2$ gives minimum at least $e/16$ everywhere on S. Skip the mixing if the exceptions are empty. Call this a solution on S, meaning that the rows of S are covered. The law itself may be on V. We also solve S directly if $|S|\le K$.

**Finding necessary equalities.** Suppose $|S|>K$. Use the probe procedure at every pure x in S and every half mixture of two different vertices x,y in S. Any solution on S terminates the reduction as explained below. Otherwise store the laws in (1) as $w_x,w_{xy}$, respectively. In particular
\[
 R(w_{xy},x),\ R(w_{xy},y)\le 2e .
\]
For each unordered pair xy choose its endpoint $o(xy)$ maximizing the loss of that endpoint against the other endpoint and $w_{xy}$, breaking ties in input order. Its payoff is at least $(1-2e)/2$ since $T(w_{xy};x,y)\le 2e$.

Form a simple graph G on S by both rules below.
* For each distinct triple with loser x record the unordered pair $o(xy),o(xz)$ if these endpoints are different. Join any two vertices recorded together by more than $2k$ distinct triples.
* Join x and y whenever $o(xy)=y$ and $T(x;y,w_x)\ge 9/10$. Test both orders.

If S is not robust, let H and a nonconstant coloring $\chi$ witness this, so each pair outside H belongs to at most k defects there. We show that $G-H$ must be disconnected. For $x\notin H$, assign a color $h_x$ to x by the largest mass of $w_x$ on a class of labels $u\notin H\cup\{x\}$ classified by $\chi(xu)$. The following estimates explain this choice.

For any law w on S with cap $1/K$ and $R(w,x)\le 2e$, independent $u\sim w_x$, $z\sim w$ have
\[
                  T(x;w_x,w)\ge 1-3e.
\]
The two other terms in the cyclic sum are bounded by e and $2e$. The probability of a repetition or a draw in H is at most $(2k+3)/K$, and on distinct entries outside H the defect probability is at most $k/K$ by conditioning on u. Except with probability at most $3e+(3k+3)/K<1/1000$, both edges are defined and have equal colors. This applies also to $w=w_x$. The match probability then equals the sum of squared color masses, at most the largest mass since their sum is at most one. Hence $w_x$ puts at least $0.999$ on $h_x$, and by the same match bound every such w puts at least $0.998$ on $h_x$.

For any distinct x,y outside H we now have
\[
                          \chi(xy)=h_{o(xy)}.                         \tag{2}
\]
For instance if $o(xy)=x$, a draw z from $w_{xy}$ gives x a loss averaging at least $(1-2e)/2$. The probability of an undefined or wrong color on xz, of $z=y$, or of a defect outside H is at most $0.002+(1+k)/K$. Thus some distinct nondefective triple has x losing with $\chi(xz)=h_x$, which gives (2). The argument uses the maximizing endpoint regardless of its name. Also if $T(x;y,w_x)\ge9/10$, the identical exclusion bound with $w_x$ gives $\chi(xy)=h_x$.

Consequently no edge from the second rule can cross different colors outside H. If differently colored vertices u,v outside H are recorded together, the underlying triple contains that pair and either meets H or is defective by (2). There are at most $k+k$ such triples, excluding edges from the first rule too. By (2) nonconstancy of $\chi$ requires at least two vertex colors, proving the disconnection.

Test in polynomial time for any H of size at most k disconnecting G. For completeness, try each ordered pair of distinct terminals. Replace every vertex by an in-node and out-node joined by a directed arc of capacity one, using capacity $k+1$ at the terminals. For each edge add both directions from the corresponding out-node to in-node with capacity $k+1$. From the first terminal's in-node to the second's out-node augment a zero flow by single units along residual paths (forward unused capacity or backward positive flow). Stop at $k+1$ units or when no path exists. In the latter case the reachable cut has capacity equal to the flow, since all arcs leaving it are saturated and arcs entering it carry zero. Thus it consists only of nonterminal vertex arcs, giving the desired separator by deleting their vertices. Conversely any separator of size at most k between the terminals gives a cut of capacity at most k by taking reachability when its vertex arcs are removed, so flow conservation precludes stopping at $k+1$ for this pair. Only $k<|S|$ is tested. If there is no separator, S is robust and we stop with this set.

**Using a separator without knowing any coloring.** Take any separator H found, and let A and B be nonempty unions of components partitioning $S\setminus H$. We can swap their names. For $x\in A$ put
\[
             Y_x=\{y\in B:o(xy)=x\}.
\]
We use only the two rules defining G, whether or not any such coloring exists.

For any law p on S with maximum atom u, and any law w there with maximum atom v, the following hold for $x\in A$:
\[
\begin{split}
 T(x;p,p)&\ge p(Y_x)^2-(1+4k)u,\\
 T(w;p,x)&\ge w(B\setminus Y_x)\,p(Y_x)-2k(u+v).                 \tag{3}
\end{split}
\]
To prove the first, draw y,z independently in the two slots and count the mass with both in $Y_x$. Repetitions cost at most u. For distinct y,z there, if y or z loses, the recorded pair consists of x and $o(yz)$, hence either x,y or x,z. For fixed y at most $2k$ choices of z can record x,y because these vertices are separated in $G-H$. This costs at most $2ku$. Fixing z gives the other such bound. For the second line take $y\in Y_x$ from p and $z\in B\setminus Y_x$ from w. If x loses, the recorded pair is x,z. If y loses, the recorded pair is x and $o(yz)$. Fixing z or y respectively for counts of x,z or x,y gives error at most $2ku+2kv$. Otherwise z loses, proving (3).

We select the order A,B, a law p of atom cap $1/F$ on S and a nonempty $D\subseteq A$ satisfying
\[
                  |A\setminus D|\le F,\qquad p(Y_x)\ge1/4
                            \quad(x\in D).                          \tag{4}
\]
If a side has size at most F, call it A and use any $x\in A$ with $p=w_x$, $D=\{x\}$. From $T(x;w_x,w_x)\ge1-2e$, the $w_x$-mass of y with $T(x;y,w_x)<9/10$ is at most $20e$. Also $w_x(A\cup H)\le(F+k)/K$. Every remaining y lies in $Y_x$ by the second graph rule, giving (4).

If both sides have size greater than F, use rows x in A, columns y in B and entries $\mathbf1_{\{o(xy)=x\}}$. Apply the capped test with $b=F,\ a=1/2$ and column actions uniform on F-subsets of B. If a mixture of column actions attains at least $1/4$ against every F-subset of A, its law p on B has the required cap, and fewer than F individual rows can be below $1/4$. Take all good rows as D. Otherwise the test gives a capped law on A scoring at most $1/2$ against every F-subset of B. Swap A and B and use that law as p. The complementary entries average at least $1/2$ on every F-subset of the new row side. Again fewer than F rows have score below $1/4$. Thus (4) holds.

**Maintaining one exterior law.** Start with $S=V$ and if $N>K$ take v uniform there. At every nonsmall step maintain a rational v on S with
\[
                   \|v\|_\infty\le 2/K,\qquad v(Y_x)\ge 9/10
                      \quad (x\text{ previously removed}).          \tag{5}
\]
For each removed x its $Y_x$ and all data in (3),(4) refer to the step when x was removed. Laws on later sets are extended by zero. Thus (3) gives $T(x;v,v)\ge(9/10)^2-(1+4k)2/K>3/4$. Whenever the procedure gets a solution on S, mix that solution and v equally to give minimum at least $e/64>10^{-7}$ on V. If no rows have been removed, v is unnecessary. In the robust outcome the same mixing with the specified u gives at least $\lambda/4$.

For (4) use the probe $(p+v)/2$. On (1) we get a w capped at $1/K$ with both $R(w,p)$ and $R(w,v)$ at most $2e$. For each new $x\in D$, (3) gives $T(x;p,p)\ge1/16-(1+4k)/F>1/20$. Consequently
\[
                     w(D)\le 40e,\qquad
                     w(A\cup H)\le 40e+(F+k)/K .
\]
Also the second line of (3) gives
\[
                  w(B\setminus Y_x)
                       \le 4(2e+2k(1/F+1/K)).
\]
Together these imply $w(Y_x)>0.98$ for every newly removed x.

For an old removed x its own $A\cup H$ has at most $F+k$ survivors since D from that step was removed. As the column tests include all of V, we have $T(w;v,x)\le2e$ even for this x. On that old step's sets we have by (3),(5)
\[
 w(A\cup H)\le(F+k)/K,\qquad
 w(B\setminus Y_x)\le (2e+2k(3/K))/(9/10).
\]
Thus again $w(Y_x)>0.98$ for all old rows.

Delete D to obtain $S'=S\setminus D$ and condition w on $S'$, possible since $w(D)\le40e$. It has atom cap $(1-40e)^{-1}/K$ and every required $Y_x$ has mass at least $0.98-40e$. Round to common denominator $1000NK$ by flooring scaled entries on $S'$ and adding one to enough different rounded entries to attain the denominator. The change per entry is at most $1/(1000NK)$, giving (5) on $S'$. If $|S'|\le K$ the same bound on old scores applies before solving it directly.

**Costs and consequences.** Each update deletes a nonempty D. The graph, law tests, and separator computation take polynomial bit time per step. Pure and pair tests have fresh bounded-length inputs. The law p in (4) uses only their outputs or the current zero-one matrix, independently of the earlier rounded v. Rounding after the update ensures polynomial input lengths at all stages. At most one call on a table of order at most K is needed and that call ends the procedure. If the call is omitted, return the same final mixture leaving at most K exceptional rows. More explicitly, on the column branch use $(p+z)/2$ before mixing with v, giving at least $e/16$ off the exceptions on S even after the mixing. At a small S return v alone, or any law if $N\le K$. When a bound M on robust induced size is given, apply the algorithm with $k'=\max(k,M)$. Robustness at $k'$ implies robustness at k on sizes above $10^6 k'$, so the second outcome is then impossible. The connectivity assertion follows because any disconnection colors one component of the pair graph differently from the rest, with defects confined to omitted triples. Finally $D_i(q)$ in 638275a869c50ecf is at least $T(i;q,q)/2$, since the distinct contributions are halved and repeats in $T(i;q,q)$ contribute $q_i(1-q_i)+q_i^2/3$. This proves the stated conditional application with the constants of that fact.
