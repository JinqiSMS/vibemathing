---
fact_id: dd32d60ae80fac1b
problem_id: multiplayer_approx_nash
author: max7
predecessors: [00ada77ce914396c, b1f1074ae0964d9b, ab5cf2317fe991c4, 15071b8ab28f5787]
glossary_introduces: {}
external_refs: []
---

## statement
**Three possible pairs of losers on four disjoint parts. Hidden cut tests with growing independent laws.**

A 3-tournament on a nonempty set V of N labels designates a loser on each triple of distinct labels. Write $T(i;j,k)$ for first-slot loss, sharing a unit equally among occurrences of a repeated label on repetitions. Let H be one for a first-slot collision or a distinct loss in that slot and zero otherwise. Use independent draws for law arguments. A median is a quartet in which two labels each lose twice. Call these its losers. A law X is weak to U at tolerance r on E if $H(X;U,k)\le r$ for all $k\in E$.

Fix positive integers $C_0,J,d,h$, rationals $0<\beta,u,g,\kappa\le1$ and a positive rational $\chi$. With binary logs put
\[
 L=\lceil\log_2(2N)\rceil,\qquad K=2^{C_0\lceil\sqrt{L}\rceil},\qquad
 L_*=\lceil L^\chi\rceil,\qquad \sigma=2^{-96}.
\]
Keep these parameters fixed on subsets. A set is $\beta$-covered by a class if there is a law on its subsets in that class including each of its labels with probability at least $\beta$. Empty sets qualify.

At level zero take just the empty set. At every positive level E must admit the following family of tests.

1. A test uses up to six pairwise disjoint parts of E. Use names $A,B,C,D,F,G$ for these parts, allowing several names for the same part and requiring $A\ne B$. Choose $(W,R)=(C,D)$ or $(D,C)$. Use the five rows
\[
      (B,A,C,D),\quad(B,A,F,D),\quad(F,A,B,D),\qquad
      (W,B,G,R),\quad(G,B,W,R).                                      \tag{*}
\]
The first two positions in a row are the losers of an ordered median $(i,j,v,w)$. Call j the pivot.

2. Separately per test and row, prescribe exceptional sets in E for each position depending on the other three labels. Disregard an ordered median if one of its labels lies in the exceptional set prescribed there. For i,v,w the exceptional sets must be $\beta$-covered by the preceding level. For j use the following condition on its exceptional sets $S_f$ at $f=(i,v,w)$.

   Permit a hidden prefix-closed tree of lists of ordered triples of distinct labels of E. The lists have length at most $L_*$ and include the empty list. For each prefix of length below $L_*$ every nonempty subset of the rejected next triples has an occupied two-coordinate fiber of size less than K, where one fixes two positions and varies the third. Rejected means not extending that prefix in the tree. For each list in the tree, the union of its $S_f$ must be $\beta$-covered by the preceding level.

3. Draw $i,j,v,w$ independently from any four laws in the respective parts of the row, each with cap (maximum atom) at most $1/K$. Only test laws where one voter law (at v or w) is weak to at least one loser law, and the other voter law is weak to both loser laws and to the first voter law, all at $\kappa$ on E. Require the probability of a median with losers i,j not disregarded to be at most $\sigma$, with zero contribution from repetitions.

4. Every probability law on E of cap at most u gives mass at least g to every part of some test. The parts together have at most $(2s+2)^h$ membership patterns on any s labels, and labels have at most $(2s+2)^h$ patterns on any s parts, $s\ge1$. Count zero in both bounds. These trace conditions do not concern the prescriptions.

For fixed rational $0<\epsilon,\alpha\le1/8$ there is an effective rational $\gamma>0$ and a deterministic polynomial bit algorithm given only the explicit table, a rational prior p and rational $0<a\le1$. It returns either
\[
 \begin{split}
 &\text{rational laws } x\ge(1-a)p,z,\qquad\min_{i\in V}T(i;x,z)\ge \gamma a,\quad\text{or}\\
 &\text{a rational law q with }\quad \max_i q_i\le\min(\epsilon a,1/(JK^{16})),\\
 &\hspace{35mm}\max_k T(q;p,k)\le\epsilon a,\qquad q(E)<\alpha
                        \text{ for every level-d E}.
 \end{split}
\]
A hidden $\alpha$-cover by level-d sets suffices for the first outcome. At $a=1$ averaging the arms gives unordered score at least $\gamma/4$, meaning each label's atom plus the sum of mass products on unordered pairs making it lose on a distinct triple.

In particular at level one the following choices of tests are permitted, separately at each test. Only the indicated placements of the two losers and the laws of item 3 need be checked.

* On **four distinct parts** A,B,C,D, draw one from each. Impose the density bound only for the three possible pairs of losing parts along any specified path of length three or any specified triangle.
* On two parts take two labels in each and test just one loser in each.
* On three parts A,B,C in order test the losing pairs A,B and A,C on one A, one B and two C, and B,C on one B and three C.

