---
fact_id: dddddf5f3f90b478
problem_id: multiplayer_approx_nash
author: max
predecessors: [638275a869c50ecf, 3f3a73b36e0b14b0, bfb59f09b183ab66]
glossary_introduces: {}
external_refs: []
---

## statement
**Sharp adaptive profile query costs for six independent opponents, including a tradeoff at the threshold $57/r^6$.**

Let $r,K\ge16$ be integers, $N=rK$, and take the symmetric seven-player binary games G on positions $0,\ldots,N-1$ cyclically ordered as in bfb59f09b183ab66. Each pure profile pays at most two slots. When it fits in $K+1$ consecutive positions, take the last two slots in that order counting multiplicities, and pay one precisely to those of these slots whose action occurs only once. Against six independent uniform samples of $W_a=\{a-K,\ldots,a-1\}$ cyclically, a wins surely, and every other reply has expected loss at least $1/(64K)$ where loss means one minus payment. The order and promises and every individual payment against six opponents in any common $W_a$ are given free ($F_0$). A query supplies **all seven** payments on any chosen pure profile. Count the number Q of different multisets queried. Algorithms are deterministic, can be adaptive and must work on every game consistent with their data.

For a common law q write $L_G(q)$ for the minimum loss over all replies against six independent q draws. Write U for the uniform law on $A_j=jK$ ($0\le j<r$), $\operatorname{TV}$ for half the sum of absolute differences. One always has $L_G(U)\ge57/r^6$.

* **Global loss.** A transcript with Q queries can be forced on which every real output q has
\[
              L_G(q)\le 2^{30}\left(K^{-1}+r^{-5}+Q^{1/3}/N\right)
\]
on some consistent G. Conversely $N^3$ nonadaptive queries suffice for $L_G(q)\ge1/512$ with unlimited computation. Thus for any fixed target in $(0,1/512]$ the order is cubic as r and K grow.
* **Small motion.** Suppose $r\ge 2^{40}$ and $K\ge2^{64}r^6$. For rational $d$ with $2A/r^6\le d\le1/r^5$ take $\eta=1/8$, $A=\lceil 2^{16}/\eta\rceil$. The worst-case number of queries necessary and sufficient with unlimited computation to get $\operatorname{TV}(U,q)\le d$ and $L_G(q)>57/r^6$ lies between
\[
       2^{-140}r^4\left(\frac{K}{r^5d}\right)^3
   \quad\text{and}\quad
       (2A)^3r^4\left(\frac{K}{r^5d}\right)^3 .
\]
In particular motion $O(r^{-6})$ achieving strict gain can demand $\Omega(N^3r^4)$ queries even when the magnitude of the gain is unrestricted.
* **Cost of computation.** The upper bounds use rational outputs. Given a deterministic polynomial bit solver at a fixed rational $0<\gamma\le1/8$ of the triple problem in 638275a869c50ecf, both constructions take polynomial bit time in the explicit input, including d, with $\eta=\gamma^2/12$, $A=\lceil2^{16}/\eta\rceil$ and global loss $\eta/64$. The small-motion radius interval uses this updated A. Obtaining any fixed global loss uniformly, or any gain over $57/r^6$ at any single fixed r on all these games (with the same lower bound on K if required), in polynomial bit time suffices for the multiplayer goal of 638275a869c50ecf. The query bounds alone do not give such an algorithm.

The lower-bound method also forces $\Omega(N^3)$ adaptive triple queries to obtain any fixed positive triple score on arbitrary N-vertex 3-tournaments, and $\Omega_{m,c}(N^3)$ pure profile queries for the original regret bound $1-c/m$ at fixed $m\ge c>2$ on m-player games with N actions per player, even on symmetric binary games with at most two winners. These are deterministic query lower bounds.

