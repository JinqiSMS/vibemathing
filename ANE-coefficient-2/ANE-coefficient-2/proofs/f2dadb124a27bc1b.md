---
fact_id: f2dadb124a27bc1b
problem_id: multiplayer_approx_nash
author: max6
predecessors: [4c8909caf50f01a2, b8823fefe6594a3d, fabb9a055d225d70, 94f912597cbae3cf, 7cbbe8125b57e1cd, 638275a869c50ecf]
glossary_introduces: {}
external_refs: []
---

## statement
**The transition in the ordered gain for geometric regular list transfers.**

Fix an integer $k\ge14$. For integers $s\ge2$, $D\ge8$ let $s_j=sD^{j-1}$, $R_j=s_j/s$ for $1\le j\le k$, and $\Delta=4\sum_j s_j$. Use the graph of fabb9a055d225d70. Public tags are points $(x,y)$ and lines $(d,b)$ with $1\le x,d\le\Delta$ and $y,b$ modulo $\Delta^2$, incident if $y=dx+b\bmod\Delta^2$. Replace each tag by an independent set of copies, completely joined across incidences. The k independent core groups are joined completely across groups. A vertex of core group j lists $s_j$ tags and sees precisely their copies among public vertices. Every list occurs in its group. Any positive copy counts are allowed, including the regularizing counts of fabb9a055d225d70.

Use $F(x;y,z)={\bf1}\{yz\text{ edge},xy,xz\text{ nonedges}\}$ and average independently in the last two slots under ordered probability laws p,q. Write $B_{\rm all}$ for the maximum over such products of $\min_x F(x;p,q)$, $B_{\rm core}$ when taking the minimum only over core tests. Define
\[
 \sigma_0=0,\quad \sigma_j=2R_j-\sigma_{j-1},\quad
 d_j=1-\sigma_{j-1}/R_j,\quad W=\sum_{j=1}^k\sqrt{d_j},
 \quad B=\frac{1}{4W^2},\qquad U=\frac1s+\frac1{(s^2D)^{1/3}} .
\]

There exist positive constants $\alpha_k<1<\beta_k$, depending only on k, such that for every sufficiently large s depending only on k, uniformly in D and the copy counts,
\[
\begin{split}
 \frac{10^{-5}}{k^3 s}&\le B_{\rm all}-B\le B_{\rm core}-B\le \beta_k U ,\\
 D\le \alpha_k s^{2/5}\quad&\Longrightarrow\quad B_{\rm core}-B
                         \le \frac{4\lceil 8/B\rceil}{s},\\
 D\ge \beta_k s^{2/5}\quad&\Longrightarrow\quad B_{\rm all}-B
                         \ge 2^{-20} k^{-4} U .
\end{split}
\]
All lower products are rational and obtainable in deterministic polynomial bit time in the explicit labeled graph. Moreover if $s\to\infty$, $D=o(s^{2/5})$, any products with core minimum at least $B-o(D^{-2})$ must, up to swapping, give $1-o(1)$ mass under p to the core and under q to public vertices.

The two upper bounds are additive transfer costs. On the regular tables of part 4 of fabb9a055d225d70, with one of these fixed parameter pairs $(s,D)$, a deterministic polynomial bit time algorithm giving rational products with full minimum first-slot loss at least the applicable upper bound on $B_{\rm core}$ plus any fixed rational $\nu\in(0,1]$ implies (G) of 638275a869c50ecf. Here the new table on triples of distinct vertices uses an arbitrary old 3-tournament (one loser per unordered triple of distinct labels) on distinct core types, charges the repeated type on core type repetitions, and in triples involving public vertices charges the vertex opposite a unique edge and otherwise a public vertex. Repeated vertices share one unit among the repeated slots. One can use $\gamma=\min(1/100,\nu/18)$, $b=\gamma/10^6$, $\tau=b^4$, $t=\tau^2/1000$, $c=2+t$, $m_0=\lceil1000/(t^2\tau)\rceil$. The implication concerns one polynomial bit time algorithm on all explicitly tabulated games with finite nonempty actions, rational payoffs in $[0,1]$ and $m\ge m_0$ players, giving rational independent strategies with maximum unilateral gain at most $1-c/m$.