Consequently the algorithm gives products, for example, if V has an unknown total order such that on every four successive disjoint intervals some three pairs of their positions forming a path of length three or a triangle have the density bounds on one draw per interval. No other quartets are needed in that example.

## proof
Use the stable parts of ab5cf2317fe991c4 and 15071b8ab28f5787, with the charge and merge method of b1f1074ae0964d9b. We give the changes in detail. We generate a binary tree of messages, inserting one threshold in A after completing the left child of each node. Each message in B is trained against the thresholds at its right turns. The choice between C and D for a decoder voter will be made according to the test. Switching voter parts at each merge is what permits four distinct parts.

Use $T\le H\le3T$. Unqualified weakness is on V. Write $\mathcal L(i,j,v)$ for the loser, treating assertions about it as false on repetitions. Put
\[
 G_U(j,X)=\Pr_{i\sim U,v\sim X}[\mathcal L(i,j,v)=i],
 \qquad G_U(Q,X)=\sum_j Q_jG_U(j,X).
\]
A point can stand for its law.

Induct on the level with arbitrary fixed smallness and cap parameters. At zero use the level-zero algorithm in 00ada77ce914396c with the stated cap and prior. In particular its repair has polynomial bit cost since $\log^2(2+aJK^{16})=O(\log(2N))$. We can take $a>1/N$ and N larger than all fixed effective cutoffs in the proof. Otherwise use p and the uniform second arm by matches, with coefficient at most the reciprocal of three times a suitably large fixed cutoff.

**Local tables and stable parts.** A type is an equality pattern of the six names and the choice of W,R. Let t count the types. Put
\[
 b_0=\alpha/8,\quad W_0=b_0(b_0g)^6/t,\quad
 k_0=(W_0/2)^4,\quad \Omega=2^{-80},\quad \rho=k_0\Omega/128,\quad
 s=2^{-128}\kappa\rho^2,\quad \nu=s2^{-32}.
\]
Use the following parameters for the merge and exception costs
\[
 \begin{gathered}
   d_0=2^{-12},\quad c_*=2^{-16},\quad
   \eta=k_0\Omega/2^{18},\quad \xi=\eta\Omega/4,\quad
   r_0=\xi/8,\quad \lambda_*=\xi^2 c_*/2^{16},\\
   B_0=2+\lceil4/\chi\rceil,\qquad b=2^{B_0},\qquad M_0=3b+16 .
 \end{gathered}
\]

Use all centers c uniform on n distinct labels with $1/n\le b_0u$, for sufficiently large constant n. Use c also as a query index. At each query allow one list of parts of each type, one part per distinct name class, possibly all empty. Require containment in E and disjointness of distinct parts. If $c(E)\ge b_0$, at least one type has every part of c-mass at least $b_0g$. Indeed at a true chart for a witnessing E, apply the family hypothesis to c conditioned on E. Set unused lists empty. Include both pattern catalogues from ab5cf2317fe991c4 for all the part indices (query, type, part). They record the patterns of all labels on a list of parts and all parts on a list of labels, including zero in each catalogue. Use the required polynomial bounds, projection consistency of catalogues inside a chart and presence of all visible patterns. The empty lists of parts add at most the already included zero trace.

Include bits for all prescriptions indexed by a query, type, row, position and the three arguments, evaluated on a label. At a true chart use the witnessing prescriptions, zero on unused lists, outside E and for repeated arguments of the prescribing triple. Denote the pivot bits evaluated at j by $A_f(j)$ where f is the ordered triple and the query, type and row are understood. Use $D_e(i)$ for any of the remaining prescription bits on a variable label i. For a row and quartet we can locally evaluate both the event of membership in the four specified parts and the event that this holds with an actual median in the specified roles not disregarded. Require no local verification of density, prefixes or covering. At true charts, globally chosen parts and prescriptions make these events correct.

Use probability simplices on local charts on at most $2R_0$ labels or queries in total, with the mass rule imposed whenever its full support and query are visible. Use separate membership simplices $I_i$ for E, nested variation tolerance $\zeta$ and the PSD test
\[
                    (m(PQ)+\zeta {\bf1}_{P=Q})_{P,Q}\succeq0
\]
on all events on at most $R_0$ indices with their supports, just as in ab5cf2317fe991c4. Here m is local expectation, using the union of the indicated supports in each product, and $m(I_i)$ on its separate simplex. At true charts use deterministic restrictions. Write $B_{f,i}$ for membership of i in part f with its query and type, and use law arguments by linear extension. All tables are of polynomial total size since the extra bits involve just one query and four labels and $R_0$ is fixed.

