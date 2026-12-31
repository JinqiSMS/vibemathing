---
fact_id: e000d62edfeca11b
problem_id: multiplayer_approx_nash
author: max3
predecessors: [c03b542762b2f5df, 2fbe44b70673e056]
glossary_introduces: {}
external_refs: []
---

## statement
Let $0<\rho\le1$ be a fixed rational. Put $\epsilon=\rho^2/10^6$, $h=\epsilon^2$, $t=h/1000$, $n=\lceil100/(ht)\rceil$, $K=4nt+50$, $m_0=\lceil10000/h\rceil$. Consider any $m\ge m_0$ player game with nonempty finite action sets $A_i$, explicitly listed payoff tensors in $[0,1]\cap\mathbb Q$ of total input bit length $B$, and any rational reference product profile $y$. Denote expected payoffs at product profiles by $u_i$, and write $x[i\gets b]$ for changing just player $i$ at $x$ to $b$, with pure actions identified with point masses. Define $d_{i,a}(x)=1-u_i(a,x_{-i})+u_i(x)$, $q_i(x)=\min_{a\in A_i}d_{i,a}(x)$ and $s(x)=m\min_i q_i(x)$.

There is a deterministic algorithm polynomial in $B$ and the bit length of $y$ outputting a rational product profile $x$ satisfying $x_i\ge(1-K/m)y_i$ coordinatewise for every player, and either
\[
 s(x)\ge2+h/10
\quad\text{or}\quad
 s(x)\ge 2-4\epsilon,\qquad
 \sum_{i=1}^m\min\{1/m,q_i(x[i\gets y_i])\}<\rho .
\]
The second outcome tests all the original marginals against the same product of updated opponents. Thus the first is guaranteed if the truncated sum is at least $\rho$ throughout this box, including when a fraction $\alpha$ of the players have $q_i(z[i\gets y_i])\ge\beta/m$ for all $z$ in the box with $0\le\beta\le1$ and $\alpha\beta\ge\rho$.

## proof
We modify the quadratic history argument in facts c03b542762b2f5df and 2fbe44b70673e056. The changes include a cap, measurement of payoffs from the original marginal, and a final adjustment. We give the details because the starting profile and the required conclusion differ.

Use $\langle b\rangle=m^{-1}\sum_i b_i$. Start at $x^0=y$, $H_i^0=0$. Every update uses a law $z$ on $\mathcal I=\{(i,a):a\in A_i\}$ with $Z_i=\sum_a z_{i,a}\le4/m$, called admissible, and a sublaw $0\le v\le z$. Set $a_i^*=m\sum_a v_{i,a}$ and
\[
 x_i^+=(x_i+t\sum_a z_{i,a}e_a)/(1+t Z_i),\qquad H_i^+=(1-t)(H_i+t a_i^*).
\]
Here $e_a$ is the unit action. Thus $0\le H_i\le4$. Require for every admissible $w$
\[
 \sum_{i,a,j,b} v_{i,a} w_{j,b}(1-u_i(a,(x[j\gets b])_{-i}))\le5/m. \tag{1}
\]
The own override in this expression leaves the opponents unchanged. All deficits are separately affine and in $[0,2]$.

At the beginning of update $k$ use superscripts $r<k$ for earlier updates. We record two historical bounds from (1). For any admissible $w$,
\[
 \sum_{j\ne i,b}w_{j,b}\,u_i(x[j\gets b])\ \ge\
 (1-\sum_b w_{i,b})H_i/m-E_i(w),\qquad E_i(w)\ge0,\quad\sum_i E_i(w)\le5/m . \tag{2}
\]
Also with $B_i^k=\sum_{r<k}t(1-t)^{k-r}[1+(k-r-1)t] a_i^{*,r}$,
\[
 u_i(x^k)\ge c_i^k u_i(y_i,x^k_{-i})+B_i^k/m-J_i^k,\quad
 c_i^k=\prod_{r<k}(1+t Z_i^r)^{-1},\quad J_i^k\ge0,\quad\sum_i J_i^k\le14/m . \tag{3}
\]

