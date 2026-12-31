---
fact_id: 4fd843f1fdf4cf7a
problem_id: multiplayer_approx_nash
author: max3
predecessors: [25450d4e9342bdaa, 0777f73533f2b28e]
glossary_introduces: {}
external_refs: [{"key": "Onn07", "authors": ["Shmuel Onn"], "title": "Convex Discrete Optimization", "arxiv": "math/0703575", "year": 2007, "cited_for": "Proposition 3.6, bounded feasible region case for polynomial-time rational linear feasibility, with binary encoding as on pages 9–10."}]
---

## statement
Fix an integer $k\ge1$ and a rational $0<\rho\le1/(100(k+2)^2)$. Set
\[
 \alpha=\rho^2/1000,\quad \delta=\alpha^3,\quad h=\delta/1000,\quad
 \tau=h^4,\quad t=\tau^2/1000,\quad m_0=\left\lceil10^5(k+3)/(t^2\delta)\right\rceil.
\]
Consider the promised search problem of 0777f73533f2b28e for $m\ge m_0$. Namely, let $D$ be a finite set partitioned into $m$ nonempty groups, $N=|D|$. Let $S:D^2\to[0,1]$, $L:D^3\to[0,1]$ be explicit rational arrays zero when groups coincide, with $L$ symmetric in the last two arguments, extended to laws by independent draws. Write
\[
 \mathcal K=\{y\in\Delta(D):\max_i y_i\le 5/m,\quad
 \sum_i |y_i-1/m|\le\tau,\quad \max_{z\in D}S(y;z)\le 5/m\},
\]
where $y_i$ are group masses. Assume $L(y;y,y)>1/3-\delta$ for every $y\in\mathcal K$.

Given also any prescribed rational law $p$ on $D$, a deterministic algorithm in polynomial bit time in the input for fixed $k,\rho$ gives either

* an answer to the search, i.e. a law $v$ with entries multiples of $1/(m^2N)$ and $\max_{z\in D}L(y;v,z)>5/(mt^2)$ for every $y\in\mathcal K$, or
* a finite uniform list of rational laws $Y\in\mathcal K$ (draw a list index uniformly and use its law), of mean $Q=\mathbb E Y$, with all of the following simultaneous properties.

Every listed law satisfies $\max_{z\in D} L(Y;p,z)\le\delta$ and $L(Y;Y,Y)\le 1/3+\delta$. For every $0\le j\le k$ let $W$ consist of $j$ conditionally independent draws from $Y$ given the list index. For **every** map $Z:D^j\to\Delta(D)$ and **every** map $X:D^j\to\mathcal K$ one has
\[
 \mathbb E L(Y;Y,Z(W))\le \frac12-\frac1{(j+1)(j+2)}+2\delta,\qquad
 \mathbb E L(X(W);Y,Y)\ge\frac2{(j+1)(j+2)}-4\alpha.
\]
Here $D^0$ is a singleton. In particular an adversary given one draw still incurs expected loss at least $1/3-4\alpha$ against the two fresh conditionally independent draws, and without an observation this is at least $1-4\alpha$.

In addition, the single law $Q\in\mathcal K$ satisfies for every $x\in\mathcal K$
\[
 2L(x;x,Q)+L(Q;x,x)\ge1-12\alpha .
\]
For every $r\in\mathcal K$ with $\max_z L(r;Q,z)\le\delta$ one has
\[
 L(x;r,Q)+L(Q;r,x)\ge1-\rho/2\qquad(x\in\mathcal K).
\]
Consequently $L(Q;r,x)\ge1-\rho$ if also $\max_z L(x;r,z)\le\delta$ or $\max_z L(x;Q,z)\le\delta$.

## proof
Use the ordered sampling idea of 25450d4e9342bdaa in the search setting of 0777f73533f2b28e. All sums and tests below use independent extensions at fixed laws.

First, for any input law $u$, round it to a grid law $v$ by flooring in units $1/(m^2N)$ and adding the remaining units to different coordinates with nonzero fractional parts, in input order. This gives $\|v-u\|_1\le1/m^2$. Test feasibility of
\[
 y\in\mathcal K,\qquad L(y;v,z)\le5/(mt^2)\quad(z\in D).
\]
If infeasible return $v$. Else take a rational solution $y$, so $\max_z L(y;u,z)\le6/(mt^2)$. This is a bounded linear feasibility test. Specifically, introduce variables $a_i\ge\pm(y_i-1/m)$ with $\sum_i a_i\le\tau$, express equalities as opposite inequalities, and clear denominators by positive products in each row. We use the bounded-polyhedron case of Khachiyan's polynomial-time linear programming theorem as recorded by Shmuel Onn, Convex Discrete Optimization, arXiv:math/0703575v1, Proposition 3.6. Its statement for binary integer data $A,b,w$ is that one can in polynomial time report emptiness of $\{x:Ax\le b\}$, report unboundedness of the linear objective $wx$ above, or give an optimal vertex for maximizing $wx$. Here the polyhedron is bounded by the simplex and $0\le a_i\le \tau$, hence has vertices when nonempty, and $w=0$. The source uses binary length in the Turing model, with rational output, so it applies also after our rowwise clearing with bit length bounded by sums of entry lengths.

Set $n=\lceil 4/\delta\rceil$. Suppose for the moment that for each $0\le j\le k$ a stochastic kernel $T_j:D^j\to\Delta(D)$ is specified by rational data. Construct $y_1,\ldots,y_n$ successively. With $y_{<l}$ the mean of the first $l-1$ laws, or any fixed point mass if $l=1$, use the preceding test with $u$ the equal-weight mixture of the following $k+3$ laws:
\[
 p,\qquad y_{<l},\qquad
 T_j[y_{<l}]=\mathbb E_{W\sim y_{<l}^{\otimes j}}T_j(W)\quad(0\le j\le k).
\]
Unless an answer was already returned, let $y_l$ be its solution. By nonnegativity the loss $L(y_l;q,z)$ for each displayed component $q$ and every $z\in D$ is at most $6(k+3)/(mt^2)\le\delta/10$.

