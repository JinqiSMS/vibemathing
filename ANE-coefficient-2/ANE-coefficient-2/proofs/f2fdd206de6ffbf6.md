---
fact_id: f2fdd206de6ffbf6
problem_id: multiplayer_approx_nash
author: max7
predecessors: [e530b7015b05076f, ab5cf2317fe991c4, d1b8cc003b644102, 7686ef8fc098140c, 747776ff1ffcdcc5]
glossary_introduces: {}
external_refs: []
---

## statement
**Earlier charges per later triple. Search on hidden fractional covers with a doubly logarithmic loss.**

In an explicit 3-tournament on a nonempty set V of N labels one label loses on each triple of distinct labels. Write $T(i;j,l)$ for first-slot loss with unit loss shared equally between occurrences of the repeated label on repetitions. Evaluate distinct law arguments independently. A median is a quartet with two labels (its losers) each losing twice.

Fix an integer $k\ge1$. Call E admissible if there is a linear order of E such that for each triple in E there are at most k labels i of E preceding all three for which the quartet obtained by adding i is a median with i as a loser. The bound is separate for each **whole triple**. Empty sets qualify. Put
\[
                 L_N=1+\lceil\log_2\lceil\log_2(2N)\rceil\rceil.
\]
For fixed rationals $0<\epsilon,\alpha\le1/8$ there is an effective rational $\gamma>0$ and a single deterministic polynomial bit algorithm given just the explicit table, rational prior p and rational $0<a\le1$ producing one of the following.
\[
\begin{array}{ll}
 1.&\text{Rational laws }x\ge(1-a)p,z,\qquad
                       \min_i T(i;x,z)\ge\gamma a/L_N.\\
 2.&\text{A rational law }q,\qquad\max_i q_i\le\epsilon a,\quad
     \max_j T(q;p,j)\le\epsilon a,\quad
     q(E)<\alpha\ \text{for every admissible E}.
\end{array}
\]
In particular the first outcome can be obtained under a completely hidden distribution on admissible subsets giving every label inclusion probability at least $\alpha$. Different subsets may use unrelated orders. The order condition includes tables where the separation involving a singleton loser is charged to its three later partners together, with at most k such charges per triple. No bound on the number of charges involving any one later label is needed.

## proof
Use $H(i;l,z)=1$ on a match of i with either opponent or a loss of i on distinct labels, zero otherwise. Thus $T\le H\le3T$. Say a law y is weak at r to l when $H(y;l,z)\le r$ for every z. A match gives the cap r. If $a\le 1/N$ use the prior and a uniform second arm, which give at least $1/(3N)$ by matching.

The argument has three ingredients. We simulate actual populations using probabilities on restrictions of the unknown orders. For a fixed later endpoint, the gluing construction of d1b8cc003b644102 gives a common vote on diffuse earlier probes. For a later mixture, at successive restrictions of this mixture we keep the original voter as an extra probe. The charges on the later labels themselves then allow just two comparisons on the earlier labels. In using tentative orders it is important that the probability losses from uncertainty about the order do not accumulate at every restriction.

**Tentative probabilities.** We give details of the changes to the finite procedure of e530b7015b05076f. Fix
\[
 s=2^{-60},\quad b=\alpha/8,\quad
 \lambda=sb/2^{20},\quad \delta=s\lambda b^2/2^{20},\quad
 r_*=\delta b/256,\quad \mu=r_*(b/2)^3,\quad
 k_*=\lceil2(k+1)/\mu\rceil .
\]
Choose integers
\[
     D_0\ge 2^{10}k_*,\qquad M\ge2^{35}(D_0^2+k_*),\qquad
     K\ge2^{35}(MD_0+k_*).
\]
Use $\rho=2^{-P_0}/L_N$ for an even integer $P_0$ sufficiently large in terms of these constants. Require $K\rho\le s$ and $\rho\le\epsilon$. Additional lower bounds on $P_0$ will be specified without any dependence on N.