## proof
**An online rule for designating losers.** On each new unordered triple of different labels choose the pair with fewest previous assignments and designate the remaining label as loser. The load of a pair is its number of assignments. With M triples the largest load is at most $16 M^{1/3}$. Indeed for maximum load $b\ge8$ take a pair $\{a,c\}$ attaining it. At least $b/4$ assignments took place when its load was already at least $b/2$. They used distinct third labels i and every $\{a,i\}$ then had at least that load. For each such i at least $b/8$ assignments to $\{a,i\}$ took place when its load was already at least $b/4$, since $\lceil b/2\rceil-\lceil b/4\rceil\ge b/8$. The distinct third labels j yield pairs $\{i,j\}$ each with load at least $b/4$. Each can occur at most twice in this count. Hence $M\ge b^3/256$. Smaller b, including zero, satisfies the stated bound as well. This is valid even when the next triple depends on all past choices.

For the direct triple problem a law p needs all $D_i(p)=p_i+\sum_{\{j,k\}:f(\{i,j,k\})=i} p_jp_k$ large, where f designates one loser on each distinct triple and pairs are unordered. With the above answers the average over i of this expression counting only queried triples is at most $(1+8M^{1/3})/N$. Choose a minimizing i and complete the unqueried triples always avoiding i as loser. This proves the triple lower bound. To apply it to m players pay every slot whose label is unique and is never designated among triples present. There are at most two winners, and each queried profile needs at most $\binom m3$ triple queries. At a product meeting the regret bound some player earns at most $2/m$, so every deviation of that player loses at least $(c-2)/m$ in expectation. For p the average law of all m players the loss of deviating to i is at most $m^2 D_i(p)$ by a union bound on occurrences of i and placements of any pair designating i. This proves the pure profile lower bound as in the reduction of 638275a869c50ecf.

**Upper bounds in the cyclic games.** Use the grid lower bound of 3f3a73b36e0b14b0. Given any fixed four independent filler laws and any nonempty label set X, query all profiles needed to know the expected losses of the three remaining roles for all triples in X, allowing repetitions. The three losses sum to at least one. Thus a rational p on X makes every action of X lose at least $\eta$ against two independent p draws and these fillers. For $\eta=1/8$ use the simplex argument of bfb59f09b183ab66, since the mean under p of these continuous losses is always at least $1/3$, and enumerate sufficiently fine grids. Explicitly the common point at threshold $1/3$ follows by labeling each subdivision vertex with a support action losing at least the mean, applying the fully labeled simplex parity count there and passing to a limit as the mesh tends to zero. For $\eta=\gamma^2/12$ use the triple solver with the largest-loss designation on distinct triples. As in 3f3a73b36e0b14b0, $p_i\ge\gamma/2$ allows using two further i draws, with loss at least $1/3$ by symmetry. Otherwise ordered pairs designating i have probability at least $\gamma$ and loss at least $1/3$. Use X all labels with one fixed pure anchor in all four filler positions. Mixing p and that anchor equally gives global loss at least $\eta/64$ by retaining the specified component on each draw.

For small motion take $n=\lceil A/(r^5 d)\rceil$, so $2\le n\le r$. Take X the n consecutive intervals $[A_j,A_{j+1})$ for $j=0,\ldots,n-1$ with indices cyclic, and use four independent U fillers. This costs at most $(nK)^3 r^4$ queries, within the bound since $r^5d\le1$. Put
\[
 g=(1+d/2)U-\frac d{n-1}\sum_{j=1}^{n-1}\delta_{A_j},\qquad
 q=g+(d/2)p .
\]
Here $\delta_a$ is a unit mass, $g\ge(1-rd/(n-1))U\ge U/2$, and q is a law of variation distance at most d from U. Outside X the two neighboring grid points have their masses increased in g, so the six draws from them with at least two on the later point contribute at least $(1+d/2)^6\,57/r^6$ loss. In X the same event in the all-g draws gives at least $57/r^6-342d/((n-1)r^5)$. Two p draws followed by four g draws add at least $d^2\eta/64$. This beats the deficit since $n-1\ge A/(2r^5d)$ and $684/A<\eta/64$. The table operations with the solver have polynomial bit cost by enumeration, computing averages with denominator $r^4$, one triple call on at most N labels and rational mixing.