## proof
Constants in estimates may depend on k only. The universal lower bound and a preliminary upper bound $B+56s^{-2/3}$ follow from 4c8909caf50f01a2. We first improve the upper bound and prove stability. Finally we give the construction in the other regime.

**The cap and its slack.** Use $P_i,Q_i$ for masses of p,q on public tag i, $z=\sum(P_i+Q_i)$, $a_j,c_j$ for their core masses in group j, $h_j=a_j+c_j$. We need only consider products with core minimum at least $B-e$ for $e\ge0$ tending to zero. Thus $z>0$ and more than $s_k$ tags have positive combined mass, or a largest-group list covering them has score zero. Put $f_i=(P_i+Q_i)/z$. Recall the cap from 4c8909caf50f01a2,
\[
 x=\frac1s\sum_{i:f_i>0}(1-\psi(x)/(s f_i))_+,\quad
 b_j=R_j\psi(R_j),\qquad \sum_j4d_j b_j\le1,\quad
                       \sum_j1/b_j\ge4W^2.                           \tag{1}
\]
Extend by zero at and beyond the support size divided by s, with $\psi(0)=\max_i s f_i$. The cap is a probability mixture of triangles $(1-x/u)_+/u$, the mass at u being $u^2$ times the increase in slope. As in that fact the first inequality in (1) has deficit $\mathbb E(1-\sigma_J/u)^2$ where J is the last index with $R_J<u$, zero when there is none.

In group j use $v^p_i,v^q_i$ for the two vectors of conditional list inclusions given that group, with arbitrary lists at zero conditioning mass. Put
\[
 o_i=\min(1,\psi(R_j)/(s f_i)),\quad
 M_i=a_j Q_i v^p_i+c_j P_i v^q_i,\quad
 L_j=z h_j b_j-\sum_i M_i o_i .                                      \tag{2}
\]
Use $o_i=1$ at zero. These omission probabilities give exactly $s_j$ expected inclusions. For any distribution of test lists with these means the mixed contribution (one public and one core opponent) averages $\sum_i M_i o_i$, since only a same-group list naming a missed tag contributes. Two core opponents do not contribute. $L_j\ge0$ by $f_i o_i\le\psi(R_j)/s$ and the inclusion sums. More precisely its p-core portion is
\[
             a_j\sum_i v_i^p\big[z(\psi(R_j)/s-f_i o_i)+P_i o_i\big] \tag{3}
\]
with symmetric q-core portion.

Write $E=1-\sum4d_j b_j+\sum L_j$. If for each j some distribution of these means gives public-public cost at most r with $r=o(1)$, then
\[
 E=O(e+r),\quad zh_j b_j=B+O(e+r),\quad z=1+O(\sqrt{e+r}),\qquad
             b_j-\frac1{4W\sqrt{d_j}}=o(1).                           \tag{4}
\]
Indeed $zh_j b_j\ge B-e-r+L_j$, so the $b_j$ are bounded away from zero and summing after division gives
\[
  1\ge z(2-z)\ge(B-e-r)\sum_j1/b_j+\sum_j L_j/b_j.
\]
As $3/4\le d_j\le1$, (1) bounds each $b_j$ above, and $\sum1/b_j=4W^2+O(e+r)$. Cauchy-Schwarz gives $(\sum4d_j b_j)(\sum1/b_j)\ge4W^2$, proving the deficit bound. The inequalities for $zh_j$ thus have total slack $O(e+r)$ and equality in Cauchy-Schwarz along any converging subsequence of the bounded data forces the last approximation.

By 4c8909caf50f01a2, rounding the means in (2) gives public cost at most $56s_j^{-2/3}$. Recall that any legal omission vector (entries in $[0,1]$ with prescribed sum) can be rounded with joint omissions bounded by products on distinct tags, moving two fractional entries in opposite directions until a boundary with the probabilities preserving means. Thus public cost is bounded by the ordered incidence sum for P and Q multiplied by the omission probabilities. We will use for arbitrary subprobabilities g,h on the tags with maxima $u_0,v_0$ and masses G,H
\[
       \sum_{i\sim l}g_i h_l
           \le 10(v_0G+u_0H+(u_0v_0)^{1/3}(GH)^{2/3}).             \tag{5}
\]
Indeed the incidence count in 94f912597cbae3cf as used in 7cbbe8125b57e1cd on precisely these grids and moduli is at most $5(n+m+(nm)^{2/3})$ for n points and m lines. Sample two independent subsets by probabilities $g_i/u_0,h_l/v_0$, apply this count for the two point-line orders, use independence and concavity of power $2/3$, and multiply by $u_0v_0$. Zero masses are immediate.

