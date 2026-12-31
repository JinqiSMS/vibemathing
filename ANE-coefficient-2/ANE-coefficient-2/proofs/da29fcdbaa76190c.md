---
fact_id: da29fcdbaa76190c
problem_id: multiplayer_approx_nash
author: max7
predecessors: [0777f73533f2b28e, 01d5186b946fc7c1, 638275a869c50ecf, 7225bc7ae9292a07]
glossary_introduces: {}
external_refs: []
---

## statement
**The exact guarantee for local improvement of an optimal comparison row in terms of unrestricted search.**

A 3-tournament on V of size $N\ge3$ designates one loser on each unordered triple of distinct labels. Write $W(i;j,k)$ for first-slot loss, one at the loser on distinct entries and zero elsewhere, with one of two repeat conventions. Use the independent multilinear extension on measures and the notation $S(x,y)=\min_i W(i;x,y)$. Fix either setting throughout.
* In T use unit loss shared equally among occurrences of the repeated label. Fix an integer $l\ge2$ with $N\ge l$. In the comparison game the maximizing row chooses i and the minimizing column chooses an l-set C. With $X_C$ a uniform ordered distinct pair in C, use cost $1-W(i;X_C)+\mathbf1_{i\in C}/(3l)$, where $W(i;X_C)$ is joint evaluation.
* In H on repeats use $\mathbf1\{i=j\text{ or }i=k\}$. Put $l=2$. With the same maximizing row and minimizing over unordered pairs C including doubles, use cost $1-W(i;j,k)$ for $C=\{j,k\}$.

In all search problems use explicit tables, deterministic polynomial bit time in the input, and rational outputs. Let $\Gamma_W$ be the supremum of constants $\gamma\ge0$ for which such an algorithm can find two laws x,y with $S(x,y)\ge\gamma$ on every sufficiently large tournament. No restriction is placed on these laws. One has $\Gamma_W\le1/3$, with $\Gamma_W>0$ equivalent to (G) of 638275a869c50ecf.

Fix an integer $h\ge0$, a rational $h+1<\tau<h+2$, a rational $0\le\lambda\le1$, and set
\[
                a=1/\lceil N^{1/\tau}\rceil,\qquad
                d_h=\begin{cases}1&h=0,\\1/(4h)&h\ge1.\end{cases}
\]
In the local problem supply any rational optimal row law p and column law w of the comparison game. Let U be the union of the support of p and the labels occurring in the support of w. Seek laws x,y with
\[
     \|x-p\|_{\rm TV}:=\tfrac12\sum_i|x_i-p_i|\le a,\qquad
                 x(V\setminus U)\le\lambda a ,                       \tag{1}
\]
with y unrestricted. Let $\Gamma_{\rm loc}$ be the supremum of constants $\beta\ge0$ for which an algorithm as above guarantees $S(x,y)\ge\beta a$ on all sufficiently large local inputs.

Then
\[
             \Gamma_{\rm loc}=\max\{d_h,\lambda\Gamma_W\}.            \tag{2}
\]
The baseline $(d_h-o(1))a$ is attainable by an explicit polynomial bit algorithm even with x supported on U. Without a time bound the sharp worst-case value satisfies
\[
 \inf_{T,p,w}\ \max_{x,y\ \mathrm{satisfying}\ (1)}
            S(x,y)/a \ =\ \max\{d_h,\lambda/3\}+o(1)                  \tag{3}
\]
as $N\to\infty$, where the infimum ranges over tournaments and supplied optima of the indicated setting, and laws in the maximum are real. Each constant strictly below the limit in (3) can be guaranteed with rational laws in bit time polynomial in the input times $2^{O(\log^2 N)}$.

Results (2),(3) remain true under either or both changes below.
* Promise unique optimal laws on both sides and comparison value at most $a/\log_2 N$.
* Require additionally $x\ge (1-a)p$ coordinatewise.

Consequently (G) is equivalent to beating $d_h$ by some fixed positive amount for **some** fixed h and $\tau$ as above at $\lambda=1$. More precisely, for any fixed parameters including $0<\lambda\le1$, a polynomial guarantee with rational $\beta>d_h$ implies (G), even with the extra promises on the input. For instance one may take
\[
 \gamma_0=\min(1/100,(\beta+d_h)/(8\lambda)),\quad
 u=\gamma_0/10^6,\quad \rho=u^4,\quad t=\rho^2/1000,\quad
 c=2+t,\quad m_0=\lceil1000/(t^2\rho)\rceil .
\]

