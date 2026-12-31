---
fact_id: 2b13eb7dc5b8bf6e
problem_id: multiplayer_approx_nash
author: max7
predecessors: [d74df2d8980db4d1, 19b9462832b127c2, 638275a869c50ecf]
glossary_introduces: {}
external_refs: []
---

## statement
**A bounded clique number for the graph of pairs losing twice suffices. A criterion using partial orientations.**

On a nonempty finite set V of N labels, a 3-tournament chooses one loser per triple of distinct labels. Write $T(i;j,k)$ for loss at the first slot, sharing one unit equally among occurrences of the repeated label on repetitions, and evaluate laws independently. Call a four-set a median quartet if two of its labels each lose twice on the four triples. Form the simple graph E by joining any two labels which are the two losers of some median quartet.

Fix a positive integer h. The promise is that E has no clique of size $h+1$. There is a deterministic polynomial bit algorithm, with h fixed, which from the explicit table, a rational law p on V and rational $0<a\le1$ returns rational laws x,z with
\[
                x\ge (1-a)p,\qquad \min_i T(i;x,z)\ge \gamma_h a.
\]
One can take $\gamma_1=2^{-28}$ and, for $h\ge2$,
\[
     d_h=1/(256h),\quad K_h=64h/d_h^4,\quad u_h=1/(4096hK_h),
     \qquad \gamma_h=u_h\gamma_{h-1}/64 .
\]
The graph can have unbounded degree. No graph or orientation needs to be supplied here.

The same guarantee, using instead $\gamma'_1=u_1/64$ and $\gamma'_h=u_h\gamma'_{h-1}/64$ for $h\ge2$ (with the same formulas for $d_h,K_h,u_h$ also at $h=1$), holds for arbitrary tables supplied with a simple graph G of clique number at most h and a direction on each of its nonedges. It suffices that the following implication holds on every four distinct labels:
\[
 \begin{gathered}
 \{v,w\}\notin G,\qquad i\to v\to j,\qquad i\to w\to j,\qquad
              T(v;i,j)=T(w;i,j)=1\\
                 \Longrightarrow\quad T(i;v,w)+T(j;v,w)\ge1 .
 \end{gathered}
\]
Here arrows are only on nonedges. Both versions give a positive unordered level in 638275a869c50ecf, conditional on the corresponding promise on all calls.

## proof
We prove both versions simultaneously by induction. In the first version with $h=1$ apply d74df2d8980db4d1 since E is empty. In any other case put $d=d_h,\ K=K_h,\ u=u_h$ and let g be the constant from the previous index of the same version, taking $g=1$ at $h=1$ in the supplied version. Thus this step targets $aug/64$.

Use $H(i;j,k)=1$ if $i=j$ or $i=k$ or i is designated on distinct labels, and zero otherwise, with independent laws. Then $H/3\le T\le H$. If $a\le1/N$, take $x=p$ and z uniform, giving $1/(3N)$ by matching. For larger a the following matrix tests will be used. At any rational law r set $x=(1-a)p+a r$, $\lambda=aug/8$ and test $M_{ik}=H(i;x,k)$. As in d74df2d8980db4d1 we get the target or a law y with
\[
        H(y;r,k)\le ug/8\ \text{ for all k},\qquad \max_i y_i\le\lambda .       \tag{1}
\]
Indeed start all weights at one and take y proportional to the weights. If all column expectations are at most $\lambda$, (1) follows from nonnegativity and matching the column. Else take one column of mean above $\lambda$ and multiply each row weight by $1-M_{ik}/2$. In $L=\lceil16\lceil\log_2(2N)\rceil/\lambda\rceil$ such updates, the sum falls to at most $N\exp(-\lambda L/2)$. Each weight is at least two to the negative sum of its L entries by $1-t/2\ge2^{-t}$ for $0\le t\le1$. Thus on the uniform law of the selected columns all rows score more than $\lambda/2$ since $(\lambda/2-(\ln N)/L)/\ln2>\lambda/2$. This yields T score at least $\lambda/6$. The fixed-matrix updates and bit costs are polynomial for $1/a<N$ as products of polynomially many rationals. In particular we may run one preliminary test with r uniform on V, so the continuing case has a nonempty domain of y with atoms at most u.

**Obtaining the partial orientation in the first version.** Put $G=E$. Use (1) with r uniform on each set U of two or three labels to obtain voter laws $y_U$ unless already done. Thus $H(y_U;i,k)\le u$ on every $i\in U$ and arbitrary k. On a nonedge i,j in U a draw b from this law is a valid voter if distinct from i,j and surviving against them, of failure probability at most u. Direct a valid vote from the selected loser on i,j,b toward the other of i,j. For any two such sets containing i,j the probability of opposite valid votes of independent draws b,c is at most $4u$. Indeed the four labels are then distinct. If i and j both lose against b,c, they form the losing pair of a median quartet, impossible on a nonedge. At least one voter must lose against the other and one of i,j, an event of probability at most $4u$ by the separate column estimates. Thus directing the nonedge by the most probable valid vote at its pair set, of probability at least $(1-u)/2>1/3$, makes every set U containing the pair vote correctly except with probability at most $u+12u$ (compare independently with the pair voter). Fix deterministic tie rules throughout.

