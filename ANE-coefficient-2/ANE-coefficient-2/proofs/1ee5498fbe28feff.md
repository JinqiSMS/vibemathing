---
fact_id: 1ee5498fbe28feff
problem_id: multiplayer_approx_nash
author: max6
predecessors: [4c8909caf50f01a2, fabb9a055d225d70, f2dadb124a27bc1b]
glossary_introduces: {}
external_refs: []
---

## statement
**Exact leading gain and the forced star structure of optimal ordered products with separated marginals.**

Fix $k\ge14$. Take list sizes $s_j=s R_j$ with $R_j=D^{j-1}$ for integers $s\ge2$, $D\ge8$, $j=1,\dots,k$. Let $\Delta=4\sum s_j$. Use the graph of fabb9a055d225d70. Tags are points $(x,y)$ and lines $(d,b)$ with $x,d\in[1,\Delta]$ integral, $y,b$ modulo $\Delta^2$, incident at $y=dx+b\bmod\Delta^2$. Public vertices are independent copies of each tag with complete edges across incidences. There are k independent core groups, completely joined across groups. A group j core vertex lists $s_j$ distinct tags and sees precisely their public copies. Every list occurs. Use any positive multiplicities. Let $F(x;y,z)$ indicate that yz is an edge and x sees neither endpoint and average independently in the last two slots under ordered laws p,q.

Put
\[
 \sigma_0=0,\quad \sigma_j=2R_j-\sigma_{j-1},\quad
 d_j=1-\sigma_{j-1}/R_j,\quad W=\sum_j\sqrt{d_j},\quad B=1/(4W^2),
 \qquad t=1/(2k),\quad H=2k-1 .
\]
Call the laws separated if $p(\mathrm{public})\le B/4$ and $q(\mathrm{core})\le B/4$. Write $B_{\rm all}^{\rm sep}$ for the maximum of $\min_x F(x;p,q)$ over separated laws, and $B_{\rm core}^{\rm sep}$ when taking the minimum only over core tests.

As $s,D\to\infty$ independently, both optima have the expansion
\[
             B+\frac{B}{s}\big(1-t+o(1)\big).
\]
A rational separated product attaining the expansion on all tests is obtainable deterministically in polynomial bit time in the explicit labeled graph.

Suppose separated laws have core minimum at least $B+(B/s)(1-t-o(1))$. Write P,Q for their public subprobabilities on tags. Then $s\,q(\mathrm{core})=o(1)$ and there are H distinct tags $z_1,\ldots,z_H$ such that
\[
 sP_{z_l}=t+o(1),\quad
 sP(\{z_1,\ldots,z_H\}^c)=o(1),\qquad
 Q(N(z_1))=2t+o(1),\qquad Q(N(z_l))=t+o(1)\ (2\le l\le H),
\]
where $N(z)$ denotes incident tags. For $I=\{i: |sQ_i-t|\le t/10\}$, $|I|=(2+o(1))s$ and $|I\setminus N(z_1)|=o(s)$. In particular the stars cover $1-o(1)$ of Q. All estimates are uniform in multiplicities.

In particular if $D\to\infty$ with $D=o(s^{2/5})$, these expansions hold for the unrestricted ordered optima and all the structural conclusions hold for unrestricted products meeting the indicated lower bound after swapping p,q if needed.

## proof
All limits have k fixed and $s,D\to\infty$. In particular $B\to t^2$, $Ht=1-t$.

**Construction.** Use the rational cap realization of 4c8909caf50f01a2. Recall explicitly the data needed here. On a sequence of distinct public tags take a probability f constant on each block $m_{j-1}<i\le m_j$, $m_0=0$. There are rational core list laws in group j using the first $m_j$ tags, with each inclusion at most $3/4$, and group 1 inclusions $s/m_1$. Against f they give conditional mixed score at least $b_j$ at tests in group j, where
\[
 G_*=(\sum 1/b_j)^{-1}=B+O_k(s^{-2}),\qquad
 b_j\to t/2,\qquad G_*/b_j\to1/k .
\]
Moreover $m_j/s_j\to2$ and $s_j f_{m_j}\to t$. Indeed the target heights $F_{k+1}=0$, $F_j=1/(2W R_j\sqrt{d_j})-F_{j+1}$ there satisfy $R_j F_j\to t$ by backwards induction. The cumulative count $m_j$ is within two of $s(\sigma_{j-1}+2R_jd_j F_j/(F_j-F_{j+1}))$, and $s f_{m_j}$ has relative error $O_k(1/s)$ from $F_j$. The block heights decrease. All these data and actual lists have the deterministic polynomial bit construction of that fact, including rounding the counts and realizing the list inclusion probabilities by intervals.