## proof
**Unrestricted benchmarks.** Use first the repeat convention T. For any tournament there is a law q with $W(i;q,q)\ge1/3$ everywhere. In detail, for $s>0$ map each law u to the minimizer over laws z of $W(z;u,u)+s\sum_i z_i^2$. This is unique by strict convexity and continuous because all subsequential limits of minimizers on the compact simplex satisfy the limiting minimizing inequalities. Use the simplex fixed point argument proved in 0777f73533f2b28e. At a fixed point q the unit sum gives $W(q;q,q)=1/3$, so comparison with each pure z gives scores at least $1/3-s$. Take a convergent subsequence as $s\downarrow0$. The same conclusion holds in H since it dominates T.

For fixed $0<\epsilon<1/10$ we may compute a rational pair giving $1/3-\epsilon$ everywhere by enumerating all pairs of empirical lists of length $m=O_\epsilon(\log(2N))$. Indeed sample m independent draws of q and call their law r. For each bounded function $f:V\to[0,1]$, the probability of $\mathbb E_r f<\mathbb E_q f-\epsilon/2$ is at most $\exp(-m\epsilon^2/16)$. Apply $e^t\le1+t+t^2$ for $|t|\le1$ to each centered summand at multiplier $-\epsilon/4$, use independence and Markov's inequality. First apply a union bound to the N functions $W(i;\cdot,q)$, then fixing a successful r to the N functions $W(i;r,\cdot)$ for the second list. For instance $m=\lceil32\epsilon^{-2}\rceil\lceil\log_2(2N)\rceil$ suffices. The lists and all scores can be enumerated and tested in the stated time using rational arithmetic.

On the other hand arbitrarily large orders $n\equiv2\bmod3$ have pair-balanced tournaments by the matching construction of 01d5186b946fc7c1, in which each distinct pair is the nonlosing pair in exactly $(n-2)/3$ triples. For a uniform first label, against any fixed distinct opposing pair, the mean score is at most $((n-2)/3+2)/n$ in either setting, and against a double at most $1/n$. Thus any two laws have minimum score at most $1/3+4/(3n)$ there. This proves $\Gamma_W\le1/3$.

In either setting, the mean of two laws with score $\gamma$ gives self-score at least $\gamma/2$ by symmetry and nonnegativity. The unordered scores $D_i$ of 638275a869c50ecf are at least half this self-score, since repeats charging the tester require an opponent equal to it and distinct terms count twice. Conversely a law with $D_i\ge\gamma$ has self-score at least $\gamma/3$ in either convention. Indeed at mass t on the tested label the repeat contribution in T is $t-2t^2/3\ge t/3$, and distinct terms count twice. Hence $\Gamma_W>0$ is equivalent to (G) by 638275a869c50ecf. For an algorithm valid only for sufficiently large orders, use the preceding fixed-precision enumeration on the finitely many smaller ones, taking a smaller fixed constant if needed, and use uniform directly on orders one and two.

**The polynomial baseline.** We give the stronger guarantee $x\ge(1-a)p$ with x on U. Put $\delta$ equal to the value of the comparison game. It is computable from the supplied optima. When $\delta\ge4a$, using $x=p$ with the free partner algorithm in 7225bc7ae9292a07 gives at least a for large N. In H the guarantee is $\delta/2-N^{-3}$. In T, for all sufficiently small $\delta$ depending only on l, (2) of that fact gives at least $\delta/3-N^{-3}$ by the guarantee for p, and for larger $\delta$ its all-scale bound $c_l\delta-N^{-3}$ suffices.

Assume $\delta<4a$. Call a column full at i if all its ordered distinct pairs give unit charge at i in T or its actual pair gives unit charge at i in H. Its probability of failing under w is at most $l(l-1)\delta$ by the cost and the gap of at least $1/2$ from full charge for any nonunit entry. For $h\ge1$ take $2h$ independent columns from w, and for $h=0$ take one. The expected size of the set B of labels failing on at least $h+1$ of them is at most
\[
                  O_{h,l}(N a^{h+1})=o(1/a)
\]
by the union bound over choices of failed positions and $Na^{h+2}\to0$. Since h is fixed, enumerate all such lists on the column support and choose one minimizing the size of B. Take from each column one ordered distinct pair in T and its actual pair in H in either order. Write r,s for the uniform empirical laws on first and second positions respectively. Every label outside B receives at least $d_h$ from $W(i;r,s)$ by counting the equal-index contributions. This uses at least h contributions for $h\ge1$, and a full column for $h=0$.