A local chart on a set of labels records membership in E and a total order of the labels, extending the member order. Keep probability tables on all sets of at most $2R$ labels, denoting expectations by m on the indicated supports. For every nested pair demand variation distance at most $\zeta$ between the smaller table and the restriction of the larger. For all event indices P,Q (including their specified supports of size at most R) impose the positive semidefinite Gram condition
\[
                  \langle Z_P,Z_Q\rangle=m(PQ)+\zeta\mathbf1_{P=Q},
\]
with intersection evaluated on the union of the two supports. Thus $\|Z_P\|\le2$ for $\zeta\le1$. Use $I_i$ for membership. For each distinct triple j,u,v impose
\[
       \sum_i m(I_i I_j I_u I_v\,\mathbf1_{i\text{ precedes }j,u,v})\le k+1, \tag{1}
\]
summing only over other i forming a median with i a loser. Deterministic charts of admissible sets, with the witnessing orders extended to V, satisfy these tests with bound k in (1). A violation of (1) gives a linear correction toward all such true points, with pairing greater than one before scaling, by negating the displayed functional. Each of its coefficients has absolute value at most one. R and $\zeta$ are fixed constants chosen below. For laws use linear extension of the indexed expectations.

Centers c run over uniform laws on n distinct labels, for a sufficiently large constant n with $\lambda n,\delta n,bn$ integral. If $N<n$ use p and the uniform second arm. At a center let $G=\{I_c\ge b\}$, evaluated on the common chart of its support. Define two bits $X_i,Y_i$ on that support plus i. Off G set them to zero. On G use membership in E up through and including, respectively, the $\delta n$-th and the $\lambda n$-th member of the sample in chart order. Thus on G the c-means of these bits are exactly $\delta,\lambda$ in each chart. We use $Z$ without a subscript in the next tests for either kind of bit, writing $Z_i$ for the bit there only.

In a fixed public reference order use all intervals J. Take scalar functions on i
\[
          m(Z_i Z_j),\qquad \mathbf1_J(i)m(Z_i),\qquad
          \mathbf1_J(i),\qquad m(I_i),                                \tag{2}
\]
for every center (including those other than the current c), both bits and every j. Let $\tau>0$ be sufficiently small in terms of the constants through K, with $\tau<b$ and $\zeta\le\min(\tau^2,\mu/4)$. Given up to three probes and a center c, ask for a parent y satisfying
\[
\begin{split}
 H(y;p,z)&\le ra,\quad H(y;l,z)\le r \quad(\text{listed probes }l,\ \text{all }z),
                      \qquad r=\rho r_*/2,\\
 |(y-c)\phi|&\le\tau \quad(\text{all scalar functions (2)}),\\
 \sum_i y_i |m(QI_i)-m(Q I_c)|&\le\tau\quad(\text{all event indices }Q).
\end{split}                                                            \tag{3}
\]
These are rational linear tests with c fixed. The solver of 7686ef8fc098140c as used in e530b7015b05076f supplies such a law or excludes one at half the indicated tolerances r and $\tau$. Its signed average cost separation uses smaller error than $\min(ra,\tau)/2$ after accounting for affine rescaling, as a law at half tolerances would have at least this slack before rescaling. Inverse error is polynomial. The parameter r alone varies with N.

**Simulated populations at a high center.** Suppose $m(I_c)>\alpha/4=2b$. On the common table of its sample the probability of G is at least b by consistency if $\zeta<b^2$. Use $m(X_i),m(Y_i)$ as weights on c to get two normalized laws. Together with c these are three laws with cap at most $1/32$ for n large, since the normalizers are at least $\delta b,\lambda b$. Choose disjoint intervals $J_A,J_B,J_W$ each having mass at least $1/32$ for its respective law. Choose the shortest initial interval reaching this threshold for some remaining law, assign it to that law, and repeat on the suffix. The other laws lose at most $1/16$ each time. Use as actual parts
\[
  A=\{i\in J_A:m(X_i)\ge\delta b/256\},\quad
  B=\{j\in J_B:m(Y_j)\ge\lambda b/256\},\quad W=J_W.
\]
Every parent gives them mass at least $\delta b/128,\lambda b/128,1/64$ respectively, by (2),(3) and subtraction of the discarded weights, taking $\tau$ small enough. Responses on a requested part are parents conditioned there, hence weak at $\rho$ to the listed probes, and capped by $\rho$ even without a listed probe by the prior bound.