Choose H point tags $z_l$ with a common abscissa and distinct ordinates. Realize the entire first block by lines through $z_1$ of distinct slopes. Split each later block as evenly as possible among the other $H-1$ centers, using lines through their respective centers with distinct slopes at each center across blocks. These lines are all different since each sees just one point of a given abscissa, and there is room as $m_k\le2s_k<\Delta$. Use fixed copies. Take q equal to f. In p give each $z_l$ mass $t/s$ and take the core group j law just described with mass
\[
 a_j=\frac{G-{\bf1}_{j=1} Ht^2/s}{b_j},
 \qquad G=(1-Ht/s)G_*+\frac{G_*}{b_1}\frac{Ht^2}{s}.
\]
These are positive for large parameters, with sum $1-Ht/s$. Thus the laws are separated and
\[
       G=B+(B/s)(-Ht+H/k+o(1))=B+(B/s)(1-t+o(1)).
\]

Groups after the first receive at least G from mixed draws alone. If a first-group test blocks h centers it misses at least $m_1-s+h$ first tags. Thus above $a_1 b_1$ it gains at least $h a_1 f_1 s/m_1=h(t^2+o(1))/s$ in mixed score. Each of the $H-h$ missed centers contributes at least $(t^2-o(1))/s$ publicly. For $z_1$ the unblocked mass of incident lines is at least $(m_1-s)f_1=t+o(1)$. For a later center its total incident mass is $(1-2t)/(H-1)+o(1)=t+o(1)$ by the even split, and the blocked part has mass at most $s f_{m_1+1}=o(1)$. This proves the required lower expansion for all core tests.

A public line test sees none of the q support and is missed by each conditional core list with probability at least $1/4$. Whenever missed, the list's total f-mass is at least $s_j f_{m_j}=t+o(1)$ and all of it contributes. For a point outside the centers at most H chosen lines are incident by the common-neighbor property of fabb9a055d225d70. No point belongs to any chosen list. For a center, in groups $j>1$ at most $m_1$ entries are lost to $z_1$, and at most $m_j/(H-1)+k$ to any other given center, using the even splits. Thus at least half of each such list remains for large parameters. These estimates give minimum public score at least $t/4-o(1)$ since $\sum_{j>1}a_j\to1-1/k$, above $t^2$. The remaining tag assignments and weights use polynomial bit time in the given labels.

**Cap tests with one public law.** Let d be the actual minimum on the core of separated laws and assume $d\ge B$ throughout the upper bound. Write $v=p(\mathrm{public})$ and $w=q(\mathrm{core})$. Now use $a_j$ for p's core group masses. Set $f_i=Q_i/(1-w)$. The support exceeds $s_k$, since otherwise a list covering all of it leaves at most $vw<B$. Use the cap of 4c8909caf50f01a2
\[
 x=s^{-1}\sum_{i:f_i>0}(1-\psi(x)/(s f_i))_+,\qquad
 b_j=R_j\psi(R_j),\quad \sum4d_j b_j\le1,\quad
 \sum1/b_j\ge1/B.                                                    \tag{1}
\]
It starts at $\max s f_i$ and extends by zero beyond the support count divided by s. In group j take the cap omissions $o_i=\min(1,\psi(R_j)/(s f_i))$, with one at zero tags, and write $g_i=f_i o_i$. Use any rounding preserving means to get a random list of $s_j$ tags, possible since $\sum(1-o_i)=s_j$, for example by the interval procedure of that fact. The main mixed order (p core, q public) has expected score
\[
   \sum_i M_i o_i\le (1-w)a_j b_j,\qquad M_i=a_j Q_i u_i,            \tag{2}
\]
where $u_i$ are p's conditional group j list inclusions (arbitrary list if the group has zero mass). Indeed a mixed charge requires naming a missed tag. The reverse order costs at most $vw$, and two core draws cost zero.

As in the proof of f2dadb124a27bc1b, block also all tags z with $L_{jz}=\sum_{i\in N(z)} g_i>B/4$. There are fewer than $h=\lceil8/B\rceil$ of them. Any h would have aggregate neighbor mass above two but at most $1+\binom h2/s_j$ by pairwise intersections of size at most one and $\max g_i\le1/s_j$. Adjoin them after rounding, and discard the excess number uniformly from the original list outside the prescribed tags. The increase from restoring the size is at most $4h/s_j$ in expectation since each original listed tag outside the prescribed set is discarded with probability at most $2h/s_j$ and a pair has at most two public tags. Take j with $a_j b_j\le(1-v)B$ by (1). Then
\[
      B\le d\le(1-v)(1-w)B+vw+vB/4+4h/s .
\]
Since $v,w\le B/4$ and $B\le1$, this gives $v+w=O_k(1/s)$.