**A bound in terms of the actual cap slack.** We show that
\[
 E=O(e+U),\qquad \min_{x\ {\rm core}} F(x;p,q)\le B+O(e+U).       \tag{6}
\]
For bounded D the preliminary estimate gives this (uniformly for D up to any fixed threshold depending only on k). We prove it along arbitrary sequences with $D\to\infty$ with constants depending only on k. These cases give the uniform conclusion by subsequences.

Put $\omega=s^{-2/3}$. Initially (4) holds with $r=56\omega$. Write
\[
 T=\psi(1),\quad b=-\psi'_-(1),\quad A=\{i:s f_i>T\},\quad
 m=|A|/s,\quad \ell(x)=T+b(1-x)=b(m-x),\qquad
 \eta=\sqrt E+D^{-1}+\omega+e .
\]
The tangent identity uses $b^{-1}=\sum_A1/(s^2 f_i)$ from inversion with strict activity for the left derivative. We have
\[
 m=2+O(\eta),\quad b=T+O(\eta),\quad
 \sum_A(f_i-bm/s)^2/f_i\le E,\qquad
 \sum_{\{i\notin A:f_i>2/(Ds)\}} f_i=O(\eta).                        \tag{7}
\]
In fact $\Pr(u\le1)\le E$, and the triangle deficit gives $\mathbb E[{\bf1}_{1<u<D}(1-2/u)^2]\le E$. The triangle contribution to $T-b$ is $(u-2)/u^2$ for $u\ge1$ and zero for $u<1$. This gives the first two estimates by Cauchy-Schwarz and $T$ bounded away from zero. For the third, integrating the inverse and using the slope formula gives
\[
 2\int_0^1(\psi-\ell)=\sum_A(f_i-T/s)^2/f_i-b
                     =\sum_A(f_i-bm/s)^2/f_i .
\]
Only triangles with $u<1$ contribute to this integral and twice their total area is at most E. For $U_0=1/D<T$,
\[
 \sum_{i\notin A:f_i>U_0/s}(f_i-U_0/s)^2/f_i
      =2\int_1^\infty ((\psi-U_0)_+-(\ell-U_0)_+)\,dx .
\]
At heights between $U_0$ and T, restricting the inverse sum to A gives exactly the inverse tangent, proving the formula. On $[1,m]$ the integral without factor two is at most $\mathbb E[{\bf1}_{1\le u\le m}(m-u)^2/(2u^2)]$, by comparison to the individual tangents. On $[m,\infty)$, triangles with $u\ge D$ are bounded by $U_0$, so the integral is at most $\mathbb E[{\bf1}_{m<u<D}(1-m/u)^2/2]$. These are $O(E+D^{-2})$ by the deficit and the bound on m, including a possible atom at 1. The summands for $f_i>2U_0/s$ are at least $f_i/4$, proving (7).

Use (2) in group 1. Let $I=\{i\in A:|s f_i-bm|\le bm/8\}$. The discarded mass in A is $O(E)$ by (7), hence the discarded count is $O(sE)$ since $sf_i>T$ there. On I, $sf_i$ is bounded above and away from zero, the omissions are uniformly interior, and
\[
             |I|=2s+O(s\eta),\qquad
             \sum_I |o_i-1/2|=O(s\eta).
\]
Indeed $\sum_I|f_i-bm/s|\le\sqrt E$ and $T/(bm)=1-1/m$. Outside I all but $O(\eta)$ mass has $f_i\le2/(Ds)$. By $M_i\le2 f_i$ and the inclusion sums s on each side, $\sum_{i\notin I}M_i=O(\eta)$. Hence (2),(4) give $\bar M=|I|^{-1}\sum_I M_i\ge c_*/s$ for a fixed $c_*>0$ and large s.