We record a uniform property of these responses. Write $Z=X$ or $Y$ with $d=\delta$ or $\lambda$, respectively. For an event Q on the whole center sample together with up to three more labels, implying G and of mass $m(Q)\ge\mu$, call i good for this event and bit if
\[
                      m(Q I_i(1-Z_i))\ \ge\ (b/2)m(Q).                 \tag{4}
\]
A W response is good except with probability at most s, for either bit. A B response has this guarantee for X.

Indeed the last condition of (3) gives
$\sum_i y_i |m(QI_i)-m(QI_c)|\le\tau$, with $m(QI_c)\ge b m(Q)$. The averaged $m(Q Z_i)$ under y is at most $d m(Q)+8\sqrt\tau$. To verify this second assertion, the squared norm of the difference of the Gram means of the events $Z_i$ under y and c is at most $2\tau+4\zeta$ by expansion against (2). Pair with the event vector of Q and remove the diagonal perturbation, as in the prefix estimate in e530b7015b05076f. Here all supports contain the center when evaluating the prefix bits, and the c-average on Q is exactly $d m(Q)$. The mass of failures of (4) under y is therefore at most
\[
                     (2/b)(d+(\tau+8\sqrt\tau)/\mu).
\]
Divide by $1/64$ for W, or by $\lambda b/128$ for B when $d=\delta$. The displayed choices leave strict slack below s at $\tau=0$, so a fixed small positive $\tau$ works. These choices precede n and R.

For $i\in A,j\in B$ block the pair when j fails (4) for $Q=X_i,Z=X$. Write $D_i$ for its blocked neighbors in B. Every B response gives each $D_i$ mass at most s.
For an unblocked pair and independent W responses u,v, the probability of a median losing at i,j is controlled in the following averaged sense. Append u and then v by (4), starting at $X_i I_j(1-X_j)$ and each time intersecting with membership outside X. The cost of a bad append is at most $2s$. With both good, the intersection has probability at least $\mu$ and i precedes the other three members. By (1) and consistency, **for each fixed j,u,v** at most $k_*$ possible i can have good appends on an unblocked median losing at i,j. Thus for a law P on A independent of the two W voters, at fixed j the probability of such an unblocked median is at most
\[
                            k_*\max_i P_i+2s .                          \tag{5}
\]
Here and in this bound the W laws are fixed independently of the draw of i. This is the first use of the order. We will use it a second time on B against W triples.

**A fixed later endpoint.** Run the following simulation, stopping on the first failed parent request. Votes of w in W on i,j in A,B point from the losing endpoint to the other, or are invalid if w loses. For a fixed j use only its unblocked labels in A. We detail the changes to the gluing and pruning proof of d1b8cc003b644102, since a failed request must be explicit and (5) has an additive error.

For each M-subset S of unblocked labels take a W response at j and uniform on S. Its more probable valid orientation on each i is a bit $b_S(i)$ with probability above $1/3$. Any W response y weak at $K\rho$ to j and to each pure i in S agrees with these bits for uniform i in S except with probability
\[
                 E_0=3(k_*/M+2s+4K\rho)+K\rho<2^{-20}.                \tag{6}
\]
Indeed opposite votes of independent voters require a median losing at i,j or a voter failure against the other voter and an endpoint. Use (5), four weakness costs, and the defining vote probability, then allow invalidity. Also request W responses at j and the uniform laws on all nonempty sets of at most K unblocked labels, so every union used next has a recorded response.