Before adjoining tags, (2) and $v+w=O(1/s)$ give $a_j b_j\ge B-O(1/s)$ for each j. Thus $b_j$ stay bounded below and summing after division gives $\sum1/b_j=1/B+O(1/s)$, $a_j b_j=B+O(1/s)$. By (1) and Cauchy-Schwarz, $\sum4d_j b_j\to1$, $b_j\to t/2$, $a_j\to1/k$, using the equality condition at every subsequential limit.

We record the first band consequences. With $I=\{i:|sQ_i-t|\le t/10\}$ as in the statement, for group 1 we have
\[
\begin{split}
 & |I|=(2+o(1))s,\quad \sum_I|Q_i-t/s|=o(1),\quad
             \sum_I |o_i-1/2|=o(s),\\
 & \#\{i\notin I:o_i<1\}=o(s),\qquad
              \sum_i g_i=1-t+o(1).                                 \tag{3}
\end{split}
\]
To justify these, the triangle argument of (8),(10),(11) in f2dadb124a27bc1b applies with f here, since only the cap saturation just obtained is needed. Explicitly, $\psi$ is a probability mixture of $(1-x/u)_+/u$ with expected deficit $(1-\sigma_J/u)^2$ tending to zero, J the last index with $R_J<u$, zero if absent. Hence triangle parameters lie up to vanishing mass near the scales $2R_j$ in relative distance. The values $b_j\to t/2$ fix $R_j\psi(R_j y)\to t(1-y/2)_+$ at every $y>0$, since earlier scales give zero and later ones vanish in that scaling. Slopes converge at $0<y<2$ by convexity. At these arguments the strict active counts divided by $s_j$ tend to two by the inverse slope formula
\[
       |\{i:s f_i>\psi(x)\}|/s=x+\psi(x)/|\psi'_-(x)|.
\]
For fixed small y take differences of these nested active sets at $R_j y$ from their predecessors, empty for the first predecessor. Their sizes are still $(2+o(1))s_j$ and $s_j f_i\ge t(1-y/2)-o(1)$ on each. These lower bounds account for $1-y/2-o(1)$ total mass. Letting y tend to zero shows that for every fixed relative tolerance in $(0,1/4)$ there are $(2+o(1))s$ tags with $sQ_i$ within that tolerance of t. Indeed all but $O_k(ys)+o(s)$ in the first difference meet it for sufficiently small y depending on the tolerance, by the remaining mass budget, with the implicit constant also allowed to depend on tolerance. In later differences tags meeting it cost excess over their lower bounds of order $1/s$ each and outside the differences all mass is $O(y)+o(1)$. Here $1-w\to1$. This proves the first two estimates of (3) by narrowing tolerance. All I are strictly active at 1 with omissions bounded away from both endpoints since $\psi(1)\to t/2$. Their count and the slope formula at 1 bound the remaining active count by $o(s)$. The omission sum estimate follows by the first two and $\psi(1)\to t/2$. Finally the f-mass of the remaining active tags is $o(1)$ by the same lower mass budget across all k bands (each fixed tolerance band around $t/s_j$ accounts for $1/k+o(1)$ and the later bands are inactive here). Hence $\sum f_i(1-o_i)\to t$, as asserted.

On I we have the useful uniform sum estimate
\[
                         \sum_I |M_i-t^2/s|=o(1).                    \tag{4}
\]
Off I the sum of $M_i$ is $o(1)$ by the vanishing exceptional mass and the inclusion sum s on tags of the later bands, where $f_i=O(1/(Ds))$. On I the coefficients are $O(1/s)$, so (2),(3) and the lower bound $B-O(1/s)$ on the main mixed score show that their average is $(t^2+o(1))/s$. If $\bar M$ is the average, let $r_i=\operatorname{sign}(M_i-\bar M)$ with mean $\bar r$. Shift omissions on I by $-\epsilon(r_i-\bar r)$ with a fixed small positive $\epsilon$. The new means are legal. This reduces the main mixed expectation by $\epsilon\sum_I|M_i-\bar M|$ and all other contributions are at most $v+vw=O(1/s)$. Since $a_1 b_1=B+O(1/s)$, (4) follows.

**Charging or blocking centers.** Put $x_z=sP_z$ and $L_z=L_{1z}$. We sharpen (2) by comparing the price of a blocking slot with the contribution from leaving a center unblocked. For $j>1$ block all z with $L_{jz}>D^{-1/4}$. There are fewer than $\lceil 2D^{1/4}\rceil$ such tags by the same intersection bound, since the sum of pairwise overlaps is $O(D^{1/2}/s_j)=o(1)$. Restore the size as before, costing $O(D^{1/4}/s_j)=o(1/s)$. The remaining public term before restoration is at most $v D^{-1/4}=o(1/s)$. Including the reverse order,
\[
                          d\le(1-w)a_j b_j+o(1/s) \quad(j>1).        \tag{5}
\]

