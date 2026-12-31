---
fact_id: 9a8bddba6ef9ac12
problem_id: multiplayer_approx_nash
author: max
predecessors: [ef87f7e3de720a11]
glossary_introduces: {}
external_refs: []
---

## statement
Fix the absolute rational constants
\[
 a=1/8,\quad \eta=a^2/1000,\quad \gamma=a^3/1000,\quad c=2+\gamma/4=2+1/2048000,\quad
 t=\gamma/1600,\quad n=\lceil48/(t\gamma)\rceil,\quad C=30(1-t)^{-n}.
\]
Let $m_0=\lceil\max(10^9/a^3,128C/\eta^2)\rceil$. Consider any finite game with $m\ge m_0$ players, nonempty action sets $A_i$ and explicit payoff tables $U_i$ of rationals in $[0,1]$, with total input bit length $B$. Let $u_i$ be product expected payoffs. Set $\ell=\lfloor\eta^2 m/(64C)\rfloor$ and $d=\lceil\eta\ell/4\rceil$.

A deterministic algorithm in bit time polynomial in $B$ gives one of these two outputs.

1. A rational product profile $x$ with $\max_{i,b\in A_i}(u_i(b,x_{-i})-u_i(x))\le1-c/m$.
2. A pure background profile $w$, an action $b_i\in A_i$ for every $i$, and a common list of $\ell$ pure profiles $f^1,\dots,f^\ell$, certifying the following simultaneous condition. For at least $\eta m^3/4$ ordered triples of distinct players $(i,j,k)$, write
\[
 D_{ijk}(v,v')=1-U_i(w[i\leftarrow b_i,j\leftarrow v,k\leftarrow v'])\quad(v\in A_j,\ v'\in A_k)
\]
where brackets replace the specified actions. There is a set $T_{ijk}\subseteq\{1,\ldots,\ell\}$ of size $d$ for each such triple such that for every $r\in T_{ijk}$,
\[
 D_{ijk}(f_j^r,f_k^r)\ge\eta,
\]
\[
 D_{ijk}(w_j,w_k)+D_{ijk}(f_j^r,w_k)+D_{ijk}(w_j,f_k^r)
  +\sum_{\substack{1\le s\le\ell\\s\ne r}}D_{ijk}(f_j^r,f_k^s)\le\eta/4.
\]
The number $d$ is at least $\eta^3m/(512C)$. In particular, the algorithm has the regret guarantee in output 1 without any alphabet bound if, for every common $w$ and $(b_i)_i$, fewer than $\eta m^3/4$ of the matrices $D_{ijk}$ have real rank at least $d$.

## proof
For any product profile $x$, let $d_{i,b}(x)=1-u_i(b,x_{-i})+u_i(x)$ and $q_i(x)=\min_b d_{i,b}(x)$. Each deficit is nonnegative, separately affine, and dominates both the actual payoff and the loss $1-u_i(b,x_{-i})$.

We first give a way to finish whenever at some rational profile at least $k_0=\lceil\gamma m\rceil$ players have $q_i\ge C/(9m)$. Give $k_0$ such players weights $1/(2m)$, spreading the remaining weight equally over the others. Because $k_0\le m/2$, all weights are between $1/(2m)$ and $2/m$, and those on the others are at least $(1+\gamma/2)/m$ by $k_0/m\ge\gamma$. Apply fact ef87f7e3de720a11 with these weights, zero future coefficient, and error $\gamma/4$, using the given profile as initial. Its time parameters are $t,n$ in the statement. Its player count condition $m\ge 1200/(\gamma/4)$ holds by $m_0$. On the selected players its retention bound gives final $m q_i\ge(1-t)^n C/9=30/9>c$. On the others the guarantee gives $m q_i\ge(2-\gamma/4)(1+\gamma/2)\ge c$. This proves output 1 in this case.

From any pure profile apply fact ef87f7e3de720a11 with uniform weights, future coefficient $a$ and error $\epsilon=a^3/200$. Again $m_0\ge1200/\epsilon$. Obtain a rational profile $x$ and $0\le h_i\le6/m$ satisfying
\[
 d_{i,b}(x)+a h_i\ge(2+a-\epsilon)/m,\qquad
 \sum_{i\ne j}(h_i-u_i(x[j\leftarrow v]))_+\le12/m\quad (j,\ v\in A_j),
\]
where $(z)_+=\max(z,0)$.