On a triple with all pairs nonedges a union bound gives an outside voter realizing all directions. If transitive in order i,j,k, that voter designates i twice and j once, so j cannot lose on the triple itself by $\{i,j\}\notin G$. Hence in the implication of the statement, naming the pivots so $v\to w$, both i and j surviving against v,w would force w to lose on i,v,w and v to lose on j,v,w by excluding the respective middles. With the two losses against i,j that makes v,w adjacent, a contradiction. We now have the required implication in both versions. In the first version the median graph of any induced subtournament is a subgraph of the induced G. The second version's implication is inherited simply by restricting all data.

**Counting nonedges.** For any weights $w_i\ge0$ on a set S with sum s,
\[
   \sum_{\substack{i,j\in S,\ i\ne j\\ \{i,j\}\notin G}} w_i w_j
                         \ \ge\  s^2/h-\sum_{i\in S} w_i^2.                   \tag{2}
\]
For the ordered edge sum of G, merge weights of any two nonadjacent positive vertices at the one with greater weighted neighbor sum. This does not decrease that edge sum since it is linear in those two weights jointly. Iterate until reaching a clique, of at most h positive weights, where the edge sum is at most $s^2-s^2/h$ by the sum of squares. This proves (2).

**Finding pivots or exceptional neighbors.** For a label v let $A_v,B_v$ be the in- and out-neighbors in the directed nonedges and $N_v$ its open G-neighborhood. Together with $\{v\}$ these partition V. For every y of cap u we construct a continuous law on tagged pivots. A pivot v tagged good must have
\[
           \min(y(A_v),y(B_v))\ge d,
\]
and a pivot v tagged bad must have $y(N_v)\ge1-8d$.

First fix any forbidden set W of at most $2K$ labels. Form a weighted tree starting from uniform positive weights w of sum one. If $w(W)\ge1/16$, halve on W and renormalize. Else if any singleton has mass at least $1/(16h)$, halve on that singleton and renormalize. Else choose a pivot $v\notin W$ with $w(A_v),w(B_v)\ge1/(16h)$. Indeed applying (2) to the deficient in-weight set of mass s, the internal directed mass is at least $(s^2/h-s/(16h))/2$, and at most $s/(16h)$. Thus $s\le3/16$, as for deficient out-weight, and the forbidden mass is below $1/16$. Use fixed orders in these choices.

At v put $m=\min(y(A_v),y(B_v))$, $M=\max(y(A_v),y(B_v))$ and let $[t]_0^1=\min(1,\max(0,t))$. Stop and output v as good with probability $e=[(m-d)/d]_0^1$ and as bad with probability $(1-e)f$, where $f=[(4d-M)/d]_0^1$. Positive bad probability gives $m<2d,\ M<4d$, so $y(N_v)>1-6d-u\ge1-8d$. Continue with the remaining probability $(1-e)(1-f)$ by halving the weights on the direction with smaller y-mass and renormalizing. On positive continuation $m<2d,\ M>3d$ and this direction is unique. Both continuations can be listed in the tree. Their probabilities, zero off the appropriate strict-order regions, are continuous since the probability of continuing vanishes at a tie.

For an update on a set U, the change of $\sum_{y_j>0}y_j\ln(y_j/w_j)$ equals $y(U)\ln2+\ln(1-w(U)/2)$. This divergence is nonnegative by $\ln t\le t-1$, initially at most $\ln N$. Every update has $w(U)\ge1/(16h)$ and $y(U)\le\max(2Ku,2d)\le1/(128h)$, hence decreases the divergence by at least $1/(64h)$. No path of $64h\lceil\log_2(2N)\rceil$ updates can be reached with positive probability. Truncating there, the output is a continuous law by finite sums of products of continuous probabilities. It avoids W and is supported along a single path for each y, because each continuation, if positive, has a unique child.

**Capping the pivot law.** Start a cumulative tagged measure at zero. At each of K rounds let $s_v$ be its current marginal masses ignoring the tags. Independently include v in W with probability $[2s_v-1]_0^1$. At most $2K$ coordinates can participate, since total mass so far is below K. Add the average of the tagged output laws for this W to the cumulative measure. The average uses all inclusion choices with their probabilities, with no random choice required. This is continuous in y by induction, since it is also the sum over all fixed sets W of size at most $2K$ weighted by their continuous probabilities. Marginal masses never exceed 2, since a coordinate already at least 1 is forbidden with probability one, and additions have mass one. Divide the final measure by K to give the continuous tagged law $P(y)$, with marginal r of cap $2/K$. For each y its support is contained in the tagged vertices of at most $K2^{2K}$ paths.