For the polynomial implication in the statement a global threshold b permits choosing fixed $r$ with $57/r^6<b$. At fixed r the constructed games in 3f3a73b36e0b14b0 have $K=2^{64}r^6 v$ from v old vertices. Simulating all queries is polynomial in the explicit game. By that fact and 638275a869c50ecf use $\gamma_*=2^{-46}r^{-7}$, $\lambda=(\gamma_*/10^6)^4$, $t_*=\lambda^2/1000$, $c=2+t_*$ and $m_0=\lceil1000/(t_*^2\lambda)\rceil$.

**Global lower bound after free observations.** Call a slot visible if its six opponents lie in some common K-window. Always apply the required short-span rule first. On other multisets make the following visible payments, fixed in advance. Pay a visible slot x just if it has no opponent within cyclic distance K, no opponent at $x-K-1$, and x differs modulo K from the sum of the opposing labels. At most one slot qualifies, since its opponents form one cluster, none of them isolated. For the test $W_a$ lift to coordinates $0,\ldots,K-1$ and next action K, keeping the actual phases modulo K. K wins, a window candidate loses on a first-draw match, and a candidate $K+d'$, $1\le d'\le K$, loses on first draw $d'-1$ by the predecessor veto outside short span. A remaining candidate loses when the sum test fails, probability $1/K$, since if short it must be earlier than every opponent. This verifies the promises regardless of the invisible payments.

Whenever a nonshort multiset is queried, if a visible slot wins, give no other payments. Otherwise, process every as yet unseen distinct-label triple present by the online rule, retaining its designation permanently. Pay invisible slots with unique labels avoiding every designation in the profile. This gives at most two winners. For each b complete every unqueried nonshort profile by paying also a unique invisible b when present. Hence on any adaptive transcript each completion $G_b$ is possible. There are at most $35Q$ online triples.

For any output q write $h_b$ for the q mass within $2K$ of b, $s_b$ for the probability that six q draws sum to b modulo K. Testing b in $G_b$ costs at most
\[
       6q_b+6q_{b-K-1}+s_b+6h_b^5+
       30\sum_{\{j,k\}\text{ processed designating } b}q_jq_k .
\]
Indeed short span requires six near draws, a visible b failing isolation has all opponents near, and a visible winner displacing an invisible b places b in a cluster with five others. The other possible losses are covered by repetition, veto, sum and position union bounds. Under b uniform over all labels the mean of $K(6q_b+6q_{b-K-1}+s_b)+rh_b$ is at most 6, using $r\ge16$ and the ball size $4K+1$. At least half the labels have this expression at most 12. The sum over all b of the last term is at most $15\cdot16(35Q)^{1/3}$ by the pair load bound. Averaging that term over the indicated half gives the claimed bound for some b.

**Small motion lower bound.** Use a different free observation. Keep the short-span rule. On nonshort profiles with at least five grid slots pay all and only the nongrid slots. On remaining profiles every visible slot gets zero. The promised gap holds as before, requiring for $K+d'$ both the first draw $d'-1$ and distinct phases on the first four opponents, and at remaining positions just four distinct initial phases. This excludes five grid slots, since at most one of the first four draws is grid, and $\prod_{i=1}^3(1-i/K)>1/2$. Thus the gap is at least $1/(2K)$.

In the remaining profiles, for each unordered multiset F of four grid labels use a separate online rule on triples of distinct nongrid labels. Whenever queried with those four grid labels and such a triple, designate one member and pay just the invisible members of that triple other than the designated one. On a query with four grid slots and a repeated nongrid label, pay all invisible unique nongrid labels. On queries with fewer grid slots pay nobody. After the transcript each nongrid b gives a completion paying a unique invisible b on the remaining unqueried profiles, leaving all other unspecified slots unpaid. These choices preserve all earlier answers. Write $Q_F$ for the number of triples processed for F, so $\sum Q_F\le Q$.