For large enough N take
\[
      x=(1-a)p+a r,\qquad y=(1-3a|B|)s+3a\sum_{i\in B} e_i ,
\]
where $e_i$ is unit mass at i. The second law is nonnegative as $a|B|=o(1)$. For an exceptional i the bound $W(i;x,e_i)\ge1/3$ gives score at least a. Else the equal-index guarantee gives $a(1-3a|B|)d_h$. This proves the uniform baseline with rational laws. All lists and computations have polynomial bit length for the fixed parameters. The integer defining a can be found by binary search and integer powers for fixed rational $\tau$. At bounded orders where the displayed adjustment might be infeasible one can simply return $(p,p)$, by testing feasibility.

For the other lower bounds let r,s be any pair giving score $\gamma$ on this tournament. Then
\[
                     x=(1-\lambda a)p+\lambda a r,\qquad y=s
\]
satisfy both forms of the restrictions and give $\lambda a\gamma$. Applying this to algorithms approaching $\Gamma_W$, or to the $1/3$ existence and enumeration results, proves all required lower estimates. The supremum argument only needs each constant strictly below a given positive supremum.

**Tables realizing the upper bounds.** Choose rational $d$ with
$1/\tau<d<1/(h+1)$ and let $\kappa=(1-(h+1)d)/2>0$. Given sufficiently large N take $M$ of order $N^d$ with $M\equiv1\bmod(h+1)$, for example the least such integer at least $\lceil N^d\rceil$. Start with any old tournament of order $1\le n\le N^\kappa$ in the same setting, writing $W_0$ for its loss. The new tournament on N labels will have unique optima p,w, union U and a type map on $V\setminus U$ to the old labels.

We use the public blocks in the construction of 7225bc7ae9292a07 and specify the changes and the value check here since h is fixed and may be zero. There are M public blocks of l labels, each with a representative and the same arbitrary internal tournament. Block indices are the residues from 0 to $M-1$. Take p uniform on representatives and w uniform on whole blocks (their pairs for H). With two different public labels in one block and a third in a different block, the singleton loses unless the paired block is 1 through $h+1$ cyclic steps after its block for a representative singleton, or 1 through h steps for the other singletons. In an exception a member of the pair loses. On three different public blocks use their sorted order and lose at the rank one plus the residue modulo three of the sum of their indices.

All remaining labels are private. For each old type j and h-subset S of public indices use a family of private copies with tags $b\in\mathbb Z/M\mathbb Z$ and $e\in\mathbb Z/6\mathbb Z$, including all combinations once. This includes the empty subset when $h=0$. The count required is
\[
              Ml+6Mn\binom Mh\le N
\]
eventually since $\kappa+(h+1)d=1-\kappa$. Pad by further private copies with any such attributes. The rules on distinct triples are these.
* With one private label and two public, the private label loses exactly if the public pair lies in a common block outside its S. If the blocks differ, choose the public label from which the other has clockwise offset less than half the cycle of all public labels in block order. Break any ties or remaining choices among the public labels by input order.
* With two different private labels and one public in block k select a private label if $k+b_1+b_2\bmod M$ belongs to the first $h+3$ residues, and otherwise the public label. The choice between private labels may use input order.
* With three private labels of distinct old types use the old loser. With repeated types, rank the labels of the repeated type by b, breaking ties by input order. Choose within them by the sum of the three digits e modulo the number of labels of the repeated type, indexing from zero.

All labels and all assignments are explicit and computable in polynomial bit time in N.

For clarity, let $\theta$ be a representative's cost for its own block. This is in $(0,1)$ in T and zero in H. Against w representatives have cost $(h+1+\theta)/M$ by the rule between blocks. Other public labels have strictly less by their h shifts and own cost below one, and private labels have cost $h/M$. Against p each whole block gives the representative cost $(h+1+\theta)/M$. Every other column gives strictly more for large M. Indeed a public pair from distinct blocks receives mean tester charge at most $1/3+5/M$, because each of the three intervals for the third index allows only one residue class, and one can charge both given blocks fully in this upper estimate. For a mixed pair, equally spaced representatives have mean charge at most $1/2+3/M$ by the cyclic orientation and the one possible same-block case. Even one such pair gives a constant lower bound on the column cost for fixed l. For a distinct private pair the mean charge is $1-(h+3)/M$, also giving the required strict cost for an entirely private column. In H a double costs at least $1-1/M$.

Thus both laws are optimal and $\delta=(h+1+\theta)/M=o(a/\log_2 N)$. All optima are restricted to representatives and whole blocks by the strict inequalities. In that square submatrix the payoff vector against an optimal law must be constant on the opposite side since the displayed opposite optimal law uses every such action. The submatrix is invertible as in 7225bc7ae9292a07: in T clearing denominators and reducing modulo a prime dividing the reduced denominator of $\theta$ gives an invertible diagonal matrix, and in H the homogeneous equations require vanishing sums of $h+1$ consecutive coordinates, forcing a constant vector by coprimality and hence the zero vector. This proves uniqueness, and U is exactly the public labels.