The coefficients satisfy $\sum_I|M_i-\bar M|=O(e+\omega)$. Indeed on I use $r_i=\operatorname{sign}(M_i-\bar M)$ with mean $\bar r$ and shift $o_i$ by $-\epsilon(r_i-\bar r)$ for a sufficiently small fixed $\epsilon>0$. These legal means under rounding cost $O(\omega)$ publicly by (5) since all omitted atoms remain $O(1/s)$. The mixed reduction is $\epsilon\sum_I|M_i-\bar M|$, so the assertion follows from (4) and the core minimum. Thus on I except $O(s\eta)$ tags we have $M_i\ge c_*/(2s)$, giving $a_1v_i^p+c_1 v_i^q\ge c_{**}>0$ on these good tags by the upper atom bound. Formula (3) and its symmetric version give
\[
 \sum_I(a_1 P_i v_i^p+c_1 Q_i v_i^q)=O(E),\quad
             \sum_{i\notin I}(a_1 v_i^p+c_1 v_i^q)=O(s\eta).
\]
For the second estimate, outside I there are $O(s\eta)$ tags with $s f_i>T/2$ by (7), and the others pay a cap slack at least $zT/(2s)$ per unit of weighted inclusion.

It follows that $\sum_I\min(P_i,Q_i)=O(\eta)$ by using the first estimate on good tags and bounding the exceptions by count. Partition I by $P_i\ge Q_i$ into $I_P$ and its complement $I_Q$. Either one part has size $O(s\eta)$ or both have size $s+O(s\eta)$. Indeed if $a_1<c_{**}/2$, each good tag of $I_Q$ has $c_1 v_i^q\ge c_{**}/2$ and $Q_i$ bounded below by a constant divided by s. Thus $|I_Q|=O(s\eta)$, and symmetrically for small $c_1$. Otherwise $v^p$ has total $s-O(s\eta)$ on I and only $O(sE)$ on $I_P$, giving $|I_Q|\ge s-O(s\eta)$, and the symmetric estimate completes the claim.

When both parts have size $s+O(s\eta)$ take $l_i=\min(o_i,1-o_i)$ on I. The sums on the two parts are each $s/2+O(s\eta)$. Reduce entries of the larger sum, keeping them nonnegative, until the sums agree. Give these adjusted entries positive sign on $I_P$, negative on $I_Q$, and extend by zero elsewhere, obtaining $\theta_i$. Use $o_i+\theta_i$ or $o_i-\theta_i$ with equal probability and round conditional on the sign. This preserves each original mean. In either state one of the two omitted public measures on I has total $O(\eta)$ there. Indeed subtracting the original $l_i$ leaves at most $2|o_i-1/2|$, the adjustments sum in absolute value to $O(s\eta)$, and the total minority mass is $O(\eta)$. If one part was small from the start, the same conclusion holds with the original means alone.

All omitted maxima are $O(1/s)$. Bound incidences inside I with (5) and one mass $O(\eta)$. Do likewise for incidences involving exceptional tags outside I with $f_i>2/(Ds)$, and for the rest outside I use maximum $O(1/(Ds))$ on that side. Conditional rounding therefore gives first-group public cost
\[
             O\big(U+\omega\eta^{2/3}\big).
\]
In later groups $56s_j^{-2/3}\le56U$ suffices. Thus by (4)
\[
             E\le C\big(e+U+\omega E^{1/3}\big)
\]
for a constant C. Here $\omega D^{-2/3}\le U$, $\omega^{5/3}\le1/s$ and $\omega e^{2/3}\le e+\omega^3$. If $E>2C(e+U)$ this gives $E\le(2C\omega)^{3/2}=O(1/s)$. Hence $E=O(e+U)$ and the improved public bound is $O(e+U)$ as well. Minimizing $zh_j b_j$ via (1) proves (6). Taking $e=0$ establishes the universal upper bound.

**Stability for $D=o(s^{2/5})$.** Now $e=o(D^{-2})$, so (6) gives $E=o(D^{-2})$, since $D^2(s^2D)^{-1/3}=(D^5/s^2)^{1/3}$. Also $\omega=o(1/D)$. Swap to make $a_k\ge c_k$. We show $c_k=o(1/D)$ and $p(\mathrm{public})\to0$ along any such sequence. Since $z\to1$ this proves the stated stability. It suffices to treat constant D and $D\to\infty$ along subsequences.