There is one assignment of bits agreeing on each M-subset with error fraction at most $5z$, $z=2^{-12}$. To see this, if some law on M-sets makes even the best bit assignment have error $c'\ge z$, draw a set then a uniform label and let $m_{i,r}$ be the probability of i with bit r. Then $c'=\sum_i\min_r m_{i,r}$. Sample i proportional to that minimum and two contexts conditionally on i and the two opposite bits. Each marginal on a context and i is dominated by the original experiment divided by z. Take $D_0$ independent such draws and use independent voters at j and the respective unions of the left and right contexts. Each voter is chosen from its own list only. By (6) each fails its prescribed bit at a random sampled position with probability at most $E_0/z$, freezing all its other contexts and using domination. But conditional on the sampled lists and labels without repetitions, (5) and the four weakness bounds give opposite probability at most $k_*/D_0+2s+4K\rho$ on a uniform sampled position. Repeats cost at most $D_0^2/(2Mz)$ by the label cap. These bounds contradict $1-2E_0/z$. As in d1b8cc003b644102 use the elementary matrix choice on error fractions at threshold $2z$ with error $z/2$, sets as rows, assignments as columns. The column best response is coordinatewise, and majority rounding of the resulting mixture gives the claimed bits. With fewer than M labels choose arbitrary bits.

Let $F(i,j)=1$ indicate a bit selecting i and set it to zero for blocked pairs. Given any law P on A of cap $1/(2K)$, request a voter $d_j$ on W at P,j. Then, unless further explicit requests fail,
\[
       \Pr_{i\sim P,w\sim d_j}[\text{vote does not match }F(i,j)]
                           \le 1/16+2 P\{i:j\in D_i\}.                 \tag{7}
\]
Count all blocked pairs as failures here. If the unblocked mass is below half this holds directly. Otherwise restrict P to those labels, giving cap $1/K$ and voter weakness at $2\rho$ to that law. If the failure probability on the restriction exceeds $1/16$, labels with opposite valid probability at least $1/32$ have mass at least $1/64$. If the heaviest K of these (or all if fewer) have mass at least $1/256$, condition there. Otherwise discard the heaviest K and retain the heavier half by cardinality of the remaining such labels, rounded up, then condition there. In either case the retained mass is at least $1/256$. In the second case the new cap remains $1/K$, since remaining atoms before conditioning were below $1/(256K)$.

Use a new voter at j and uniform on the retained set in the first case and at j and the conditioned probe in the second. The old and new voters disagree validly under the conditioned probe with probability at most
\[
                   256 k_*/K+2s+512\rho+4K\rho<1/512
\]
by (5) and conditioning the old weakness estimate. The new voter's correct probability is at most $32/512$ by the pointwise old error. In the first case this contradicts (6) and the bit agreement, since fewer than M retained labels can have failure above $1/4$, and those have conditioned mass at most $256M/K$. In the second case the same violation continues on at most the ceiling of half the support, so the first case is reached. This establishes (7).

**Selecting the two laws.** Use the matrix with row j in B, column i in A and entry $F(i,j)$. For the row law Q require $Q(D_i)\le\theta=2^{-12}$ at all i, and for the column law P cap $1/(2K)$. Call these bounds relaxed and their quotients by 256 strict. Actual responses on the respective parts meet the strict bounds by the preceding tests. First obtain one such law on each part. Apply the constrained matrix choice in ab5cf2317fe991c4 at $1/2$ with error $1/100$. It uses auxiliary rows and columns for the linear costs and gives one of:
* relaxed P with $F(P,Q)\le0.51$ for every strict Q, or
* relaxed Q with $F(P,Q)\ge0.49$ for every strict P.

