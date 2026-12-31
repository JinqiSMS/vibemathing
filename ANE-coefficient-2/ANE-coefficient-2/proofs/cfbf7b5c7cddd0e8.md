---
fact_id: cfbf7b5c7cddd0e8
problem_id: multiplayer_approx_nash
author: max
predecessors: [387cbf195ba4f5b9, 4278a85678565e4f, 638275a869c50ecf]
glossary_introduces: {}
external_refs: [{"key": "Onn07", "authors": ["Shmuel Onn"], "title": "Convex Discrete Optimization", "arxiv": "math/0703575", "year": 2007, "cited_for": "Proposition 3.6, polynomial time bounded rational LP feasibility after clearing denominators"}]
---

## statement
**Sharp surplus for a skew matrix update through one-half replacement.**

Consider $m\ge3$ nonempty finite action sets $A_i$ of maximum size n, with rational payoffs $U_i\in[0,1]$ explicitly tabulated in B bits. Write $u_i$ for product expectations and
\[
 \ell_i(b)=1-u_i(b,x_{-i}),\quad c_i(b)=\ell_i(b)-\min_d\ell_i(d),\quad
 R_i(b)=\sum_{j\ne i}u_j(x[i\gets b]),\quad
 \bar q(x)=\frac1m\sum_i\big(u_i(x)+\min_b\ell_i(b)\big).
\]
The bracket replaces one coordinate; $\bar q$ is one minus average regret. For a symmetric game (common actions and invariance under player permutations) and a common product law it is also one minus maximum regret. Welfare two means $\sum_iU_i\le2$ on all pure profiles.

Given a rational product x, rational $0<t\le1/2$ and rational $0<\epsilon\le1$, let
\[
 w=\frac{t}{1-t},\quad K\sim{\rm Bin}(m,t),\quad
 \Phi_a(mt)=a(1-t)^m+\mathbb E\min(K,2)/m,\qquad
 B_x(w)=\frac1m\sum_i\min_b\{c_i(b)+wR_i(b)\}.
\]
A deterministic algorithm, polynomial in B, the supplied bit lengths and $1/\epsilon$, gives rational $y_i\ge(1-t)x_i$ entrywise with
\[
 \bar q(y)\ \ge\ \Phi_{\bar q(x)}(mt)+(1-t)^m B_x(w)-\epsilon .     \tag{1}
\]
Under welfare two add to the right side
\[
                 (1-t)^m\,\frac{(m-1)(m-2)w^2}{64n}.             \tag{2}
\]
The algorithm preserves symmetry on symmetric games from common starts. Thus at $t=1/2$ one can get one minus maximum regret at least $2/m-(1+2/m)2^{-m}-\epsilon$ on these inputs. Under welfare two and symmetry, in polynomial bit time even without a tolerance input, one obtains (1) without the $-\epsilon$ and with half of (2).

**Update rule.** At current state X, evaluate $\ell_i,R_i$ there. For tuples of laws P,z define
\[
 g_X(P)=\frac1m\sum_i\{\ell_i(P_i)+1-R_i(P_i)\},\qquad
 L_X(P;z)=\frac1m\sum_{i\ne j}\big[1-u_i(X[i\gets P_i,j\gets z_j])\big].
\]
At $0\le s\le w$ use $\lambda=(w-s)/(1+s)$ and the skew matrix game
\[
 M_{X,\lambda}(P,z)=g_X(P)-g_X(z)+
               \frac{1+\lambda}{2}\big(L_X(P;z)-L_X(z;P)\big).
\]
An exact response P satisfies $M_{X,\lambda}(P,z)\le0$ for every z. A response of tolerance $\rho$ allows the right side $\rho$. Use
\[
              X_i(s)=\frac{x_i+\int_0^s P_i(r)\,dr}{1+s}.         \tag{3}
\]
The algorithm plays exact responses evaluated at rounded states at left endpoints of an equal grid, holding each to the next grid point. In the symmetric case use common responses, equivalently testing all common z. Estimates (1),(2) also hold without $-\epsilon$ for any measurable path with exact responses almost everywhere, as real inequalities.