Enumerate all forbidden sets, their paths and unions of up to this last constant number of paths, allowing both tags at each pivot. All counts are polynomial in N for fixed h, since each tree has binary branching and depth $O_h(\log(2N))$. Its numerical weights are normalized powers of two with exponents bounded in absolute value by the depth. On any nonempty resulting set of size b, enumerate all probability laws of denominator $\lceil 2b/u\rceil$. This is polynomial since $b=O_h(\log(2N))$ and the weak composition count is at most $2^{b+\lceil 2b/u\rceil}$. Rounding down and distributing remaining units on distinct coordinates gives coordinate errors at most the reciprocal denominator, hence total variation at most $u/4$. The list $P_j$ therefore has a point within $u/2$ strictly of each $P(y)$, using total variation (half the sum of absolute differences).

**Recursing at net points.** Write $r_j$ for the marginal of $P_j$ and $b_j$ for its bad submeasure on V. Define
\[
               L_j=\{i:b_j(N_i)>(1-1/h)b_j(V)\}.
\]
If $b_j(V)=0$ this set is empty. If $L_j$ contained an h-clique, under normalized $b_j$ a union bound would give positive probability of a vertex adjacent to all h in G. This gives a larger clique since G has no loops. So $L_j$ has clique number at most $h-1$ and is empty for $h=1$. For each nonempty $L_j$, apply the inductive algorithm on it with a uniform prior and movement one, restricting the supplied graph and directions in the second version. In the first version use its own median graph, which has clique number at most $h-1$ as observed earlier. Extend the resulting laws $x_j^*,z_j^*$ by zero off $L_j$, so $T(i;x_j^*,z_j^*)\ge g$ on $L_j$. For empty $L_j$ use any two laws.

Apply (1) at $(r_j+x_j^*)/2$. Unless it succeeds we obtain $y_j$ of cap at most u with
\[
              H(y_j;r_j,k)\le ug/4\quad\text{for all }k,\qquad
                                  y_j(L_j)\le u/4 .                          \tag{3}
\]
The latter holds by $g y_j(L_j)\le H(y_j;x_j^*,z_j^*)\le ug/4$. The entire recursion has constant depth and polynomially many branches per level for fixed h. Subcalls use only restricted original data, uniform prior and movement one. Induction bounds their output bit lengths polynomially and thus all local matrix-test bit lengths and operation counts.

**Contradiction at a single reply.** If every test continues, take $y=\sum_j t_j y_j$ for a point t of the probability simplex on the list. Map t to the normalization of $((u/2-\operatorname{TV}(P_j,P(y)))_+)_j$, using positive parts. It is continuous since y has cap u and the covering property gives positive denominator. Take a fixed point by the finite simplex argument in d74df2d8980db4d1 (the barycentric subdivision proof in 19b9462832b127c2). No computation of it is needed. There write P for $P(y)$, r for its marginal, and b for its bad submeasure. Each active index has tagged total variation below $u/2$. In particular $H(y;r,k)\le ug/4+u/2\le u$ for all k by (3), since changing the marginal costs at most the tagged total variation.

Suppose $b(V)\ge1/2$. Let $L=\{i:b(N_i)>(1-1/(2h))b(V)\}$. By the bad-tag property and symmetry of G the y-average of $b(V)-b(N_i)$ is at most $8d b(V)$. Therefore $y(L)\ge1-16hd=15/16$. But $L\subseteq L_j$ for every active j since
\[
 b_j(N_i)-(1-1/h)b_j(V)
   \ \ge\ b(N_i)-(1-1/h)b(V)-u
   \ >\ b(V)/(2h)-u>0\qquad(i\in L).
\]
Indeed each tagged event changes by at most $u/2$. Thus $y(L)\le u/4$ by (3), a contradiction.

Consequently the good mass is at least $1/2$. Draw i,j independently from y and let $S_{ij}=\{v:i\to v\to j\}$. Then $\mathbb E r(S_{ij})\ge d^2/2$ by the two good direction weights. For independent pivots v,w from r, also independent of i,j, the probability they lie in $S_{ij}$ and are distinct and nonadjacent in G is at least
\[
            (\mathbb E r(S_{ij}))^2/h-2/K\ge d^4/(4h)-2/K
\]
by (2), nonnegative variance, and the cap. On that event the four labels are distinct (the two directions cannot be opposite on one pair), and the implication of the statement ensures
\[
               2-H(v;i,j)-H(w;i,j)+H(i;v,w)+H(j;v,w)\ge1.
\]
Off the event the expression remains nonnegative. Its expectation is at most $6u$ since $H(y;r,k)\le u$ for all k gives $H(r;y,y)\ge1-2u$ by the cyclic sum of H being at least one, and $H(y;r,r)\le u$. This is impossible by $K=64h/d^4$ and $u=1/(4096hK)$. The induction is complete.

At $a=1$ take $q=(x+z)/2$. As in d74df2d8980db4d1 the score $D_i(q)$ in 638275a869c50ecf is at least $T(i;x,z)/4$. Thus, if all its calls satisfy the applicable promise (with polynomial provision of any supplied data), for $\gamma$ equal to the respective constant divided by four take $h_*=\gamma/10^6,\ \tau=h_*^4,\ t=\tau^2/1000,\ c=2+t,\ m_0=\lceil1000/(t^2\tau)\rceil$. No such promise has been shown for general games.