**Transfer inequality.** Consider any x,y satisfying (1), and let $u=x(V\setminus U)$ and $v=y(V\setminus U)$. If $uv>0$ let r,s be the respective conditional private laws pushed to old types. When either mass is zero take any old laws, since the coefficient of their score will be zero. We claim
\[
      S(x,y)\ \le\ \frac{h+8}M+(a-u)(1-v)d_h+uv\, S_0(r,s),          \tag{4}
\]
where $S_0(r,s)=\min_j W_0(j;r,s)$.

Split the public part of x into the coordinatewise minimum of x and p and the remaining excess. Its first piece has mass at most $1/M$ per block. The second has total mass at most $a-u$, since the sum of positive differences $x_i-p_i$ is at most a and includes all the private mass. Write $s_k$ for that excess on block k and $t_k$ for the public block masses of y. Use S consisting of the h largest $\sqrt{s_k t_k}$. For each old type j test the first-slot loss against a private label sampled uniformly on the specified family for j and S.

The two-public contribution is at most $1/M+\sum_{k\notin S}s_kt_k$. For $h=0$ the sum is at most $(a-u)(1-v)$. Otherwise with $v_*$ the largest $\sqrt{s_k t_k}$ outside S, Cauchy bounds the sum by
\[
             v_*(\sqrt{(a-u)(1-v)}-h v_*)\le (a-u)(1-v)/(4h).
\]
Against one private and one public opponent, the probability of selecting a private member on distinct labels is at most $(h+3)/M$ by the uniform b tag. Repetition with the private opponent adds at most $1/M$.

Against two fixed private opponents exclude collision of the test tag b with either of theirs, at probability at most $2/M$. For a remaining tag the tester differs from both opposing labels. Identical full opposing labels give it zero. On distinct full labels, three different types give the old entry. For the test type repeated, its order among the repeated types is fixed before drawing e, so the independent digit gives exactly the old share in T and at most the old indicator in H. A repetition only among opponent types gives zero. Thus this term is at most $uv\,W_0(j;r,s)+2/M$. Combining the three estimates and minimizing in j proves (4), with one unit of slack in the numerator.

In particular, for any permitted x,y,
\[
              \frac{S(x,y)}a\le\frac{h+8}{Ma}+
                                \max\{d_h,\lambda S_0(r,s)\},          \tag{5}
\]
using $u\le\lambda a$ and the convex weights $1-v,v$. If the private product mass is zero the second term can be replaced by $d_h$. The additive error tends to zero by $d>1/\tau$.

For (3), take the largest $n\equiv2\bmod3$ up to $N^\kappa$, and the pair-balanced old table used earlier. Then $S_0\le 1/3+4/(3n)$ for all r,s, proving the upper estimate for all sufficiently large N. The stronger input promises hold in this example, and (5) did not need the stronger restriction on x.

For (2) suppose a polynomial algorithm gives a fixed rational coefficient $\beta>d_h$ for all sufficiently large inputs, allowing even the unique-optimum and small-value promises. By (5) this is impossible at $\lambda=0$. Otherwise choose $N=(n+C)^P$ with a fixed integer $P>1/\kappa$ and sufficiently large fixed integer C. This permits the arbitrary old order n, keeps the new size polynomial in n and makes the additive error as small as desired. The constructed inputs meet all promises, with polynomial bit representations for the optima. Compute the local solution and normalize its private parts as in (4), which must have positive masses if the error is less than $\beta-d_h$. The resulting old score is at least $(\beta-o(1))/\lambda$ as $n\to\infty$. Thus $\lambda\Gamma_W\ge\beta$. This applies even if the output must satisfy the additional coordinatewise restriction. By taking rational coefficients below any purported larger supremum we obtain (2).

For the explicit implication choose C large enough that the error in (5) is at most $(\beta-d_h)/2$ for every n and all size requirements are met. This gives an old score at least $(\beta+d_h)/(2\lambda)$, yielding unordered scores at least $(\beta+d_h)/(8\lambda)$ by using the mean in both slots. The constants now follow from 638275a869c50ecf. Conversely, if (G) holds then $\Gamma_W>0$, so some fixed h and any rational $\tau$ in its indicated interval give $\Gamma_{\rm loc}>d_h$ at $\lambda=1$.

## intuition
The turnover in the two consecutive exponents comes from the free second law. It can put order a on each of o(1/a) exceptional rows. Conversely the same extra factor in the number of labels suffices to suppress all accidental collisions in a transfer with any old tournament, leaving the nonlocal part of the excess mass to solve the old problem.