**Sharpness and transfer.** Fix m, rational $0<t\le1/2$, and rational
\[
 0\le a\le a_*:=\frac{2-\Pr(K=1\mid K\ge1)}m .
\]
For all sufficiently large integers d, from an arbitrary nonempty 3-tournament of at most d vertices one can construct in deterministic polynomial time in d a symmetric welfare-two game with $d<n\le2d+1$ and a common pure start of $\bar q(x)=a$, $B_x(w)=0$. For **every** symmetric history (3) using common responses, even with arbitrary grids and left endpoint updates (including the algorithm's rounding) or measurable instantaneous play, and with tolerance $\rho_d=1600m^2\,2^{-4d}/d$ at each response, the terminal product satisfies
\[
                         \bar q(y)\le \Phi_a(mt)+O_m(1/n).         \tag{4}
\]
This upper bound holds also at any common law from the closed convex hull of all states and all responses meeting the test across these histories having probability at most t outside the starting action. Exact responses are included. Thus for the sufficiently fine grids attaining (1) with error at most half of (2), the worst guaranteed excess of the symmetric update is of sharp order $1/n$ for fixed m,t on these welfare-two inputs, including $a=a_*$ where $\Phi_a(mt)=a$.

Furthermore, a deterministic polynomial algorithm on the constructed games giving any fixed positive excess over $\Phi_a(mt)$ by any common law with probability at most t outside the starting action would suffice for the full game goal of 638275a869c50ecf. This is a limitation on the update.

## proof
**Flow comparison.** At state X use bars for means over the m players with the indicated tuple in the focal slots, so $\bar u=m^{-1}\sum_i u_i(X)$ and $\bar R(z)=m^{-1}\sum_i R_i(z_i)$, with the analogous convention for losses. For each fixed pure tuple z put
\[
             D_z(s)=2/m-\bar u+\lambda(1-\bar R(z))-\bar\ell(z).
\]
We use $X=X(s)$ in the formula. The derivatives below are almost everywhere along (3), with all functions absolutely continuous. The identities $(1+s)X'=P-X$ and $(1+s)\lambda'=-1-\lambda$ give
\[
\begin{split}
 (1+s)\bar u'&=1-\bar\ell(P)+\bar R(P)-m\bar u,\\
 (1+s)\bar\ell(z)'&=L_X(z;P)-(m-1)\bar\ell(z),\\
 (1+s)\bar R(z)'&=m-1-L_X(P;z)+R^{(2)}-(m-1)\bar R(z),\\
 R^{(2)}&=\frac1m\sum_{\substack{i,j,k\\\rm distinct}} u_k(X[i\gets z_i,j\gets P_j]).
\end{split}
\]
Indeed the first derivative uses the new law once in each slot, earning its own payoff plus those of the other players there. In the last derivative of each summand with i fixed, the replacing player j earns its new payoff and each other player $k\ne i,j$ contributes the last displayed term. Consequently
\[
 \frac{((1+s)^mD_z)' }{(1+s)^{m-1}} =
 M_{X,\lambda}(P,z)
 -\frac{1-\lambda}{2}\big(L_X(P;z)+L_X(z;P)\big)-\lambda R^{(2)}.    \tag{5}
\]
The last two terms are nonpositive.

If all matrix excesses are at most $\epsilon$ almost everywhere then after integration and division by $(1+w)^m$ their cost is at most $\epsilon$, since $\int_0^w(1+s)^{m-1}ds\le(1+w)^m$. Take a pure tuple z minimizing the final deviation losses in each slot. At the endpoint $\lambda=0$, so $D_z(w)=2/m-\bar q(y)$ for $y=X(w)$. At zero,
\[
                   D_z(0)\le 2/m-\bar q(x)+w-B_x(w).
\]
Since $\mathbb E\min(K,2)=2(1-(1-t)^m)-mt(1-t)^{m-1}$, this gives (1).

**Forced loss under welfare two.** We lower bound the integral of the middle cost in (5) including its factor $(1+s)^{m-1}$. Fix a player i using $z_i$ and two other players j,k. Retain the terms where one of j,k uses the current P at time s and the other uses a previous P at time r, $w/2<r<s<w$, with all remaining slots at x. In each term of the L sums this is a disjoint selection from the nonnegative expansion of the remaining $m-2$ factors of (3). Its factor after cancellation, besides $1/m$, is
\[
                 (1+s)(1-\lambda)/2=(1+2s-w)/2\ge1/2.
\]
Thus for fixed i and unordered $\{j,k\}$ we have at least $1/(2m)$ times the following integral over the square of the two times in $[w/2,w]$. Draw their actions independently at those times, test them and $z_i$ with all others at x, and take the sum of the losses of i and the **later** of j,k.

To lower bound the integral, let $d_b=\int_{w/2}^w P_j(r,b)\,dr$ and $f_b(s)=\int_{w/2}^s P_j(r,b)\,dr$ for an action b of j. For each k time s and each k action, when j uses b the two possible loss sums (according to who is later) are nonnegative with sum at least one by welfare two. Integration in j's time for this b therefore costs at least $\min(f_b(s),d_b-f_b(s))$. The integral of this minimum in s is at least $d_b^2/4$: insert the factor $f_b'(s)\le1$ and integrate the piecewise linear function on $[0,d_b]$. Averaging the k action and summing over b gives at least $w^2/(16n)$ by $\sum_b d_b=w/2$ and Cauchy-Schwarz. This is the time comparison underlying 4278a85678565e4f, now with the terminal deviation fixed. Summing over $m\binom{m-1}2$ choices and dividing by $(1+w)^m$ proves (2).

**Computation.** The inequalities for an exact response are affine constraints on the marginal simplex product, one for each pure tuple z. They are feasible. For a weighted average of the inequalities, use P equal to the marginal means of z in this weighting. The average excess is zero by skew symmetry, since every expression is affine in the tuple of laws in each argument separately. If simultaneous feasibility failed, the compact convex set of excess vectors would have a closest pair with the nonpositive orthant at positive distance. The segment from the orthant to the set gives a nonnegative nonzero normal with strictly positive minimum scalar excess, by taking directional derivatives of squared distance in either set. Normalizing this vector contradicts the weighted test. With common state and game symmetry one may average the laws of a feasible solution over players. With P common, only the mean of the z marginals matters by invariance and affinity.

Put $N=\sum_i|A_i|$. Use $J=\lceil100 m^3 w^2/\epsilon\rceil$ equal intervals on $[0,w]$. For the LP at a left endpoint floor the entries of each marginal to multiples of $1/R$ with $R=\lceil 100 N(1+J/w)\rceil$ and renormalize to sum one. Use this rounded state only for selecting an exact response. The actual state follows (3). Rounding changes each marginal by at most $N/R$ in total variation and its new entries are at most twice the original entries since the retained mass is at least $1-N/R$. State marginals vary over one interval in total variation by at most $w/J$ by (3), and $|\Delta\lambda|\le2w/J$. For fixed law arguments each payoff therefore changes by at most $m(w/J+N/R)$ by coupling the slots. Each of g and L changes by at most $m^2(w/J+N/R)$ and $|L_X(P;z)-L_X(z;P)|\le m$. Thus the excess inside any interval is at most $4m^2(w/J+N/R)+2mw/J$. In the comparison proof use the sharper bound $\int_0^w(1+s)^{m-1}ds/(1+w)^m\le w$. The error in the endpoint is then at most $\epsilon$.

Each solve has at most B tuple tests. Use Khachiyan's bounded LP algorithm as in 387cbf195ba4f5b9. The theorem recorded in Shmuel Onn, Convex Discrete Optimization (2007), paper_id math/0703575, arXiv:math/0703575v1, Proposition 3.6, for binary integer $A,b,w'$ gives emptiness of $\{z:Az\le b\}$, unboundedness above of $w'z$, or an optimal vertex in polynomial time. Use objective zero on the bounded product with the indicated additional constraints, splitting equalities and clearing rows by positive products of denominators. With rounded input states all coefficients have polynomial bit size by explicit sums of products, and so do the returned laws. Actual grid states in (3) are sums of J such laws with common step and the input law, divided by $1+s$. Multiplying the listed denominators costs polynomial bit length. On symmetric welfare-two games take $\epsilon$ equal to half of (2) or 1, whichever is smaller. When $n\ge2$ the table has $B\ge2^m$, so J is polynomial in B even for very small binary t since $w^2$ cancels, and R has polynomial binary length. For $n=1$ the unique response tuple can be used throughout with no grid, giving the exact integral bound.

**The ordered public actions.** Fix m,t,a as stated. Take constants
\[
 D=\frac{m-1}{2\cdot 4^{m-2}},\qquad C=100m^2,\qquad
 \delta=\frac{16C}{D d},\qquad \rho_d=D\delta\,2^{-4d}.
\]
Use d large enough for $\delta\le1$. Besides a single inactive action ranked zero, there are d public actions of ranks $1,\ldots,d$ and core actions, one for each vertex of the supplied 3-tournament, all ranked $d+1$. The tournament designates one loser of each triple of distinct vertices. Split a unit of loss among repeated occurrences in case of repeats.

An inactive player earns zero. A solo active player earns $1-a$. When exactly two are active, both earn one except that the higher-ranked one takes loss $\delta$, split equally if ranks tie. With three or more actives and at most two core players pay one each to the two highest ranks, averaging equally at ties for the cutoff. With more than two core players eliminate all public players and repeatedly remove the loser of a uniform remaining core triple until two core players remain to receive one each. Use expected payments in the explicit table. These rules give rational entries computable in polynomial bit time in d since m is fixed. Symmetry and welfare two hold. At the inactive start the best deviation earns $1-a$ and leaves all others unpaid, giving the required initial values.

We bound simultaneously all the histories specified. In common-law notation g for a pure action b is two minus total expected welfare conditional on b, and $L_X(b;c)$ equals $m-1$ times the loss of the player at b with one other at c and $m-2$ other slots drawn from X. In evaluating M, use state Z, either the exact state at the response time or the rounded state of the algorithm there. That time r may be the left endpoint of the interval containing s or s itself. In either case $Z\le2X(r)$ entrywise and the inactive probability of Z is at least $1/4$, since that of $X(r)$ is at least $1/(1+r)\ge1/2$ and the algorithmic rounding costs less than $1/4$.

Fix $1\le k\le d$, write $h=P(\mathrm{rank}>k)$ for the current response and consider the test law Q obtained from P by moving that whole tail to rank k. We claim
\[
 M_{Z,\lambda}(P,Q)\ \ge\
              D\delta h^2-C X(r)(\mathrm{rank}\ge k) h .             \tag{6}
\]
Since $M(P,P)=0$, compute the change in the test slot on the moved mass. For the g term, if all $m-1$ background draws have ranks below k, the total welfare is unaffected, since among actives welfare depends only on the count. For the L difference, if all $m-2$ background draws have ranks below k and at least one is active, the change is zero. With exactly two active players the P draw is inactive and earns zero, and the test action earns $1-\delta$ both times since it remains above the sole active background rank. With at least three active players the test action both before and after is paid one among the top two, as only the other focal action can be as high and there are at most two core players. The P draw is either inactive with zero payoff, active below k competing with the background ranks for the other place, or guaranteed one because its rank is at least k. Its payoff stays unchanged in each case.

If all $m-2$ draws are inactive, replacing a higher rank by k in the test slot never decreases the difference of the test payoff minus the P payoff. When both focal draws are from the tail above k before the replacement, the mean difference was zero by exchangeability and becomes $\delta$. Thus the gain is at least $(m-1)(1/2)(1/4)^{m-2}\delta h^2$ including the skew coefficient. Events with some background rank at least k cost at most $C X(r)(\mathrm{rank}\ge k) h$ by a union bound: in each expectation they have probability at most $2m X(r)(\mathrm{rank}\ge k)$, a moved test has probability h, and the sum of absolute payoff-change bounds including coefficients is at most $4m$. This proves (6), also when r is a grid endpoint using its own $\lambda$.

Write $b_d=2^{-2d}$ and $A=C/(D\delta)=d/16$. The response tolerance now implies
\[
 P(s)(\mathrm{rank}>k)\le b_d+A X(r)(\mathrm{rank}\ge k)
              \le b_d+A\int_0^s P(u)(\mathrm{rank}\ge k)\,du .
\]
The first inequality follows from the positive root of the quadratic, and the second from (3) and the inactive start. Iterating this finite inequality from $P(\mathrm{rank}\ge1)\le1$ gives
\[
          P(s)(\mathrm{core})\le \frac{(As)^d}{d!}+b_d e^{As}
                                   \le (3/16)^d+2^{-d}
\]
since $s\le1$, $d!\ge(d/e)^d$ by integrating $\log x$, and $e^{1/16}<2$. This applies to every chosen grid response and each instantaneous response satisfying the test. The same bound holds for states by (3), and for their closed convex hull together with the responses.

**All common laws.** Take any common law with activation probability $r\le t$ and core mass $\beta$. For $\beta>0$ normalize the core restriction to a law p. Write $T_v$ for the probability that v loses in the given tournament against two independent draws from p, using the tie convention. For $\beta=0$ take arbitrary p. A deviation to core vertex v loses at most
\[
        a(1-r)^{m-1}+\delta+\binom{m-1}2\beta^2 T_v .
\]
These terms pay for being alone, for the two-active penalty, and for all possible eliminating core triples. The last term follows by summing over pairs of core opponents as each triple can be tested at most once, as in 387cbf195ba4f5b9. Common current payoff is at most
$\mathbb E\min({\rm Bin}(m,r),2)/m-a r(1-r)^{m-1}$. Thus
\[
 \bar q(y)\le\Phi_a(mr)+\delta+\binom{m-1}2\beta^2\min_v T_v
       \le\Phi_a(mt)+\delta+\binom{m-1}2\beta^2\min_v T_v .             \tag{7}
\]
Indeed as a function of r the derivative of $\Phi_a(mr)$ has the sign of $1+(m-1)r/(1-r)-ma$, an increasing function. Its maximum on $[0,t]$ is therefore at an endpoint, and
$\Phi_a(mt)-a=(1-(1-t)^m)(a_*-a)\ge0$.
Equation (7) and the exponential core bound prove (4).

For a fixed excess $\xi>0$, choose d at least the old vertex count and a fixed lower cutoff so $\delta\le\xi/2$, padded only to the larger of these bounds. Then (7) implies $\beta>0$ and $\min_v T_v\ge\xi/(2\binom{m-1}2)$. The unordered score including self mass of 638275a869c50ecf is at least half that tournament loss, giving the full goal. Explicit choices are $\gamma=\min(1/100,\xi/(4\binom{m-1}2))$, $h=\gamma/10^6,\ \tau=h^4,\ t_0=\tau^2/1000,\ c=2+t_0,\ m_0=\lceil1000/(t_0^2\tau)\rceil$.