For each $i,b\in A_i$ (meaning player $i$ and its action $b$), define the losses $l_{i,b}^0=1-u_i(b,x_{-i})$, $l_{i,b}^j(v)$ and $l_{i,b}^{jk}(v,v')$ by also imposing the indicated one or two distinct opponent actions in this loss. With a pure tuple $f$ define
\[
 F_{i,b}(f)=\frac14\left(l_{i,b}^0+\frac2m\sum_{j\ne i}l_{i,b}^j(f_j)+
 \frac1{m^2}\sum_{j,k:\ i,j,k\ \mathrm{distinct}}l_{i,b}^{jk}(f_j,f_k)\right).
\]
These costs are in $[0,1]$ and do not depend on $f_i$. We use their expectations for random tuples with the same notation, specifying the law in the argument.

Enumerate all pure tuples. Suppose one satisfies $\sum_i F_{i,f_i}(f)\le m\eta$. We show how to finish. Add odds $p_0=a/m$ for action $f_i$ at each player to form $y_i=(x_i+p_0 e_{f_i})/(1+p_0)$, with $e_{f_i}$ the point mass. The all-old probability $P=(1+p_0)^{-m}$ is at least $e^{-a}$. A specified subset of changes has probability $P$ times $p_0$ raised to its size. For each deficit of player $i$ take the all-old event and the events with one opponent changed. Their total contribution is at least
\[
 P(d_{i,b}(x)+a h_i-R_i),\qquad
 R_i=p_0 h_i+p_0\sum_{j\ne i}(h_i-u_i(x[j\leftarrow f_j]))_+.
\]
Thus $\sum_iR_i\le18a/m$. Also take the disjoint events with player $i$ changed and zero, one or two opponents changed. By lower bounding the deficit by actual payoff, their contribution is at least
\[
 P p_0 (M-3/m-4 F_{i,f_i}(f)),\qquad M=1+a+a^2/2.
\]
Indeed the weight inside the brackets before deducting losses is $1+p_0(m-1)+p_0^2(m-1)(m-2)/2\ge M-3/m$. The coefficients of losses for zero, one, and ordered pairs of opponent changes are $1,p_0,p_0^2/2$, bounded by $1,2/m,1/m^2$. All other events have nonnegative deficit. Put $U=2+a+aM$. The sum of shortfalls $e_i=(PU/m-q_i(y))_+$ is bounded by
\[
 E=\epsilon+18a/m+3a/m+4a\eta\le a^3/100
\]
by $m\ge10^9/a^3$. The exponential series gives $e^a\le1+a+a^2/2+a^3/6+a^4/(24(1-a))$, hence $PU-2\ge e^{-a}a^3(1/6-a/(12(1-a)))\ge a^3/10$ using $e^{-a}\ge1-a$.
Correct in order, mixing a best response to current opponents into player $i$ with probability $e_i/(1+\sum_{j\le i}e_j)$. Every update preserves at least its old-label probability times each old deficit, and for that player the new best response gives at least one on all deviation deficits. The old-label probabilities telescope, giving final $q_i\ge(q_i(y)+e_i)/(1+\sum_j e_j)$. This yields $m q_i\ge(2+a^3/10)/(1+a^3/100)\ge c$.

It remains that every pure tuple has total cost $\sum_i F_{i,f_i}(f)>m\eta$. We find a joint law $\mu$ on tuples with
\[
 \sum_i\min_{b\in A_i} F_{i,b}(\mu)\ge7m\eta/8.
\]
Here is a direct construction. Put $\alpha=\eta/32$, $N_0=\sum_i |A_i|$ and $H=\lceil32N_0/(\alpha\eta)\rceil$. At each of $H$ steps let players draw independently from normalized weights on their actions, initialized to one. Use the resulting product law $v$ to evaluate all costs and multiply each weight for $i,b$ by $1-\alpha G_{i,b}$, with $G_{i,b}$ the cost $F_{i,b}(v)$ rounded down to a grid of mesh $1/\lceil32/\eta\rceil$. Let $\mu$ be the uniform mixture of those $H$ product laws. For completeness, for any player, let $g_h$ be her current weighted mean rounded cost at step $h$, and $G_b^h$ her individual rounded costs. After the steps her total weight is at most $|A_i|\exp(-\alpha\sum_h g_h)$. The weight of any action $b$ is at least $\exp(-(\alpha+\alpha^2)\sum_h G_b^h)$ since $\log(1-z)\ge-z-z^2$ on $[0,1/2]$ by differentiation. Comparing and dividing by $\alpha H$ gives
\[
 H^{-1}\sum_h g_h\le H^{-1}\sum_h G_b^h+\alpha+\log(|A_i|)/(\alpha H).
\]
Restoring exact costs adds at most $\eta/32$ to this upper bound. The true weighted cost equals the player's expected realized tuple cost since the play at the step is independent across players and $F_{i,b}$ ignores her own component. Thus her average realized expected cost is at most $\min_b F_{i,b}(\mu)+3\eta/32$. Summing proves the claim by the pure-tuple hypothesis.

Write $v^*$ for the product law of the individual marginals of $\mu$. If $k_0$ or more players have $\min_b F_{i,b}(v^*)\ge C/m$, use the product profile obtained by adding odds $1/m$ for drawing the marginal $v^*_j$ to each $x_j$. Its all-old probability is at least $e^{-1}>1/9$. The all-old, one-opponent, and two-opponent events contribute to each deviation loss at least $F_{i,b}(v^*)/9$ in total. Indeed after taking out the all-old probability the respective coefficients are $1,1/m,1/(2m^2)$ with ordered opponent pairs, at least the corresponding coefficients of $F$. The initial finishing procedure gives output 1.

Otherwise let $I$ be the players with $\min_b F_{i,b}(v^*)<C/m$. The complement has cardinality strictly below $\gamma m$ since it has fewer than $\lceil\gamma m\rceil$ players. For each $i\in I$ take $b_i$ minimizing the cost against $v^*$ and set $b_i$ arbitrarily elsewhere. Then
\[
 \sum_{i\in I} F_{i,b_i}(\mu)\ge 7m\eta/8-\gamma m=3m\eta/4.
\]
We write sums below over ordered triples with $i\in I$ and $i,j,k$ all distinct. The first and singleton terms in $F$ have the same expectations under $\mu$ and $v^*$, and each $F_{i,b_i}(v^*)<C/m$. Hence, for $f\sim\mu$,
\[
 \sum_{i,j,k}\mathbb E l_{i,b_i}^{jk}(f_j,f_k)\ge (3\eta-4C/m)m^3\ge 2\eta m^3.
\]
For independent $f,g$ of law $\mu$, the corresponding sum with $(f_j,g_k)$ is at most $4Cm^2$. Also
\[
 \sum_{i,j,k}\mathbb E\big[l^0_{i,b_i}+l^j_{i,b_i}(f_j)+l^k_{i,b_i}(f_k)\big]\le 8Cm^2.
\]
In fact $l^0_{i,b_i}\le4C/m$ and the sum over $j\ne i$ of expected singleton losses at player $i$ is at most $2C$.

Now draw $w$ independently from $x$ and $f^1,\ldots,f^\ell$ independently from $\mu$. With $D=D_{ijk}$ as in the statement assign the score
\[
 Z_{ijk,r}=D(f_j^r,f_k^r)-\frac4\eta
 \left[D(w_j,w_k)+D(f_j^r,w_k)+D(w_j,f_k^r)+\sum_{s\ne r}D(f_j^r,f_k^s)\right].
\]
Averaging the pure entries over $w$ gives the preceding expected losses. Therefore the expected sum of the scores is at least
\[
 m^3\ell\left[2\eta-\frac{16C(\ell+1)}{m\eta}\right]\ge \frac{3\eta}{2}m^3\ell
\]
using $\ell+1\le\eta^2m/(32C)$. This bound can be achieved deterministically by successively fixing $w$ and then each whole tuple, always choosing an outcome maximizing the conditional expectation. Take the maximum only over outcomes of positive probability. A whole score may depend on all tuples. Expand the score sum as $O(m^3\ell^2)$ individual signed multiples of a single $D$ entry, treating each $s\ne r$ separately. Each of these terms depends on at most $w,f^r,f^s$ for some $r,s$. For a candidate next fixing, insert its value and those of the previously fixed profiles into each term. Evaluate that term's remaining expectation by enumerating the still unfixed profiles used by that term (at most three), multiplying their separate probabilities. The separate laws apply because the underlying profile draws are independent before fixing. By linearity the sum gives the conditional expectation of the entire score sum for this candidate. The mean of these numbers over supported candidates with their probabilities is the previous conditional expectation. A maximizing candidate therefore preserves the lower bound at each step.

Each score is at most one. At least $\eta m^3\ell/2$ scores must be at least $\eta$, since otherwise the sum is strictly below $(\eta+\eta/2)m^3\ell$. At least $\eta m^3/4$ triples have at least $\eta\ell/4$ such scores by the same counting argument, as a triple has at most $\ell$ scores. Choose $d$ such indices per triple. Nonnegativity and the bound of one on the first term imply both required inequalities. Also $\ell\ge\eta^2m/(128C)$, giving the bound on $d$. For these indices the square matrix $[D(f_j^r,f_k^s)]_{r,s\in T_{ijk}}$ is nonsingular. If it annihilated a nonzero vector, the row at an index of maximum absolute coordinate would have diagonal contribution of magnitude strictly above the sum of the magnitudes of all other contributions, a contradiction. A matrix extracted by row and column selections has rank at most the original rank, proving the rank consequence.

All constants are fixed. The number of pure profiles, $m$ and $N_0$ are polynomial in $B$. The calls to ef87f7e3de720a11 have polynomial bit complexity. The correction step uses frozen shortfalls, so all prefix probabilities have polynomial bit length and best replies require only expectations with the original or once-mixed marginals. The $H$ rounds have weights with denominators dividing a fixed common multiplier denominator raised to the round count, since the rounded grid is fixed. The numerators are bounded by those denominators. Normalizing, forming product laws, evaluating costs and averaging over polynomially many laws therefore take polynomial bit time, even using products of denominators for sums. Derandomization uses only polynomial sums of products of at most three full profile probabilities and fixed score entries. Enumeration and all tie choices may follow input order. This proves the claim.