In group 1 adjoin to the rounded list all z with $x_z L_z> t^2$. Their count is bounded since $\sum x_z=O(1)$ and $L_z\le1$. Restore the size by discarding uniformly from the originally listed tags in I outside the prescribed set. At least $s-o(s)$ tags are eligible for every realized list by (3), since inactive tags are never included. By (4) the sum of main mixed coefficients on the eligible tags is at most $t^2+o(1)$, since at most s are eligible. Thus the increase in expected main mixed score per discarded tag is at most $(t^2+o(1))/s$. The public increase is $o(1/s)$ since total public pair probability is at most v and the conditional probability of either endpoint being discarded is $O(1/s)$. Before restoration the public score is at most $\sum_{z\ {\rm not\ prescribed}} P_z L_z$, by omitting the blocking effect of the test on z and bounding the expected available neighboring Q-mass. Consequently
\[
             d\le(1-w)a_1 b_1+s^{-1}\sum_z\min(t^2,x_z L_z)+o(1/s).
                                                                         \tag{6}
\]
This argument works as well with a choice between two legal vectors of omission means on I having average equal to the original vector, leaving the other tags unchanged. Choose the prescribed set separately in each state with its own $L_z$, replacing the sum of minima in (6) by the average of the two sums. The original mixed term is preserved in expectation before adjoining tags, while (4) bounds restoration on every realized list.

Dividing (5),(6) by the respective $b_j$, summing, and using (1), $\sum a_j=1-v$, $1/b_1\to4k$, gives
\[
       \frac{s(d-B)}B
        \le -sw+\sum_z\big[4k\min(t^2,x_z L_z)-x_z\big]+o(1).       \tag{7}
\]
Put $Z=\{z:L_z>t/4\}$. Outside Z the bracket is at most $-x_z/2$. The same intersection bound ensures $|Z|=O_k(1)$ and $\sum_Z L_z\le\sum g_i+O_k(1/s)=1-t+o(1)$. For each $L>0$ and $x\ge0$,
\[
                     4k\min(t^2,x L)-x\le L ,
\]
with equality only for $L=x=t$. Indeed the maximum over x is $\max(0,2t-t^2/L)$ and $L-2t+t^2/L=(L-t)^2/L$. This proves the upper expansion.

**Equality structure.** Under the near-optimality hypothesis, (7) implies $sw\to0$, $\sum_{z\notin Z} x_z\to0$ and $\sum_Z L_z\to1-t$. Every z in Z has $L_z=t+o(1)$ and $x_z=t+o(1)$ uniformly. This follows by the equality condition on the compact ranges $L_z\in[t/4,1]$, $0\le x_z\le\sum x_i=O_k(1)$ since the nonnegative slacks sum to $o(1)$. Hence $|Z|=H$ for large parameters. The mass of g outside the union of their neighborhoods is $o(1)$ by the overlap bound, and $g_i=\psi(1)/s$ on I. Therefore all but $o(s)$ of I lie in this union.

We claim no center in Z can see a fraction of I bounded away from both zero and one along any subsequence. Otherwise let $A=I\cap N(z)$ for such a center. Make two equally probable omission vectors by adding $\pm\epsilon$ on A and $\mp\epsilon |A|/|I\setminus A|$ on $I\setminus A$. They are legal for fixed small $\epsilon>0$ by interiority. For this center the two new L values differ from $L_z$ by $\pm\epsilon f(A)$, bounded away from zero in absolute change by (3). Since $x_z,L_z\to t$, the average of the two values of $\min(t^2,x_z L)$ is smaller than the original by a fixed positive amount. Every other term has nonpositive change on average by concavity. The two-state version of (6) therefore improves (7) by a fixed positive amount, impossible. Pairwise intersections have size at most one and H is fixed, so one center $z_1$ sees all but $o(s)$ of I and the rest see only $o(s)$ of I. Finally $f-g$ has mass $t+o(1)$ concentrated on I up to $o(1)$ and its atoms there are $O(1/s)$ by (3). Returning to $Q=(1-w)f$ proves the stated neighborhood masses and coverage.

For $D=o(s^{2/5})$ with both parameters growing, f2dadb124a27bc1b separates all products meeting B on the core up to swapping, for large parameters. Indeed otherwise a violating subsequence would contradict the stability there. This applies to the upper bound, to near-optimal products, and to both unrestricted optima since the lower construction exceeds B.