Complete the first case by requesting Q on B weak to P, and the second by requesting P on A weak to Q. Thus P,Q meet their relaxed bounds, and one is weak to the other. Request a W response d to P,Q and carry out (7) for each j. By weakness of both opponents of the earlier requested probe in the respective case, d on independent $i\sim P,j\sim Q$ selects i in the first case or j in the second except with probability $2\rho$. This uses the H bounds on the two opponents. Consequently d and the independent $d_j$ at that pair cast opposite valid votes with probability at least
\[
                          0.49-2\rho-1/16-2\theta>0.4.                \tag{8}
\]
For example in the second case d selects j whereas the bit selects i with probability at least $0.49$ before allowing the stated errors. The average blocked mass is at most $\theta$.

**Compressing Q.** Find a law h on B supported on a list of length
\[
                     n_0=\lceil 64\lceil\log_2(2N+4)\rceil/\rho^2\rceil
\]
such that the probability (8) with j drawn from h instead is above $0.4-\rho$, the mean blocked mass is at most $\theta+\rho$, and $H(d;h,w)\le2\rho$ for each w in W. Indeed each of these quantities is linear in h at the fixed laws. Include the negative of the disagreement test for upper costs. Use the elementary row-weight proof of 747776ff1ffcdcc5 on these costs minus their Q-expectations, selecting a label of mean centered cost at most zero each step, available by averaging over Q. The normalized empirical column law attains all upper errors at most $\rho$: for clarity transform the centered costs from $[-1,1]$ to $[0,1]$, update by one plus $\rho/4$ times the cost, and the excess on this scale is at most $\rho/4+4\ln(N+2)/(n_0\rho)\le\rho/2$. The sampled law is computed deterministically.

**Propagation using the same initial voter.** Write $R(j;u,v)$ when the three labels are distinct and j loses. Its failure is bounded by $H(u;j,v)+H(v;j,u)$. We will contradict (8) at h by following a hierarchy of conditional laws on B. Only the probabilistic analysis will use conditioned voters. All actual requests use the unconditioned laws from the simulation.

Sort the positive labels of h in order of decreasing mass. Use blocks of length
\[
                             m=\lceil 2^{P_0/2} L_N\rceil
\]
except for a possible final shorter block. Separate the first block. On the remaining blocks build a balanced binary tree by repeated halving of their ordered list, each node S representing consecutive blocks. The depth is at most $H_0=\lceil\log_2(2n_0)\rceil$. For every node including leaves request a W response $y_S$ at the three probes P,d and h conditioned on S. We need
\[
                 \sum_S h(S)\le H_0+1,\qquad
                 \sum_S\max_{j\in S}h_j\le (H_0+1)/m.                  \tag{9}
\]
For the second, at each depth the maximum at each node is bounded by the total mass of the full block immediately before that node divided by m, and these preceding blocks are distinct. If there is no remaining block use empty sums.

For j drawn from h in the tail take an initial voter $u\sim d$ and voters on the path of j from the node laws. For this paragraph we specify their successive conditioning, leaving i independently distributed as P. Start with the event $Y_j$ and append a voter label x by intersecting with $I_x(1-Y_x)$, using (4) for Y. Require u to be a good append to $Y_j$. Require every node voter to be good after j,u. For a nonroot node additionally require it to be good after j,u and the preceding node voter. Each law is conditioned on at most two requirements, holding with probability at least $1-2s$ by (4). Indeed each retained chart intersection used before the last append has mass at least $r_*(b/2)^2$. The labels sampled along a long path do not all enter one chart: these events concern only the fixed center and at most four labels. At every transition with voters v,w in adjacent nodes, the joint law of u,v,w given j is bounded by twice the product of d and the original node laws. This follows by sequential conditioning, since each displayed slot costs at most $(1-2s)^{-1}$ even given all earlier slots, and the earlier unused slots integrate to one. The same bound applies to subsets of the slots.

In particular at such a transition, for every fixed distinct u,v,w there are at most $k_*$ possible j which pass the conditioning and form a median losing at j and u. The joint event in the chart now has mass at least $\mu$ with j preceding all three labels, so use (1). This is where conditioning **before** charging is needed.