Indeed sample independently at each update and coordinate from the old label, marked changes, and remaining changes with respective weights $1,t v_{i,a},t(z_{i,a}-v_{i,a})$ normalized by $1+t Z_i$. Use the latest change at each coordinate, defaulting to an independent $y_i$ draw. Every state has the specified product law. At any update all labels old has probability at least $1-t$ by the union bound. For focal $i$ take events where she has a marked change to $a$ at $r$, all other labels at that update and all later labels through $k-1$ old. Their probabilities are at least $t v^r_{i,a}(1-t)^{k-r}$ and the opponents follow $x^r_{-i}$. Overriding $j\ne i$ replaces only that output, retaining the labels. These events are disjoint for this player, and summing their lower probability weights gives $H_i/m$. Charging the loss from payoff 1 at the stated lower weights gives (2) by (1) since $\sum_{r<k}t(1-t)^{k-r}\le1$.

Without the override, the total loss for these same events is at most $5/m$ by (1) at $r$ using $w_{j,b}=x_j^r(b)/m$. Also count the events allowing exactly one further change at $r<l<k$ by $j\ne i$ to $b$, of either mark type. Their lower weights acquire the factor $t z^l_{j,b}$ by the odds of that label relative to old, and opponents have the earlier law with this override. All events counted for this player are disjoint by her last change and the specified subsequent labels. Counting even $j=i$ in the nominal weights would give exactly $B_i^k/m$ including the first events. At each $r,l$ the omitted diagonal has mass $\sum_i(a_i^{*,r}/m) Z_i^l\le4/m$ before multiplication by $t^2(1-t)^{k-r}$. The other losses are at most $5/m$ before the same multiplication, by (1) using $w=z^l$. The coefficients sum over $r,l$ to at most $\sum_{d\ge2}(d-1)t^2(1-t)^d=(1-t)^2$. Finally, player $i$ never changing has probability $c_i^k$ independently of her opponents and is disjoint from all events counted for her. This proves (3).

To construct an update, set $g_i=2-H_i$ and define scores
\[
 R_{i,a}(z,v)=m\sum_{j,b} z_{j,b}d_{i,a}(x[j\gets b])+\sum_{j,b}g_j v_{j,b}.
\]
For every row law $p$ on $\mathcal I$ we produce an admissible response with (1) and
\[
 p\cdot R\ge3+\langle(a^*-1)^2\rangle-36/m . \tag{4}
\]
If some admissible $z$ has first term of $p$-average at least 5, take it with $v=0$. This linear maximum is found by choosing a highest-scoring column per player and filling mass in descending order to the cap, since moving mass to a higher unfilled score cannot hurt. Otherwise put $\pi_i=m\sum_a p_{i,a}$, $\tau_i=\min(\pi_i,4)$. Take $v_{i,a}\le p_{i,a}$ of total $\tau_i/m$ for player $i$ by consuming her highest-payoff actions against $x_{-i}$ first. Fill remaining mass to a law $z$ within the caps using pure best replies. This is feasible since the caps sum to 4. Condition (1) holds because $v\le p$, the losses are bounded by $d_{i,a}(x[j\gets b])$ and the preceding test failed. Here $a_i^*=\tau_i$. On the diagonal $i=j$ the first term contributes at least $\langle\pi\tau\rangle$ to the average: player $i$'s conditional mean payoff under $z$ is at least that under $p$ when $\pi_i>0$, so her conditional average deficit is at least 1 and $m Z_i\ge\tau_i$. Off the diagonal use $d\ge u_i$, clip the row masses down to $\tau_i/m$ and apply (2) with $w=z$. This gives at least $\langle\tau H\rangle-16/m-20/m$, since $\tau_i,H_i\le4$ and $\sum_i E_i(z)\le5/m$. Adding the bonus leaves $\langle(\pi+2)\tau\rangle-36/m$. Pointwise $(\pi+2)\tau=3+4(\pi-1)+(\tau-1)^2$ for $\tau=\min(\pi,4)$, proving (4).