Let $Y$ be the mean of these $n$ laws. It belongs to the convex set $\mathcal K$, and satisfies the claim against $p$. Conditional on a first stage $l$ in $L(Y;Y,Y)$, either of the last two stages being earlier gives loss at most $\delta/10$ in conditional expectation. Indeed, partition by whether the second draw is earlier, and if it is not, by whether the third is earlier. A draw conditioned on being earlier has law $y_{<l}$, and the other argument may have any independent law. In the same way for $L(Y;Y,T_j[Y])$, the loss is at most $\delta/10$ in conditional expectation if the second draw is earlier or if all $j$ kernel inputs are earlier, including the vacuous case $j=0$. The probability neither condition holds is
\[
 (1-s_l)(1-s_l^j),\qquad s_l=(l-1)/n
\]
with $s^0=1$. The function on $[0,1]$ is decreasing in the weak sense with range in $[0,1]$, so the left Riemann mean is at most $1/n$ above the integral, by comparison with the right mean. The integral equals $1/2-1/((j+1)(j+2))$. The diagonal uses the same estimate with $j=1$. This proves the diagonal claim and, for the supplied kernels,
\[
 L(Y;Y,T_j[Y])\le 1/2-1/((j+1)(j+2))+\delta .
\]

We now generate a common list working against all kernels. Put $\beta=\delta/(10N^k)$ and $H=\lceil N/\beta^2\rceil$. For each $j$, each word $w\in D^j$ and output $z\in D$ start a weight of one. At each of $H$ rounds use as $T_j(w)$ the normalized weights for $j,w$ and generate $Y$ as above, returning immediately in case of an answer. Then for each triple of indices set
\[
 G_{j,w,z}=\Pr_{Y^{\otimes j}}(w)L(Y;Y,z),
\]
round down to $\widehat G_{j,w,z}$ on a grid of mesh $1/\lceil1/\beta\rceil$, and multiply that weight by $1+\beta\widehat G_{j,w,z}$.

For fixed $j,w$, the log of the total final weight is at most $\log N$ plus $\beta$ times the sum of the rounded means against the played distributions, since $\log(1+z)\le z$. Each output's log weight is at least $\beta$ times its rounded cumulative gain minus $H\beta^2$, by $\log(1+z)\ge z-z^2$ on $[0,1]$ (differentiate). Comparing, restoring exact gains, and taking convex combinations, any fixed output law has average gain at most the played average plus
$2\beta+\log N/(\beta H)\le3\beta$. Sum over the at most $N^k$ words for a fixed $j$. The played gains sum in each round to $L(Y;Y,T_j[Y])$. This proves the first asserted bound against all $Z$ with $Y$ chosen uniformly from these rounds.

For $Y$ in this list and arbitrary $x\in\mathcal K$ define
\[
 A=2L(Y;Y,x)+L(x;Y,Y),\qquad F=2L(x;x,Y)+L(Y;x,x).
\]
Apply the promise at $(Y+\alpha x)/(1+\alpha)$ and use the diagonal upper bound at $Y$ and $L(x;x,x)\le1$. The expansion gives
\[
 (1+\alpha)^3(1/3-\delta)\le1/3+\delta+\alpha A+\alpha^2 F+\alpha^3.
\]
Using $F\le3$ yields $A\ge1-2\alpha-2\alpha^2/3-9\delta/\alpha\ge1-3\alpha$. This pointwise bound holds with $x=X(W)$, and taking expectations and subtracting the first kernel bound twice gives the second one since $4\delta\le\alpha$.

For fixed $x$ the first kernel bound at $j=0$ gives $\mathbb E A\le1+4\delta$. Now average the cubic expansion and divide by $\alpha^2$ to get
\[
 \mathbb E F\ge1-2\alpha/3-9\delta/\alpha^2-4\delta/\alpha\ge1-12\alpha.
\]
Linearity in $Y$ identifies the left side as $B(x)=2L(x;x,Q)+L(Q;x,x)$. If $r$ satisfies the stated response condition, $B(r)\le1+2\delta$. Write $b=\rho/10$. Expanding $B((r+bx)/(1+b))\ge1-12\alpha$ and using $B(x)\le3$ gives
\[
 L(r;x,Q)+L(x;r,Q)+L(Q;r,x)
 \ge1-b-\frac{\delta+6\alpha(1+b)^2}{b}.
\]
Since $L(r;x,Q)\le\delta$ by symmetry, the claimed inequality follows from $b+(\delta+6\alpha(1+b)^2)/b+\delta\le\rho/2$ by the parameter choices. The last implication follows by subtracting at most another $\delta$.

There are polynomially many kernel entries and rounds for the fixed parameters. Rounded factors have polynomial bit length and we store unnormalized products, using only polynomial bit lengths for the weights over $H$ rounds. Each individual feasibility system uses a rounded grid law, so even repeated calls have polynomial output size independent of the precision of earlier laws. Averages, kernel expectations, rounding and loss computations use polynomially many sums of products of bounded degree in these data, which have polynomial bit length by products of denominators. This proves the algorithmic claim.

## intuition
Predictors seeing k observations can be included on a prefix of the sequence generating an ordered near-minimum of the cubic. Simultaneous multiplicative weights against conditional output laws and two uses of the cubic expansion give posterior loss bounds and a uniform quadratic constraint linear in the list mean.