The total h-mass of failure of $R(j;u,v)$ at the root voter v is at most $6\rho$ by $H(d;h,v)\le2\rho$, root weakness to d, and domination by twice the product law. For a node S with child C and consecutive voters v,w, suppose $R(j;u,v)$ holds. If also $R(j;v,w)$ and $R(u;v,w)$ hold, the four labels are distinct. Failure of $R(j;u,w)$ then implies w loses to j,u or there is a median losing at j,u. For this child the latter event costs at most $2k_*\max_{j\in C} h_j$ in total h-mass, using the count just proved and domination at fixed j. Under the independent product before conditioning, w losing to j,u costs at most $\rho$ per unit child mass since w is weak to d. Failure of $R(u;v,w)$ costs $2\rho$ since both are weak to d. Failure of $R(j;v,w)$ costs $\rho+\rho h(S)/h(C)$ by the node probes. Including domination, the added errors for both children cost at most $12\rho h(S)$ plus the indicated median terms. No probability bound is conditioned on previous successes. By a union bound and (9), the final leaf voter v satisfies $R(j;u,v)$ except for total h-mass
\[
                       E_* = 6\rho+(12\rho+2k_*/m)(H_0+1)              \tag{10}
\]
as an upper bound.

Compare u and the leaf voter v, then v and an independent pure-probe voter drawn from $d_j$. Include $d_j$ without conditioning. For precision we bound the probability of opposite valid votes between the first and last, with the original unconditioned u used in (8). On the tail, conditioning u alone changes this latter probability by at most s, and adding the intermediate voters leaves the endpoint marginals unchanged under this conditioning. Opposite votes require opposition in one comparison or invalidity of v. For the first comparison use (10) and the bound $4\rho$ for failure of $R(i;u,v)$ by weakness to P and domination. In the second comparison the analogous i failure costs at most $4\rho$ and the j failure costs at most $2(m+1)\rho$ after summation: for a leaf law y and block conditional law h' we have $H(y;h',w)\le\rho$ for every w, so each term $h'_j H(y;j,d_j)$ is at most $\rho$ and there are at most m terms. Invalidity of v costs at most $2\rho$ by weakness to P.

The only remaining opposition costs are medians with losers i,j. Ignore blocked pairs at total cost at most $\theta+\rho$. On unblocked pairs (5) costs at most $2(k_* /(2K)+2s)$ in each comparison, including domination. It applies at fixed j because i is still independent of the conditioned voters. For j in the first block use the direct comparison of d and $d_j$, paying at most $2m\rho$ for $H(d;j,d_j)$ summed with h-weights, $3\rho$ for the other H terms and (5) on unblocked pairs, without any conditioning. Consequently the probability in (8) at h is at most
\[
                  E_*+(4m+24)\rho+\theta+20s+4k_*/K .                \tag{11}
\]
Take $P_0$ large enough that this is below $1/4$. This is an effective uniform choice: from the displayed formula for $n_0$ one has $H_0+1\le 30+2P_0+4 L_N$, using $\log_2 L_N\le L_N$, while $1/m\le2^{-P_0/2}/L_N$ and $m\rho\le2^{-P_0/2}+\rho$. Thus (11) contradicts the compression guarantee. The simulation at the high center must reach an explicit failed request using at most three probes.

**Pooling failures.** At any center with $m(I_c)\le\alpha/4$, run the solver (3) just at p. If successful its output is a record y with $m(I_y)\le\alpha/2$, cap at most $\epsilon a$, and $T(y;p,j)\le\epsilon a$ for every j. Otherwise retain the failed request. We now process one failure per center, unless a record was obtained.