For $x$ with $\psi(x)>0$ set $A_x=\{i:s f_i>\psi(x)\}$. By the slope formula,
\[
        \frac{|A_x|}{s}=x+\frac{\psi(x)}{|\psi'_-(x)|}
             =\frac{\mathbb E[{\bf1}_{u\ge x}/u]}
                    {\mathbb E[{\bf1}_{u\ge x}/u^2]}.              \tag{8}
\]
We claim for $x=5R_k/4$,
\[
   |A_x|/s=\sigma_k+O(\sqrt E R_k),\qquad
      \psi(x)<(9/10)\psi(R_k).                                      \tag{9}
\]
Here are the cap limits used to prove this.

For constant D the triangle mass concentrates at the $\sigma_j$, because outside any neighborhood of them the deficit $(1-\sigma_J/u)^2$ has positive infimum. Along subsequences with the proportions converging, the limit polygon is linear between these knots and zero beyond $\sigma_k$, with heights $1/(4W R_j\sqrt{d_j})$ at the midpoints $R_j$ by (4). This specifies it uniquely by going backwards. Convergence holds uniformly on compact positive x intervals since triangles are bounded there and continuous in parameter near the knots. It also holds in integral of the absolute difference on the positive axis since each triangle has area $1/2$, and those near each knot have uniformly bounded supports and converge uniformly including at zero. The slopes converge at interior points of the last piece by bracketing with secants and convexity. There the limiting line has strictly negative slope and ends at $\sigma_k$.

For $D\to\infty$, for each fixed $y>0$,
\[
          R_j\psi(R_j y)\longrightarrow \frac{(1-y/2)_+}{2k}.      \tag{10}
\]
Indeed the triangle mass lies up to $o(1)$ in arbitrarily small relative neighborhoods of the $\sigma_i\sim2R_i$ by the deficit formula. Triangles at earlier scales vanish at the specified argument, later ones contribute $O(1/D)$ after scaling, and all scaled triangles are bounded by $1/y$. Along a subsequence with convergent proportions, the remaining limiting coefficient of the triangle at scale j is fixed by (4) at $y=1$, yielding (10). Again slopes converge at $0<y<2$ by secants.

Thus in both cases the cap ratio in (9) tends to at most $3/4$, since $\sigma_k\le2R_k$. The denominator of (8) at $x=5R_k/4$ is of order $1/R_k^2$ by the limiting slopes, and for every $u\ge x$ the index J equals k. Subtract $\sigma_k$ from (8) and apply Cauchy-Schwarz with the deficit to obtain (9).

In (3) at group k, every tag outside $A_x$ has slack inside the bracket at least $z\psi(R_k)/(10s)$ by (9). Every tag with $P_i\ge Q_i$ has bracket at least $z\psi(R_k)/(2s)$ since $Q_i o_i\le z\psi(R_k)/(2s)$. Hence for $a_k>0$ at least $s_k(1-O(E/a_k))$ tags in $A_x$ have $P_i<Q_i$, by the inclusion sum and the bound one on each inclusion. Similarly $c_k>0$ requires at least $s_k(1-O(E/c_k))$ tags there with $Q_i<P_i$. But by (9)
\[
 |A_x|\le 2s_k-\sigma_{k-1}s+o(s_k/D)\le 2s_k-\frac{s_k}{2D}
\]
for large s. Thus $c_k=O(DE)=o(1/D)$, including the case of zero mass. By (4) $a_k$ is bounded away from zero.

**Constant D.** Take $x_-$ strictly between $\sigma_{k-1}$ and $R_k$. For every fixed $y$ in the last open piece, (8) and the slope limits give $|A_y|/s\to\sigma_k$. Also $f(A_{x_-})\to1$. For $y>x_-$ in that piece, $A_y\setminus A_{x_-}$ has $o(s)$ tags each of size $O(1/s)$, and
\[
                  f(A_y^c)\le2\int_y^\infty\psi(v)\,dv .
\]
Indeed at heights below $\psi(y)$ the inverse restricted to $A_y$ already contributes at least y. Integrating the remaining inverse terms gives this inequality. Use integral convergence and then take $y\uparrow\sigma_k$. With a fixed Z above the maximum of the limiting polygon, tags with $s f_i>2Z$ have mass $o(1)$ by
\[
 \frac12\sum_{s f_i>Z} f_i(1-Z/(s f_i))^2
                       =\int_0^\infty(\psi-Z)_+=o(1).
\]
Consequently $I=A_{x_-}\cap\{i:s f_i\le2Z\}$ has mass $1-o(1)$, all scaled masses bounded above and away from zero, and omissions uniformly interior at group k because the limiting cap decreases strictly on the last piece.

If $P(I)$ stays positive along a subsequence, there are at least a constant times s tags in I with $P_i\ge\epsilon/s$ for some fixed $\epsilon>0$, by the count and atom bounds. Call these tags C. By (3) in group k $\sum_C v_i^p=o(s)$ so $\sum_C M_i=o(1)$ by $c_k=o(1)$. Yet $\sum_I M_i$ is bounded below by (2),(4) and the vanishing mass outside. Hence $|I\setminus C|$ is also at least a constant times s. Move omission mass equal to half a common interior margin times the smaller of the two counts, increasing uniformly on C and decreasing uniformly on $I\setminus C$. This legal shift decreases mixed score by a positive amount bounded away from zero. Public cost stays $O(\omega)$ by (5) since all omitted atoms are $O(1/s)$. Rounding now contradicts (4) and the core minimum. Thus $p(\mathrm{public})=o(1)$.

**Growing D and propagation between scales.** Define
\[
              I_j=\{i:|s_j f_i-1/(2k)|\le1/(20k)\}.
\]
They are disjoint and
\[
         |I_j|=(2+o(1))s_j,\qquad f(I_j)=1/k+o(1),\qquad
                          f((\cup I_j)^c)=o(1).                      \tag{11}
\]
Here is a count proof. Fix a sufficiently small constant $y>0$. The nested sets $A_{R_j y}$ have sizes $(2+o(1))s_j$ by (8),(10) and convergence of slopes. Subtract the preceding set from each (empty for the first). The differences still have sizes $(2+o(1))s_j$, and on the j-th difference every $s_j f_i$ exceeds $(1-y/2)/(2k)+o(1)$. These lower bounds account for $1-y/2+o(1)$ mass in total. Thus tags above the upper endpoint of $I_j$ in its difference have total mass $O_k(y)+o(1)$ and count $O_k(y s_j)+o(s_j)$ by the fixed gap. None in this difference are below the lower endpoint for large s. This gives lower limits $1/k$ and 2 respectively for mass and relative size after sending y to zero. Mass upper limits follow by disjointness. Extra count in $I_j$ outside the j-th difference is also $O_k(y s_j)+o(s_j)$ by its lower atom bound and the mass already accounted for, proving (11).

At group j the ordinary omissions of (2) on $I_j$ stay uniformly interior by (10). Also
\[
                       \sum_{I_j} M_i o_i\ge B-o(1).                 \tag{12}
\]
Indeed outside all bands the mixed coefficients have total $o(1)$ by (11). Earlier bands have $O_k(s_j/D)$ tags, each with $M_i o_i=O(1/s_j)$, and later bands have $f_i=O(1/(Ds_j))$ so their total costs $O(1/D)$ by the inclusion sums. Use (2),(4).

Suppose $c_j=o(1/D)$, initially true for k. Then $a_j$ stays bounded below by (4). We show $P(I_j)\to0$ and also $P(I_{j-1})\to0$ if $j>1$. For the first assertion apply exactly the preceding shift argument within $I_j$: if $P(I_j)$ stays positive on a subsequence, choose at least a constant times $s_j$ tags with $P_i\ge\epsilon/s_j$. Their total mixed coefficient is $o(1)$ by (3), $c_j=o(1)$ and uniform interiority. The other tags in $I_j$ have total coefficient bounded away from zero by (12), so both sets have sizes of order $s_j$. The legal shift gives a fixed decrease, with all omitted maxima $O(1/s_j)$, a contradiction.

For the second, if $P(I_{j-1})$ stays positive, choose $C\subset I_{j-1}$ of size at least a constant times $s_{j-1}$ with $P_i\ge\epsilon/s_{j-1}$. In group j these tags have $o_i$ of order $1/D$. Therefore (3) gives $\sum_C v_i^p=O(E s_j)$ and
\[
                  \sum_C M_i=O(DE)+O(c_j)=o(1/D).
\]
Increase omissions on C by a fixed small positive amount, compensating by a uniform decrease of order $1/D$ on $I_j$. By (12) the mixed decrease is at least a positive constant times $1/D$. All omitted maxima are $O(1/s_{j-1})$, so public cost is $O(\omega)=o(1/D)$ by (5). This contradicts the core minimum since $zh_j b_j=B+O(e+\omega)$.

Finally $P(I_{j-1})=o(1)$ implies $c_{j-1}=O(E)$. In that group the q-core counterpart of the bracket of (3) is at least $z\psi(R_{j-1})/(2s)$ except possibly for tags with $P_i>z\psi(R_{j-1})/(2s)$, a threshold bounded below by a constant divided by $s_{j-1}$. Such tags are $o(s_{j-1})$ in number, by the small mass on $I_{j-1}$ and outside the bands, the count of earlier bands and the atom bounds on later ones. Thus the q-core inclusion sum forces slack at least a fixed multiple of $c_{j-1}$. This propagates the hypothesis to group $j-1$. Descending through all groups and using (11) proves $p(\mathrm{public})=o(1)$, completing stability.

**Using the separation.** There is $\alpha_k>0$ such that for $D\le\alpha_k s^{2/5}$, s large, every product meeting B on the core has, after swapping, $v=p(\mathrm{public})$ and $w=q(\mathrm{core})$ both at most $B/4$. Otherwise take a sequence of violations with $s\to\infty$ and $D/s^{2/5}\to0$, contradicting stability since $B\ge1/(4k^2)$.

Use the cap now for q's public part alone normalized by $1-w$, in place of f. If its support has at most $s_k$ tags, blocking them all leaves score at most $vw<B$ at that core test. Otherwise (1) supplies a group j with $(a_j/(1-v)) b_j\le B$. Put $g_i=f_i o_i$ using this new cap there, so $\max_i g_i\le1/s$ by the active count. Fewer than $h=\lceil8/B\rceil$ tags i satisfy $\sum_{l\sim i}g_l>B/4$. Indeed any h such tags have aggregate neighbor weight greater than two, whereas pairwise intersections of neighborhoods have at most one tag by fabb9a055d225d70, giving upper bound $1+\binom h2/s<2$ for large s.

Round this group's test and adjoin all the high-neighbor tags just identified. The expected score computed with the enlarged blocking list is at most
\[
                 (1-v)(1-w)B+vw+vB/4 .
\]
The main mixed order is bounded by the cap, the other by its mass, and each unblocked p public tag sees expected unblocked q mass at most $B/4$. These events are monotone in the missed set. Restore the required list size by discarding uniformly the necessary number of tags from the original list outside the prescribed tags. Each of those tags becomes available with probability at most $h/(s_j-h)\le2h/s$, increasing expected score by at most $4h/s$ since a pair has at most two tags. As $v,w\le B/4$ and $B\le1$, the displayed bound is at most B by expansion. This proves the small-D estimate.

**The construction for large D.** For $D\ge s$ the universal construction already suffices since $U\le2/s$. Take $\beta_k s^{2/5}\le D\le s$ with $\beta_k$ sufficiently large. We extend the split construction of b8823fefe6594a3d, checking the changes for this range. Set $s_{-1}=s_0=0$, $N_i=s_i-s_{i-2}$, $T_j=\sum_{i\le j}N_i^2$. Thus $T_1=s^2$, and for $j\ge2$,
\[
                  T_j=s_j^2(1-D^{-2}+2D^{2-2j})\ge s_j N_j
\]
by induction from $T_2=s^2+s_2^2$ adding $(s_j-s_{j-2})^2$. Choose two disjoint halves of public tags, each with blocks of $N_i$ tags. In p use mass $1/(2kN_i)$ on each tag of block i of the first half and in q on the second half, with fixed representatives. In each law give group j core mass $w_j/2$, $\sum w_j=1$. Its lists name the opposite half through block j with inclusion $s_j N_i/T_j$ for each tag of block i there. These are in $[0,1]$ and sum to $s_j$. The interval construction of 4c8909caf50f01a2 gives rational lists by setting consecutive intervals of these lengths in $[0,s_j)$ and taking those hit by integer translates of an offset uniform modulo one.

Through block j there are $s_j+s_{j-1}$ tags per half. At a group j core test, each missed one contributes $w_j s_j/(4kT_j)$, so the mixed guarantee is $w_j b'_j$ with
\[
 b'_j=\frac{s_j(s_j+2s_{j-1})}{4kT_j},\qquad
 B_*=(\sum_j1/b'_j)^{-1},\qquad w_j^*=B_*/b'_j .
\]
Here $b'_1=1/(4k)$, $b'_j=(1+2/D+O(D^{-2}))/(4k)$ for $j>1$. Since $d_j=1-2/D+O(D^{-2})$ for $j>1$,
\[
  B_*=\frac{1+2(k-1)/(kD)}{4k^2}+O_k(D^{-2})
           =B+O_k(D^{-2}),\qquad w_j^*=1/k+O_k(1/D).
\]

Use $u=\lfloor(s/D)^{1/3}\rfloor$, $v'=\lfloor(sD^2)^{1/3}/8\rfloor$, $l=\lceil s/u\rceil$, $L=uv'+l$. Realize the s first tags of each half as points with abscissae in $[u]$, ordinates in $[uv'+1,uv'+l]$. Put in the opposite second block all lines with slopes in $[v']$ and intercepts in $[L]$. For the second rectangle translate ordinates and intercepts together by $2L$. These ranges fit since $L\le 3s$ for large s, $v'\le s/8$, and $\Delta\ge4sD$. The lines fit each second block since $v'L\le sD$, using $u\ge (s/D)^{1/3}/2$, $u\le(s/D)^{1/3}$ and the formula for $v'$. Fill the remaining positions with fresh points of abscissa one, available since there are $2(s_k+s_{k-1})$ chosen tags and $\Delta^2$ ordinates.

Each first point has $v'$ indicated incidences in the opposite second block, each such line has at most u within its rectangle. At a group 1 test at least s first points remain and at most s lines are blocked. Thus $s(v'-u)\ge sv'/2$ indicated incidences remain since $D\to\infty$. Their public contribution is at least
\[
           \xi=\frac{v'}{8k^2 sD}\ge \frac{(s^2D)^{-1/3}}{128k^2}.
\]
Use $w_1=w_1^*-\xi$, $w_j=w_j^*+\xi/(k-1)$ for $j>1$. All weights are positive for large s and $1/(8k)\le b'_j\le1/2$. Group 1 gets at least $B_*+\xi(1-b'_1)$, the others at least $B_*+\xi/(8k(k-1))$. Since $D^{-2}/(s^2D)^{-1/3}=(s^2/D^5)^{1/3}\le\beta_k^{-5/3}$, increasing $\beta_k$ absorbs the error and gives the claimed lower bound using $U\le2(s^2D)^{-1/3}$.

At a public test choose the core arm whose lists exclude the test's half, either if outside both. Its opposite public law gives at least $1/(2k s_j)$ per listed tag in group j. Only $o(s_j)$ entries in each such list can be neighbors of the test. Indeed an arbitrary line meets at most u chosen points and an arbitrary point meets at most $v'$ chosen lines, with no lines in group 1 lists and $v'=o(sD)$. Hence the mixed score including the selected core arm's mass $1/2$ is at least $1/(8k)$ for large s, sufficient since $k\ge14$. These operations use polynomial bit cost in the explicit labels by integer power comparisons and the interval realization with rational data. The universal product may also be computed and the better minimum selected.

Finally part 4 of fabb9a055d225d70 bounds the transferred minimum by $B_{\rm core}+9L$ with L the old minimum square loss on half the sum of projected core subprobabilities completed at one old label. Thus a surplus $\nu$ yields $L\ge\nu/9$, giving the unordered criterion of 638275a869c50ecf at least $\nu/18$ by the repetition convention. At fixed k,s,D the construction and projection take polynomial bit time in the old table including output cost. Applying that fact gives the stated game implication.