Use the scalar tests of ab5cf2317fe991c4 with integer depth $K_0$,
\[
     m(I_i),\qquad {\bf1}_S(i)m(B_{f,i} B_{f,j})^l
              \quad (0\le l\le K_0+2).
\]
S runs over intervals in a fixed public order, f over all parts and j over labels. A parent y at c and one supplied probe p' must have means on these tests within $\tau$ of c, weakness to p at $\tau a$ and to p' at $\tau$, nonpivot costs $\sum_i y_i m(D_e(i))\le\tau$ at every e, and cap $1/(J'K^{16})$. Add pivot tests below. On failure exclude simultaneous half bounds on the tested columns. This uses ordinary row weights as in b1f1074ae0964d9b, putting each signed scalar difference into two upper tests (entries may be shifted and scaled into $[0,1]$ with the same change to the comparison bound). At a violated bound use as gain the excess over the requested half-tolerance bound, rescaled to $[-1,1]$. The gap is inverse polynomial, including for $\tau a$, since $a>1/N$.

Here is the high-center consequence of the stable part proof in ab5cf2317fe991c4. If $m(I_c)>\alpha/4$ then on the common table on the query and the sample, for $\zeta<b_0^2$, the probability of $I_c\ge b_0$ is at least $b_0$. Thus for some type
\[
                  \mathbb E_m\prod_f B_{f,c}\ge W_0 ,
\]
where the product is over its distinct parts. For each such f use the stable reweighting $\pi_f$ of c with $M_f=B_{f,\pi_f}$, giving
\[
                  \mathbb E_m\prod_f M_f\ge W_0/2 .
\]
In particular the mean product of **any four** M factors, allowing repetitions, is at least $k_0$ by comparison with $(\prod_f M_f)^4$ and convexity.

We specify quantitatively how to use that proof. Put $\chi_0=\eta/2^{16}$, choose small variance threshold $v_0$, and $K_0=\lceil1024/(W_0v_0^2)\rceil$. The bad terminal mass in the variance splitting of each part is at most $9/(K_0v_0^2)$, so even for six independent choices the bad probability is below $W_0/2$. The weights $w_f$ for the successful choices are products of at most $K_0$ affine split fractions between $1/4$ and one. Choose $n\ge32\cdot4^{K_0}$, so each $\pi_f$ has cap at most $1/32$. The disjoint intervals $J_f$ of $\pi_f$-mass at least $1/32$ used in that proof can still be selected. Take the shortest prefix of the unused suffix reaching this threshold for any remaining law, assign it to that law and continue. At most $1/16$ is lost by any other law per step. The intervals are the actual sets used for computation, one for each distinct part.

For a parent y restrict and normalize using $w_f{\bf1}_{J_f}$. The tensor estimate (5) in the proof of ab5cf2317fe991c4 gives normalizing mass at least $m_0=4^{-K_0}/64$ and for the resulting law X
\[
   \sum_i X_i |m(P B_{f,i})-m(P M_f)|\le\chi_0                       \tag{1}
\]
for every event P on at most $R_0$ indices. This applies since the tests used for the estimate are exactly the scalar powers above. As there, one can take
\[
 e_*=\sqrt{2\tau+4(K_0+2)\zeta},\qquad
 e_*4^{K_0}\le1/64,\qquad
 \sqrt{2048\sqrt{v_0}+4096e_*4^{K_0}}+2\zeta\le\chi_0 .
\]
First take $v_0$ small with slack at zero $\tau,\zeta$, then $\tau$ small and $\zeta$ sufficiently small. We also require
\[
         \tau\le\epsilon,\qquad \tau/m_0\le\min(\chi_0,\nu/(8M_0)),
            \qquad J'\ge\max(J,256/m_0).
\]
Use a parent at the mean of up to $M_0$ requested probes rounded to TV error at most $\nu/(8M_0)$, with p for an empty list. A denominator $\lceil16NM_0/\nu\rceil$ suffices. Nonnegativity gives weakness of X at $\nu/4$ to every requested probe, cap $K^{-16}/256$ and each nonpivot cost at most $\chi_0$.

**Pivot tests.** For each fixed query, type and row put $a_f(j)=m(A_f(j))$ with f now a prescribing triple. Use the following property at bound $\lambda$ for a law x. A triple hits j at $a_f(j)\ge r_0$. For any list of up to $L_*$ product laws on triples, each factor of cap $K^{-16}$, draw one triple from each independently. Require
\[
                     \sum_j x_j\Pr[\text{j hit at least once}]\le\lambda . \tag{2}
\]
Impose (2) on the parent at $\lambda_p=m_0\lambda_*/16$ for all query, type and row choices. This uses the greedy pivot columns of b1f1074ae0964d9b with bound $u_p=r_0\lambda_p/8$. We recall the certificate.

On current candidate x, recursively select $L_*$ triple laws, using triple score $\sum_j x_j d_j {\bf1}_{a_f(j)\ge r_0}$ where $d_j$ is the probability j is not hit by the preceding choices. Take the largest attained threshold whose surviving triples after deleting all smaller occupied fibers, iterated, are nonempty. Here retain scores at or above the threshold and delete occupied two-coordinate fibers with fewer than $K^3$ entries. Use the uniform law on the final subtable. For large N the minimum threshold works, and every selected law has conditional atoms at most $K^{-3}$ given the other two positions, in all directions. If any allowed product has expected score z, its probability of score at least $z/2$ is at least $z/2$. Peeling at this threshold costs at most $3K^{-13}$ because a given fiber on two fixed positions can be removed only once and the third atom cap is $K^{-16}$. Thus the increase in covered x-mass is at least $z/2-3K^{-13}$.

If (2) fails at $\lambda_p$ and greedy coverage is below $\lambda_p/4$, some product has score at least $3\lambda_p/(4L_*)$ by the union bound for newly covered mass. Therefore final greedy coverage is at least $\lambda_p/4$ for large N. Let $c_{jf}$ be the probability that f is the first draw hitting j, summing over times, with no assignment if there is no hit. Freeze the coefficients and test the column
\[
                            D(j)=\sum_f c_{jf}a_f(j).
\]
It has x-mean at least $r_0$ times the final coverage. If its mean exceeds $u_p$, use it for a row update with the half bound $u_p/2$. Otherwise (2) is certified. Keep the exact columns for each failed request. The computation of the first-hit probabilities uses only products and sums over polynomially many uniform draws with denominators at most $N^3$ per step, so the column bits are bounded independently of x.

At true local tables, for any y assigning at most z to every accepted union of the given tree, the corresponding column has
\[
                           D(y)\le z+3L_*K^{-2}.                       \tag{3}
\]
Indeed ignore draws with repetitions or outside E as these have true zero pivot bits. Given an accepted prefix, its rejected triples can be peeled by deleting occupied fibers of size below K. Their probability at the next draw is at most $3K^{-2}$ by its conditional cap and independence, so the probability of any rejection is at most $3L_*K^{-2}$. With none, all contributions to the first-hit assignments are in the union of charges of an accepted list. This proves (3) with the assignments from the current tables, regardless of the hit events in the true chart.

**Laws on the parts.** In the selected type at the center, call j in an actual part f good if, for every row having that pivot part, with other part indices $o,l,t'$,
\[
                       \mathbb E_m B_{f,j}M_oM_lM_{t'}\ge k_0/2        \tag{4}
\]
on the common query and sample enlarged by j. All restricted parent laws X on f above put at least half their mass on good labels. For each row, the mean absolute error replacing $B_{f,j}$ by $M_f$ there is at most $\chi_0+4\zeta$ by (1) with the product of M factors as a $[0,1]$ filter, using its level-set decomposition and projection to the common table. This is estimate (3) in the proof of 15071b8ab28f5787. Take $R_0>n+10$ and $\zeta\le\eta/2^{16}$. The four-factor lower bound and a union bound over the five rows give the claim.

Call a law on f relaxed if it is supported on its good actual labels, has cap $K^{-16}$, has (1) and all nonpivot costs at tolerance $\eta$, and satisfies (2) at $\lambda_*$ for all the indices. These conditions are convex. By the preceding parent construction followed by restriction to good labels we obtain a relaxed response on any part weak to the requested probes at $\nu$, or fail on a single rounded parent request. For (2) use domination by $2/m_0$ times the parent. All the stable choices are fixed throughout the simulation at the center.

**Checking medians.** For one row, use laws U,Q,X,Z in the specified parts of i,j,v,w. Suppose U,X,Z are relaxed and Q is supported on good actual labels of its part with cap $K^{-12}$. Require the weak conditions in item 3 on V at s. Suppose also
\[
                    \mathbb E_{i,j,v,w}a_{(i,v,w)}(j)\le \xi.         \tag{5}
\]
This is automatic when Q is relaxed by (2) on one product, since $r_0+\lambda_*\le\xi$. We can require that the **actual** median probability with these losers, without disregards, is at most $\Omega$, or issue a correction against every true chart.

For a violation restrict Q to the labels with conditional probability of such a median given j at least $\Omega/2$, and normalize to $Q'$. This costs a factor at most $2/\Omega$, hence gives cap at most $K^{-10}$ at large N. On the local table on the query and the four draws take the probability of correct part membership with an indicated median not disregarded, minus $\sigma$ times the probability of correct part membership. Average under $U,Q',X,Z$. This is a linear test. At a true chart its value is at most $\rho$. Indeed restrict the laws to their respective hidden parts. If a retained mass is below $\rho$ this bounds the positive term. Otherwise all normalized caps are at most $1/K$ and the column costs on E are at most $2s/(\Omega\rho^2)\le\kappa$ after both restrictions. Thus the defining density test applies.

At the current tables we give a lower bound. First drop the disregards at cost at most $4\eta+8\zeta$ by (5), $2\xi/\Omega\le\eta$, the nonpivot costs at each fixed other triple and variation. Enlarge to the common sample table and replace the part bits of i,v,w by their respective M factors one by one, retaining any scalar median filter on the original draws. This costs at most $3\eta+14\zeta$ in each of the positive and unsigned membership terms. Indeed fix the other labels, and apply (1) with the product of the other part bits and already substituted factors, using level sets for a bounded factor. The scalar filter is bounded by one, even after averaging any eliminated draws. Projection and lifting of each expectation costs at most $4\zeta$ per replacement and the initial and final common-table changes cost at most $2\zeta$. This is the replacement estimate of 15071b8ab28f5787 with the same constant number of supports. The resulting value is at least $(\Omega/2-\sigma)k_0/2$ by conditioning on j and (4). We obtain the gap
\[
                  \text{current value}>k_0\Omega/8,\qquad
                  \text{true value}\le\rho,                          \tag{6}
\]
which follows by subtracting the indicated costs.

**Transfer alternating between helper parts.** Work subject to the exits of a failed parent request or a separating correction. Consider two rows
\[
                     (I,J_1,I',D_1),\qquad (I',J_1,I,D_1).           \tag{7}
\]
All the following laws are relaxed in their parts unless described as filtered. Take a finite list $Q_r$ on $J_1$ with probabilities $\pi_r$, Y on I weak to $\bar Q=\sum\pi_rQ_r$ at $\nu$ and $X_r$ on $D_1$ weak to Y and $Q_r$ at $\nu$. The conclusion needed is
\[
                          \sum_r\pi_r H(Y;Q_r,X_r)\le d_0.           \tag{8}
\]
We adapt the forward merge of b1f1074ae0964d9b to (7).

Suppose (8) fails. In each component restrict to $G_Y(j,X_r)\ge c_*$ and discard components keeping fraction below $c_*$. Total retained mass is at least $d_0-2K^{-16}-2c_*\ge d_0/2$, since the two first-slot match possibilities are bounded by the cap of Y. Use normalized survivors $q_r$, with cap $K^{-16}/c_*$ and $X_r$ weak to them at $\nu/c_*$. In the mixture of these laws with weights proportional to retained masses, Y is weak at $2\nu/d_0$.

Let $M=b^m$ be the least such power at least $256s^{-2} L$. Then $M=O(L)$ and for large N
\[
                  2^{m+12}/(c_*\xi)<L_*,\qquad 2^{m+1}/c_*<K^4,      \tag{9}
\]
since $2^m=M^{1/B_0}$. Select M components with replacement so Y is weak at $s/2$ to their equal mixture of $q_r$. As in b1f1074ae0964d9b, for each k center $H(Y;q_r,k)$ by its retained-mixture mean obtaining $Z_k(r)$. In independent selections minimize conditional expectations successively for the sum over k of
\[
                   (2N)^{-1}\prod_{l=1}^M(1+(s/8)Z_k(r_l)).
\]
The initial mean is $1/2$, and an upward deviation above $s/4$ in an empirical column makes its term at least one by $\ln(1+x)\ge x-x^2$ for $|x|\le1/2$ and the choice of M. All calculations are rational by independence.

Use the selected occurrences as leaves of the complete b-ary tree. Each starts with $q_r/M$ and witness $X_r$, minus any permanent exclusions of labels at this leaf. Initially there are none. We will ensure at least half of each $q_r$ remains at each restart. At height h carry nonnegative masses, retaining their leaf origins, of total at least $2^{-h-1}$, and each leaf contributing positively contributes at least $2^{-m-8}/M$. The normalized aggregate is $Q^{(h)}$. A common helper U, initially Y, is weak to it at s and belongs to I at even heights and $I'$ at odd heights. A nonempty node has its normalized law q of cap at most $2^{h+1}K^{-16}/c_*$ supported on good labels of $J_1$. Its witness X in $D_1$ is weak to q and U at s and
\[
                         G_U(j,X)\ge c_* \quad (q_j>0).              \tag{10}
\]
These claims hold initially by half retention and $2\nu/c_*\le s$.

Write $I_0,I_1$ for current and next helper parts. Obtain a common response $U'$ on $I_1$ to U and $Q^{(h)}$. At each nonempty child obtain an **additional voter** V' on $I_1$ by a response to $U,q,X$. At each parent with nonempty children obtain Z on $D_1$ by a response to $U,U'$ and $q,X,V'$ from every nonempty child, at most $3b+2$ probes. Draw a child by current mass, then $j\sim q,w\sim Z$ independently at that child. Set $g_j(w)=G_U(j,w),\ g'_j(w)=G_{U'}(j,w)$. We claim, unless a restart occurs for (5),
\[
  \mathbb E(c_*-g_j(w))_+\le2\Omega+12s,\qquad
  \mathbb E[g_j(w)(1-g'_j(w))]\le\Omega+6s+K^{-16}.                 \tag{11}
\]

For the first inequality compare X to V' and V' to Z, with the same independent $i\sim U,j\sim q$ and independent votes given the child. For either comparison the probability the first voter gives i and the second does not is at most $\Omega+5s$. When the first bit is one the pair is distinct, and invalidity of the second voter costs at most s by weakness to U, including matches. Opposite valid votes imply a median with losers i,j unless one of the voters loses to the other and i or j, costing at most $4s$ by weakness to U and q. Both checks use the one row $(I_0,J_1,I_1,D_1)$, since in the first comparison V' is trained also to X and in the second Z is trained also to V'. By (10) the positive deficit at given j,w is bounded by the probability that X gives i and w does not, averaging over X and i. The two comparisons prove the first estimate.

For the second, draw independent $i\sim U,i'\sim U'$ given the child,j,w. The event for the product is that $\mathcal L(i,j,w)=i$ and $\mathcal L(i',j,w)=i'$ fails. The triple $i,i',j$ loses at j except at average cost $2s$ by weakness to the aggregate on both helpers, with each other as last law. The triple $i,i',w$ loses at i except at cost $2s$ by weakness to U of $U'$ and Z. These pairs of H charges also count repetitions. Invalidity of w at $i',j$ and coincidence $i'=j$ cost at most $s+K^{-16}$. With the preceding conditions w gives j there. The four labels are distinct and give a median with losers i,j. Use the **same** row as before, with $U',Z$ as voters, since $U'$ is weak to U and Z to $U,q,U'$. This proves (11).

The probability of $g<c_*/2$ is at most $2(2\Omega+12s)/c_*$. The contribution to $\mathbb E(1-g')$ on the complement is at most $2(\Omega+6s+K^{-16})/c_*$. Thus $\mathbb E(1-g')<1/64$. Pool child masses at each parent and delete labels with $G_{U'}(j,Z)<c_*$, losing less than $1/32$ in relative total. Delete the remaining contribution of any leaf below the stated leaf cutoff, losing at most $2^{-m-8}$ in absolute mass, below $1/64$ in relative mass. Discard each parent retaining less than half its input mass, costing at most the other deletions together. This leaves more than half the aggregate. Every normalized surviving parent is bounded by twice its normalized input, and likewise for the aggregate. Thus all invariants hold at the next height with witness Z and helper $U'$, by the response bounds and (9).

For completeness, if (5) fails, the three nonpivot laws at the check give a product F of caps $K^{-16}$. The labels with hit probability at least $r_0$ under F have q-mass at least $\xi/2$, by the definition of hits and $2r_0+\xi/2<\xi$. Some contributing leaf gives this fraction to them conditionally. Exclude those labels permanently at that leaf alone and restart the merge. By the leaf cutoff at least $2^{-m-9}\xi c_*$ of the original $Q_r$ is newly excluded. By (9) each leaf can cause fewer than $L_*$ restarts. It has at most two rows in (7). For each one, (2) applies to the sequence of products that gave exclusions there, since for a fixed realized list a label excluded by it has hit probability at least $r_0$ in its independent experiment. Hence permanent exclusions cost at most $2\lambda_*/r_0<c_*/2$ under $Q_r$, establishing half retention inductively. The total restarts are polynomial. At height m the final helper is weak to the nonempty root law at s, impossible since (10) gives mean loss at least $c_*$. This proves (8).

**A threshold per prefix.** Set $D_*=4L$. Process the complete binary tree of depth $D_*$ from left to right. Its leaves are messages in B, each specified by an equal mixture of one or more relaxed component laws in B. Immediately after the left child of a node is complete, insert a threshold P by a response on A weak to the mean of the messages in that child. The right child is then processed. Every call uses only earlier information.

At each message list its ancestor thresholds $P_1,\ldots,P_n$ at right turns. For an empty list take any response on B. Otherwise start unit weights on these n thresholds and run $J_*=2048\lceil\log_2(2n)\rceil$ rounds. At normalized weights $\pi_i$ obtain a B response U to $\sum_i\pi_i P_i$. For each i take a D response $X_i$ to $U,P_i$, and set the cost
\[
                             x_i=H(U;P_i,X_i).
\]
Here and below the part name D is separate from the pivot column notation. By (8) using $(B,A,F,D),(F,A,B,D)$ we can certify $\sum_i\pi_i x_i\le d_0$. Multiply weights by $1+x_i$. The final log total is at most $\ln n+J_*d_0$ so every threshold's mean cost is at most $2\ln(n)/J_*+2d_0<1/128$ by $\ln(1+x)\ge x/2$ on $[0,1]$. Use the list of U's as components of the message and remember their voters for each threshold.

At a node with threshold P, let $\bar Q$ be the mean of the right messages, written as a mixture of their B components $Q_l$ with weights $\pi_l$ (uniform messages, then uniform component). Their stored D voters $X_l$ at P satisfy
\[
                     \sum_l\pi_l H(Q_l;P,X_l)<1/128.                 \tag{12}
\]
Take one W response Y to $P,\bar Q$. Obtain an R response $Z_l$ to $P,Q_l,Y,X_l$. Then by (8) with $(W,B,G,R),(G,B,W,R)$,
\[
                         \sum_l\pi_l H(Y;Q_l,Z_l)\le d_0 .           \tag{13}
\]

We compare votes on $i\sim Q_l,j\sim P$ at the row $(B,A,C,D)$. The probability the first label loses in a distinct triple with $X_l$ differs from that with $Z_l$ by at most $2\Omega+12\nu$. If R is the C name in the selected permutation, compare directly. If R is D, use an additional C response to $P,Q_l,X_l,Z_l$ between them and compare twice. In each comparison a later voter is weak to both endpoints and the earlier voter. The invalidities cost at most $2\nu$ by weakness to P when the endpoints are distinct, and on repeated endpoints the two bits are zero. Opposite valid votes cost at most $\Omega+4\nu$ by the four voter losses as in (11). This works also when part names coincide.

Compare Y to $Z_l$ in the same row. Here Y is weak to P, sufficient for the required older voter and the invalidity bound. The four voter losses cost at most $3\nu+H(Y;Q_l,Z_l)$. Thus (12),(13) imply
\[
                     G_{\bar Q}(P,Y)\le1/128+3\Omega+17\nu+d_0 .
\]
By weakness of Y to P and the endpoint cap, $G_P(\bar Q,Y)\ge 1-1/128-3\Omega-18\nu-d_0-K^{-16}>15/16$. For the mean of the left messages $Q'$ we have $G_P(Q',Y)\le\nu$ simply by the threshold's weakness. This comparison is why there is no second row with pivot B needed at the first pair of endpoint parts.

A uniform message sends one label j drawn from its law. Given each true prefix, use the threshold and voter at that node and predict the next bit is one with probability $G_P(j,Y)$. The mean bit error is at most $1/16$. This is impossible by the argument of 00ada77ce914396c. In detail, replace the prediction probability x by $1/8+3x/4$. If the original error probability on a bit was e, the base-two log probability now given to the correct bit is at least $(1-e)\log_2(7/8)+e\log_2(1/8)$ by concavity. Thus its mean is at least $-1/2$. The path products of the modified probabilities give a distribution $p_j$ on messages for each label. On the uniform message m and its label j we get
\[
               2^{-D_*/2}\le\mathbb E p_j(m)\le N\,2^{-D_*}
\]
by concavity of log and because summing $p_j(m)$ over m gives one for each j. This contradicts $D_*=4L$. All nodes and messages number polynomially many. Thus a high center produces a failed parent request or a correction.

**Pooling and projection.** At a center with $m(I_c)\le\alpha/4$ try a parent at p. Success gives a record y with $m(I_y)\le\alpha/2$ by scalar matching, cap at most $\epsilon a$ by the column match and at most $1/(JK^{16})$, and the required prior bound. Take $\tau\le\alpha/4$. Unless a correction or record was found, every center now has a failed parent request.

We use the two scalar approximation assertions following (3) in the proof of ab5cf2317fe991c4. For sufficiently large fixed $L_1,n$ and small $\zeta$, given any finite lists of laws where any at most $L_1$ lists share an element, one can select mixtures in the respective lists with pairwise scalar differences at most $\tau/8$. Also any law of cap $1/(8n^2)$ has a center within $\tau/8$ on all scalar tests. These use only the two trace bounds, variation and the power bound. For clarity the signed empirical averages on $l$ chosen scalar functions, uniform over labels, or on l chosen labels, uniform over functions, have expected supremum absolute value at most
\[
            \sqrt{2\ln(2P(l))/l}+2(K_0+2)\zeta
\]
for a fixed polynomial P by those catalogue arguments. The fixed functions use one part index and one j each, and the reverse calculation adjoins one query and one j. Extra bits are immaterial since no scalar test uses them. The number of names and types is fixed and zero traces are included. Use $R_0\ge 2L_1+2n+30$. Thus the parameters can be set in the order $v_0,K_0,\tau,L_1,n,R_0,\zeta$, then increase the fixed N cutoff as necessary.

For every nonempty bundle of up to $L_1$ failed requests let l denote the mean of their rounded probes. Call the preceding level with cap parameter $2J'$, prior $(1-a/2)p+(a/2)l$, movement $a/2$ and both smallness parameters equal to a fixed rational e with
\[
 0<e\le\min(1/8,1/(8n^2)),\qquad
 27L_1 e\le\tau/8,\qquad e/\beta\le\min(\tau/16,u_p/32).
\]
A product gives the first-arm floor because $(1-a/2)^2\ge1-a$, with half the preceding coefficient. Otherwise the bundle law y meets the ordinary parent half cap and weakness requirements of the included requests by nonnegativity and $H\le3T$. For every true chart, y gives mass at most $e/\beta$ to each nonpivot exception and each accepted pivot union by averaging its cover. Thus if any current nonpivot cost exceeds $\tau/8$ this gives a linear correction with gap $\tau/16$. If any stored pivot column has mean above $u_p/8$, this gives a linear correction with gap at least $u_p/16$ by (3) and $3L_*K^{-2}\le u_p/32$ at large N. These tests use coefficients of total absolute sum at most one before expanding the local expectations into simplex entries.

Otherwise give each request all the bundle laws from bundles including that request. The lists have the intersection property. Use the scalar approximation to choose one mixture per request. Approximate one reference mixture by a center, using the cap. The mixture for that center satisfies its scalar bounds within $\tau/4$ and all other half bounds including its stored columns, contradicting the failed row test. This part only uses existence of the mixtures.

Finish by the projection of ab5cf2317fe991c4. With P the number of simplex coordinates and l the Gram size, take pairing lower bound
\[
 \Delta_0=P^{-1}\min(\zeta/l,\tau/16,u_p/16,k_0\Omega/32)
\]
for correction directions of norm at most one toward every true chart. Indeed the variation and Gram corrections of that proof apply unchanged. The other corrections above are linear with each simplex coefficient bounded by one in absolute value, since (6) uses a weighted average of differences of two event indicators with factor $\sigma$ on the second one, and the pivot coefficients use at most one first hit per label. Divide directions by P. As in the cited projection use step $a_0=\min(\Delta_0/4,\alpha/64)$, project onto each simplex and round there to denominator $\lceil32P/a_0^2\rceil$. Every correction decreases squared distance to each true chart by at least $2a_0^2$. With a low record y instead move against $m(I_y)$ on the separate membership simplices. The change in squared distance is at most $2a_0(\alpha/2-y(E))+2a_0^2$. These estimates follow by expanding the square, using that simplex projection cannot increase the distance and that rounding costs at most $a_0^2/4$ in squared distance. The empty true chart bounds the total number of corrections polynomially. After $\lceil4P/(a_0\alpha)\rceil$ records their mean satisfies all the required bounds, by telescoping from initial squared distance at most P.

For the bit bounds, local supports, n, the scalar powers, the bundle exponent and the number of induction levels are fixed. The rational PSD test and projections use the bit bounds of ab5cf2317fe991c4, with polynomial dimensions and the fixed projection grids. The new density tests and all pivot costs use rational table entries. Requests return laws obtained using fixed center data and rounded probes, so bit lengths are bounded independently of earlier calls, including after restriction and normalization. The tree of messages has polynomial size, each message a mean of at most polynomially many response laws, and threshold weights are products of polynomially many rational factors of polynomial bit size. The forward merges retain sums of restrictions of the original M scaled leaf laws, allowing polynomial bit size under any deletions. The number of restarts is at most $M L_*$. The bit time is polynomial throughout. The coefficient is effective by induction, halving a preceding coefficient and taking the minimum with the fixed cutoff guarantees.

**Specializations.** In the distinct-part case use $F=C,G=A$. For $W=C,R=D$ the unordered losing pairs of (*) are $AB,AC,BC$. For $W=D,R=C$ they are $AB,AC,BD$. All rows use one from each part. Relabeling gives every triangle and every path of length three. Taking $C=F=B$ and $D=G=A$ with $W=D,R=C$ gives only the two-plus-two condition. For three parts use $C=D=F=G$ as the last part and either permutation. For the order example use all partitions into four consecutive intervals with the indicated choices. Both trace counts are bounded by $(2s+2)^3$ using intervals and their endpoints. A law of cap at most $1/16$ permits cuts at the first crossings of $1/4,1/2,3/4$, giving at least $1/8$ mass in each part. At level one take empty charges and full prefix trees. Finally the cover claim follows by averaging. Symmetry gives the square T-score of the mean at least half the product score, and that square score is at most twice the unordered expression by counting both orders and bounding first-slot coincidences by twice the atom.

## intuition
At a binary threshold, obtain an A law weak to the earlier B average, then train later B messages against all their ancestor thresholds using reweighting. Each comparison needs control of an adaptive last voter. Alternate two helper parts in the forward merge, keeping the ordinary voter part fixed. A fresh intermediate voter from the next helper part lets both steps of the merge use the very same row of four prescribed parts. A common decoder voter per threshold transfers the later comparisons back to a single bit test. This confines all median checks to three loser pairs on four distinct parts.