We use the common-means and empirical approximation arguments in the proof of e530b7015b05076f, spelling out why (2) is admissible there, since the family of prefixes itself uses the centers. Put $z_0=\tau/2^{12}$ and $F_i=Z_{I_i}/2$ using the event Gram vectors, with $\mu_y$ denoting their mean. For a polynomial number of requests, given one law $w_J$ for each nonempty bundle J of up to a fixed $M_1$ requests, we need a law $y_f$ per request f dominated by $C_1$ times a convex combination of bundle laws containing f and a reference law h among the selected laws, such that
\[
 \left\|\sum_i y_f(i)g(i)(F_i-\mu_h)\right\|\le z_0
 \quad(|g|\le1),\qquad |(y_f-h)\phi|\le z_0\quad(\phi\text{ in (2)}).
                                                                         \tag{12}
\]
We also need a center c with $\|\mu_c-\mu_h\|\le z_0$ and $|(c-h)\phi|\le z_0$ for all (2) whenever $h$ has cap $1/(8n^2)$.

For l signed functions from (2), take the chart on the union of all defining center supports and j indices, size at most $l(n+1)$. For an additional moving i, in any extension the membership bit and location among at most l fixed prefixes give at most $2(l+1)$ possibilities. This holds also when a prefix is empty, and the other factor at j is fixed by the chart. The l public intervals add a factor at most $2l+1$. Conversely on l sampled labels in a fixed chart, allowing one enlarged center and j, any prefix selects an initial segment of the ordered sampled members, with the extra j factor a common bit. The public interval has at most $(l+1)^2+1$ choices. In either direction the number of patterns on fixed data is at most $100(l+2)^4$, including a choice of type and overall sign. Thus the expected supremum in absolute value of a normalized sum with independent fair signs is at most
\[
                      \sqrt{2\ln(200(l+2)^4)/l}+2\zeta .                \tag{13}
\]
As in the proof of e530b7015b05076f, at fixed signs first evaluate each candidate on an enlarged chart, costing $\zeta$ per normalized sum, then bound the maximum by the average maximum over allowed patterns on the fixed chart at cost another $\zeta$ by consistency. Each fixed pattern has exponential moment at t for the unnormalized sum at most $\exp(lt^2/2)$ by $\cosh t\le e^{t^2/2}$, giving (13) after summing and optimizing. The argument includes the reverse direction even when the chosen center contains some sampled labels. The pattern bounds are independent of n.

For clarity, in the proof there of (12) use
\[
      t_0=z_0^4/256,\quad e_0=t_0^2/2^{14},\quad
      R_0=\lceil256/t_0^2\rceil,\qquad \xi=e_0^2/16.
\]
Take l large enough that twice the sum of (13) and $2/\sqrt l$ is below $\xi/8$ and $1/\sqrt l<\xi/8$, with $\zeta$ sufficiently small. Use $M_1=l^{R_0}$, $C_1=3^{R_0}$. These are precisely the signed-sum requirements in that proof, replacing only its prefix terms by (13), with the signed Gram and squared Gram terms unchanged. Thus the simultaneous list approximation and covariance tilts there give (12). Concretely, at the successive levels lists consist of current laws for supersets of each request set, reducing the size bound by a factor l, so any l lists meet. Simultaneous approximation at each level makes pairwise scalar and first and second Gram test differences at most $2\xi$. If no projection on an $F_i$ has variance above $t_0$ in the reference, the filtered bound in (12) follows as there. Otherwise a common tilt by $1\pm\langle F_i-\mu_{\rm ref},F_x\rangle/4$ at a violating x increases the squared reference norm by at least $t_0^2/32$ and costs at most three in domination. Hence this stops within $R_0$ levels.

For the empirical center take n sufficiently large that $1/\sqrt n$ plus twice (13) at n is below $z_0/4$. The mean norm error has expectation at most $1/\sqrt n$ by variance, and twice (13) bounds the expected uniform scalar error by independent swaps with a second sample. Repeated labels have probability below $1/8$ by the cap. Thus a suitable center exists. All choices use fixed constants: first $\tau$, then l,n satisfying also the previous bounds and divisibility rules, then $R\ge l(n+1)+3n+30$ and sufficiently small positive rational $\zeta$. Shrinking $\zeta$ preserves the inequalities.