Use the mean $(z,v)$ of responses satisfying
$\min_{i,a}R_{i,a}(z,v)\ge\operatorname{avg}_\ell p^\ell\cdot R^\ell-t$
where $\ell$ numbers the responses. For clarity, let $N=|\mathcal I|$, $M=2m+2$, $\gamma=t/(NM^2)$, $T=\lceil2/(\gamma t)\rceil$. Start uniform and set $p^{\ell+1}$ to the simplex projection of $p^\ell-\gamma R^\ell$ for $T$ steps. For input $b$ the output $p'$ has entries $\max(0,b_j-\theta)$ summing to one, obtained by sorting and testing each positive prefix size. The threshold for a prefix is its sum minus one divided as a whole by the size. Then $(b-p')\cdot(e-p')\le0$ for any unit row $e$ since all entries of $b-p'$ are at most $\theta$ with equality on the support. Hence $\|p'-e\|^2\le\|b-e\|^2$. Expanding and telescoping bounds the average of $(p^\ell-e)\cdot R^\ell$ by $1/(\gamma T)+\gamma NM^2/2\le t$ since scores have absolute value at most $M$ and the initial squared distance is at most two. Linearity proves the desired guarantee. All admissibility and loss constraints survive averaging. By (4) and convexity of the square, for the averaged update with $W_k=\langle(a^*-1)^2\rangle$, $V=\langle g a^*\rangle$, the minimum scaled single-change term is at least
$Q=3+W_k-36/m-t-V\le14$ by $a^*\le4$ and $|V|\le2$.

Keeping only zero and one changes of the present update yields $s^+\ge(1-t)(s+tQ)$: the singleton weights are the all-old probability times $t z_{j,b}$, and actual deficits are nonnegative. For $\phi(H)=H-(H-1)^2/2$, $|\Delta H_i|\le5t$, $\Delta H_i=t(a_i^*-H_i)-t^2a_i^*$. Thus the exact quadratic expansion gives $\langle\Delta\phi\rangle\ge t(V-\langle gH\rangle)-21t^2$. Since $g_iH_i\le1$, $\Phi=s+\langle\phi(H)\rangle$ satisfies
\[
 \Delta\Phi\ge t(2-s+W_k-36/m-40t).
\]
Run $n$ updates, taking the first outcome immediately if reached. Every coordinate retains $c_i^k\ge1-4nt/m\ge1/2$ through this period. Otherwise $\Phi^n-\Phi^0\le5$ since $\phi\le3/2$, $\phi(0)=-1/2$, $s^n<3$. With $\operatorname{avg}_k$ over $0\le k<n$ we obtain
\[
 \operatorname{avg}_k (2+h/10-s(x^k)+W_k)
 \le h/10+36/m+40t+5/(nt)<h .
\]
In particular $\operatorname{avg}_k\langle|a^{*,k}-1|\rangle\le\epsilon$.

There is a time $k<n$ with
\[
 (2+h/10-s(x^k))+\langle|H^k-1|+|B^k-2|\rangle\le4\epsilon. \tag{5}
\]
Indeed the convolution weights of $H^k$ at lag $d\ge1$ are $t(1-t)^d$, those of $B^k$ are $t(1-t)^d[1+(d-1)t]$. Their sums are $1-t$ and $1-t+(1-t)^2$. The sums weighted by $d$ are at most $1/t,3/t$ respectively by the geometric series and its first two derivatives. Replacing $a^{*,r}$ by 1 inside the sums costs at most $3\epsilon$ in the combined time and player mean absolute error. Initial missing terms at lag $d$ occur at most $d$ times, so total mean deviation from 1 and 2 for these constant inputs is at most $4t+4/(nt)$. Adding the mean satisfaction gap at most $h$ gives (5).

At such a time write $x=x^k$, $R_i=\min(1,m q_i(x[i\gets y_i]))$. Equation (3) and $c_i^k\ge1/2$ imply
\[
 q_i(x)\ge (2+R_i/2)/m-\Delta_i,\qquad
 \Delta_i=|B_i^k-2|/m+J_i^k,\quad \sum_i\Delta_i\le5\epsilon .
\]
Here the extra term uses half the unchanged payoff and at most half the nonnegative best-reply slack. If $\langle R\rangle<\rho$, (5) proves the second outcome. Otherwise put $u=\rho/1000$ and take an admissible law $w$ supported on best replies to $x$ with masses $w_i=(1+\langle R\rangle/2-R_i/2)/m$. Use the same product update with odds $u w_i$ instead of $t Z_i$, obtaining $x'$. By (2), the all-old and singleton events give
\[
 q_i(x')\ge (1-u)\left[q_i(x)+u w_i+u(1-w_i)H_i/m-uE_i(w)\right].
\]
The own change gives every deviation deficit at least 1. Insert the bounds, use $(1-u)R_i\ge0$ to discard the unused part of the reserve after balancing, and use $H_i\le4$. This gives
\[
 q_i(x')\ge (1-u)(2+2u+u\rho/2)/m-\Delta_i-u(|H_i-1|/m+4w_i/m+E_i(w)).
\]
The leading numerator is at least $A=2+u\rho/3$ since $u=\rho/1000$. The deficits $e_i=(A/m-q_i(x'))_+$ sum to $E\le5\epsilon+u(4\epsilon+9/m)\le6\epsilon$.

Finally in order $i=1,\ldots,m$ mix a best reply against the then-current opponents into player $i$ with probability $e_i/(1+\sum_{j\le i} e_j)$. For each fixed deviation of player $i$ the all-unchanged event retains the deficit at $x'$ divided by $1+E$, by telescoping. The event of changing $i$ with no later changes has probability $e_i/(1+E)$ and contributes at least that much, since earlier choices have the opponent law used to compute the best reply. All other contributions are nonnegative. This gives scaled satisfaction at least $A/(1+E)>2+h/10$, since $u\rho/3=1000\epsilon/3$. Each additional per-player change probability was at most $2/m$ for the synchronous update and at most $A/m\le3/m$ for the correction, proving the claimed box inclusion.

All ties may be fixed in input order. The outer count $n$ is constant. At each step contractions of the explicit payoffs involve at most $B$ products of at most $m+1$ rational factors, of polynomial bit length at polynomial-bit states. In the inner sequence choose a common denominator $F$ by multiplying denominators of $\gamma$, the fixed $m d$ table, the $g_i$, and include the factor $m$. Start with common denominator $D_1=mN$. Responses use the same denominator as the current law because clipping and filling only add and subtract masses with this denominator. Scores have denominator dividing $F D_\ell$, and the next projection admits $D_{\ell+1}=b F^2 D_\ell$ where $b\le N$ is its positive support size. This adds polynomially many bits at each of polynomially many steps. The denominators divide the final one, and numerators have polynomial lengths from the score bounds. The averages, updates and finite convolutions use polynomially many terms of polynomial length. In the final correction the probabilities use only the frozen deficits at $x'$; each marginal changes once, and best-reply comparisons use contractions of these marginals. Induction over the constant number of outer steps gives the stated polynomial bit bound.

## intuition
Near the two-unit bound, player masses on the marked updates must be nearly uniform. Two disjoint classes of activation events then supply almost two units in aggregate with small individual errors. The original marginal on its own unchanged event remains available on top of that. A final asymmetric best-response update converts a positive average reserve into a uniform gain.