Let q satisfy the motion bound and t be its nongrid mass. For each nongrid b write $I_b$ for the probability of short span with at least two opponents strictly later. Let $E_b$ bound all extra loss in testing b in its own completion. We can take
\[
 \frac{1}{N-r}\sum_{b\text{ nongrid}} E_b
 \le \frac{6t}{N-r}+20t^3+120t^2/r^3
          +2^{18}\frac{t^2}{N}\left(\frac Q{r^4}\right)^{1/3}.          \tag{2}
\]
Here a repetition of b costs at most $6q_b$. Outside short span loss needs two nongrid opponents, and three or more cost at most $20t^3$. With exactly two, a visible b requires all four grid draws equal because each K-window contains just one grid position. The probability is at most $15t^2(2/r)^3$, since each grid mass is at most $2/r$. At an invisible unique b the only remaining cost is a designation on a queried profile. For fixed F, summing over b this costs at most
\[
             360(2/r)^4\cdot16 Q_F^{1/3}\cdot t^2.
\]
Indeed choose two positions for nongrid draws in 15 ways, order the grid fillers in at most 24 ways, and sum over the ordered pair of nongrid opponents, whose total weight is $t^2$. Each pair has at most $16Q_F^{1/3}$ assigned labels b. Now there are at most $r^4$ filler multisets, so $\sum Q_F^{1/3}\le r^{8/3}Q^{1/3}$ by concavity. Divide by $N-r\ge N/2$ to obtain (2).

If the guarantee is strict, every $I_b+E_b>57/r^6$. For each phase $s=1,\ldots,K-1$ this requires
\[
               \sum_{j=0}^{r-1} E_{A_j+s}\ge 2^{-23}t/r^5
\]
by (6) of the proof of 3f3a73b36e0b14b0. Its hypotheses hold since every K-window has q mass within d of $1/r$ and phase zero has mass $1-t$ with $t\le d\le1/r^5$. The estimate there uses only the short-span events, and applies to arbitrary nonnegative errors, including tests in different completions. To recall its derivation, let $p_j$ be the masses of the K-blocks ending at $A_j+s$. Set $F_j=(p_j+p_{j+1})^6-p_j^6-6p_j^5p_{j+1}$. Then $\sum F_j^{1/6}\le57^{1/6}$ by the tangent bound there. A strict rise in offset between independent samples from consecutive blocks forces a missing placement of one draw then five, costing at least $(2r)^{-6}$ times the rise probability in $F_j-I_{A_j+s}$. The rise probabilities sum to at least $rt/8$ by the cyclic offset argument there. Factoring sixth powers using $F_j^{1/6}\le4/r$ and $I_{A_j+s}^{1/6}\ge57^{1/6}/r-r^5E_{A_j+s}$ yields the stated estimate. For $t=0$ (2) gives zero errors, and the tangent bound excludes strict gain.

Thus the left side of (2) must be at least $2^{-23}t/r^6$ with $t>0$. The first three terms on the right total at most $2^{-24}t/r^6$, since $6r^6/(N-r)\le12/(2^{64}r)$, $20t^2 r^6\le20/r^4$ and $120t r^3\le120/r^2$. It follows that $(Q/r^4)^{1/3}\ge 2^{-42}N/(r^6t)$. Using $t\le d$ proves the stated lower bound.

## intuition
Greedily assign an arriving triple to its least used opposite pair. A large load necessitates two layers of many earlier assignments on distinct pairs. Run one copy per grid filler multiset and sum the short-span deficit over all nongrid labels. Match the lower bound by perturbing just enough consecutive intervals with a single three-role loss experiment.