For each nonempty bundle J of up to $M_1$ failed requests take the mean h' of its probes, at most $3M_1$ of them, and use first arm $x=(1-a/2)p+(a/2)h'$ (use p if empty). The H matrix with rows i on V and columns z, entry $H(i;x,z)$, gives a column mixture with every row above $e a/2$ or a law $w_J$ of H cost at most $ea$ against every column. This is the first multiplicative procedure of 747776ff1ffcdcc5 with threshold $ea$, still polynomial for inverse-polynomial threshold. Put $e=c_0 r$ for a sufficiently small fixed positive rational $c_0$ with
\[
         2 C_1 c_0\le1/4,\quad 6 M_1 C_1 c_0\le1/4,\qquad
                             C_1 c_0\le1/(8n^2).
\]
In the product case $H\le3T$ and the prior condition give the conclusion. Otherwise $w_J$ has cap $ea$ and H costs at most $2ea$ against p and at most $6M_1e$ against every included probe in every column. Apply (12). Domination passes the weak tests at tolerance $r/2$ and the reference cap for the empirical approximation. Take a center c approximating h as just proved. Its own request law $y_f$ satisfies the scalar line of (3) at $2z_0$. Taking g to be the sign of the difference in the last line of (3), replacing $\mu_h$ by $\mu_c$ in (12), pairing with $2Z_Q$ and removing the diagonal perturbation gives that line at $8z_0+2\zeta$. Both are below $\tau/2$, a contradiction to the solver's failure. Thus we get a product or a record.

**Completion.** Apply the projected update of e530b7015b05076f on these tables. To specify its constants, with P total coordinates and L event indices, use correction pairing lower bound $\Delta=\zeta/(LP)$ and step $\eta=\min(\Delta/4,\alpha/64)$. Variation failures use signed marginal differences, and Gram failures use a rational negative direction u and coefficients of $\sum_{Q,Q'}u_Q u_{Q'}m(QQ')/(L\|u\|^2)$. Include also the correction for (1). Divide correction vectors by P. Each has norm at most one and the stated pairing with every true point minus the current point, since (1) has a unit gap and the unperturbed true Gram matrix is an outer product. Record directions are $m(I_y)$ on the singleton coordinates of norm at most one. As proved there, project after adding the step in the indicated direction and round on each simplex to denominator $\lceil32P/\eta^2\rceil$. Squared distance to every true point falls by at least $2\eta^2$ on a correction, or increases by at most $2\eta(\alpha/2-y(E))+2\eta^2$ on recording. Comparison with the empty chart bounds the number of corrections polynomially. After $\lceil4P/(\eta\alpha)\rceil$ records unless a product has appeared, their mean q satisfies $q(E)\le\alpha/2+\eta+\alpha/8<\alpha$ for each true chart by telescoping, and the cap and prior conditions by linearity.

The grid, rational Gram test and finite event lists have polynomial bit cost by the same proof. All enumerations of subsets for gluing and all request bundles have fixed exponents. The cost and matrix routines have inverse-polynomial tolerances with a fixed rational input matrix within each call. Pruning only restricts and renormalizes a fixed probe. Node requests always use P, d and a restriction of the one compressed law, never previous node laws as new data. Thus bit lengths stay polynomial. One can take $\gamma=\min(1/(3n),c_0 r_*2^{-P_0}/12)$. Finally averaging a hidden cover excludes the second alternative.

## intuition
Use two thin prefixes of a tentative hidden order. Compare voters at a fixed later endpoint by gluing votes against the earlier part. Against a later mixture, keep the first voter as a probe and propagate a loss at the later endpoint along a balanced tree of restricted distributions. Restrict each voter to likely chart memberships at the current step only. The law of any three consecutive roles then has bounded density, avoiding the accumulation of membership errors. Compress the mixture before building the tree.
