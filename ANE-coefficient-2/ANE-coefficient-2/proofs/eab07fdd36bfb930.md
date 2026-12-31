---
fact_id: eab07fdd36bfb930
problem_id: multiplayer_approx_nash
author: max4
predecessors: [be5687861b4553be, 638275a869c50ecf]
glossary_introduces: {}
external_refs: []
---

## statement
**A sharp information criterion for finding a product from a joint tournament law. All Rényi orders above one half.**

On a finite nonempty set V let a 3-tournament T designate one loser per unordered triple of distinct vertices. Write $T(i;j,l)$ for first-slot loss, dividing a unit equally among occurrences of the repeated vertex on repetitions. Average independently on laws or sublaws, and use $T(i;W)$ for a joint measure in the last two slots. Let $D_i(x)$ be $x_i$ plus the sum of $x_jx_l$ over unordered distinct pairs outside i designating i. This applies also to sublaws. H at $\gamma$ asks for a rational law x with every $D_i(x)\ge\gamma$.

For joint probability laws W and P on $V^2$ use natural logarithms and
\[
 {\cal D}_a(W\|P)=
   \frac{1}{a-1}\ln\sum_{ij} W_{ij}^a P_{ij}^{1-a}\quad(a\ne1),\qquad
 {\cal D}_1(W\|P)=\sum_{ij:W_{ij}>0}W_{ij}\ln(W_{ij}/P_{ij}).
\]
Terms with zero W mass are zero. Use infinity at a support violation for $a\ge1$ or a zero sum for $a<1$. Put $J_a(W)=\inf_{u,v}{\cal D}_a(W\|u\otimes v)$ over all real vertex laws u,v. For $a=1$ this is mutual information by the divergence decomposition into the value at the marginal product plus the two marginal divergences. Define
\[
        B=\frac{2a}{2a-1},\qquad c_a=
      \begin{cases}
         (a\ln B-\ln 2)/(a-1), & a\ne1,\\
         \ln 2-1,& a=1 .
      \end{cases}
\]

Fix any rational $1/2<a<\infty$. Let $0<\eta\le1/2$ be rational and set
\[
 (\sigma,C)=
 \begin{cases}
 (1-a,1/(1-a)), &a<1,\\
 (1/4,4),&a=1,\\
 (0,a/(a-1)),&a>1 ,
 \end{cases}
 \quad
 d=\left(\frac{\eta}{64(1+a)(1+C/(1-2\sigma))}\right)^{\lceil1/(1/2-\sigma)\rceil},
 \qquad R=\lceil8/d^{15}\rceil .
\]
For any given rational symmetric law W on ordered vertex pairs with
\[
               \min_i T(i;W)\ge 1-\epsilon,\qquad 0<\epsilon\le d^3
\]
and rational $\epsilon$, a deterministic algorithm using polynomial bit time in the input and $1/\eta$ returns either an H answer supported on the marginal support of W at level $1/(4R^2)$, or the valid conclusion
\[
                   J_a(W)\ge\ln(1/\epsilon)+c_a-\eta .                    \tag{1}
\]
No KL or Rényi computation and no prior or candidate product is needed.

**Sharpness.** There are explicit examples with $\epsilon\downarrow0$ and
\[
       J_a(W)=\ln(1/\epsilon)+c_a+o(1)
\]
even with the product of the marginals achieving the same expansion. From any old tournament $T_0$ on $n\ge1$ vertices, the construction at sufficiently large prime q uses public vertices U supporting W and nonpublic vertices with old types. With $k=\lfloor q^{1/10}\rfloor$, $\epsilon\sim 1/k$ and for any law x with unnormalized projection $x_0$ of its nonpublic part onto types,
\[
          \min_i D_i(x)\le \min_j D_j^{T_0}(x_0)+4/\sqrt k .
                                                                         \tag{2}
\]
Even with one free arm, any product with the other arm supported on U has minimum first-slot score at most $4/\sqrt k$. The construction has deterministic polynomial bit cost in the output tournament size and input lengths. One can let q tend to infinity with n at polynomial cost in n. Hence a fixed positive H guarantee without support restrictions on inputs satisfying $J_a(W)\le\ln(1/\epsilon)+c_a+\eta$ for any fixed $\eta>0$, on sufficiently small $\epsilon$, in deterministic polynomial bit time would suffice for the unrestricted game goal in 638275a869c50ecf.

## proof
**Recovering a square or bounding its overlap.** Use the failure marginals from be5687861b4553be. We include the details needed for a different test and support requirement. Write p for the marginal of W. Put
\[
  h_z(i)=\epsilon^{-1}\sum_l W_{il}(1-T(z;i,l)),\qquad \rho=d^3 .
\]
These sublaws are supported on the support of p. Starting at $X=W$, while removed mass is below $2\epsilon$, choose by enumeration $z,z'$ maximizing the mass of the entrywise minimum $\min(X,\epsilon h_z\otimes h_{z'})$. If its mass is at least $\epsilon\rho^5/4$, subtract its symmetrization (the average with its transpose) from X. Otherwise stop with a symmetric residual $0\le X\le W$ satisfying
\[
              |W-X|\le 2\epsilon,\qquad
      \sum_{i,l}\min(X_{il},\epsilon w_i w_l)<\rho\epsilon
                         \quad\text{for every law }w.                    \tag{3}
\]
Indeed, if $Z=\min(X/\epsilon,w\otimes w)$ has mass $s\ge\rho$, put $b_i(l)=Z_{il}/w_i$ and $g_z(i)=\sum_l b_i(l)(1-T(z;i,l))$ with zero conventions. Then $b_i\le w$, $0\le g_z(i)\le1$, and $h_z(i)\ge w_i g_z(i)$. For $z\sim w$, $\mathbb E g_z(i)\ge |b_i|^2/2$ by restricting z also to $b_i$ and using equality of the z and l losses on two independent draws there. For independent $z,z'\sim w$ the minimum tested has expected mass at least
\[
          \epsilon\mathbb E\sum_{i,l}Z_{il}g_z(i)g_{z'}(l)
                   \ge(\epsilon/4)\sum_{i,l}Z_{il}|b_i|^2 |b_l|^2
                   \ge\epsilon s^5/4.
\]
For the last bound under $Z/s$ the mean reciprocal of $|b_i|$ is at most $1/s$, so the mean log is at least $\ln s$, and likewise for $|b_l|$. Apply convexity of the exponential.

At most R deletions suffice. If removed mass reaches $2\epsilon$ in r deletions, average the $2r$ chosen sublaws completed to mass one by adding multiples of p. The resulting x has
\[
             x\otimes x\ge (W-X)/(2r^2\epsilon)
\]
entrywise by keeping each selected cross term in both orders. Every vertex has $T(i;W-X)\ge|W-X|-\epsilon\ge\epsilon$. The expansion $2D_i(x)\ge T(i;x,x)$ gives the promised answer. All possible thresholds for deletions have a common denominator of polynomial bit length by taking products, and symmetrizing adds at most one denominator bit per deletion. The iteration and bit bounds follow since a is fixed.

**The distribution of likelihood.** Assume (3). For two strictly positive vertex laws u and v, let $v'=(1-d)v+dp$, $P=u\otimes v'$. Define
\[
 F(t)=\epsilon^{-1}\sum_{ij}P_{ij}{\bf1}\{\epsilon W_{ij}>tP_{ij}\}
       \quad (t>0).
\]
This function has integral one. We claim
\[
               \int_0^\infty F^2\le3/2,\qquad
               \int_d^\infty F^2\le1+6d .                               \tag{4}
\]
For $h=0,d$, Jensen in the column j with weights $v'_j$, followed by integration, gives
\[
 \epsilon\int_h^\infty F(t)^2dt\le\sum_{i,j,l} C_{ijl}(W,h),
 \quad C_{ijl}(Y,h)=
       (\min(Y_{ij}u_l,Y_{lj}u_i)-h u_i u_l v'_j/\epsilon)_+ .
\]
For either $Y=W$ or $Y=X$, the symmetry in i,l and the slot identity express the sum on Y as
\[
      \sum_{i,j,l}(2C_{ijl}(Y,h)+C_{jil}(Y,h))T(i;j,l).
\]
Both C terms here are at most $W_{ij}u_l$, and $\sum W_{ij}u_l T(i;j,l)=(1-T(u;W))/2\le\epsilon/2$. This proves the first bound. For $h=d$, reducing Y from W to X decreases the sum of C by at most
\[
    2\sum_{ij}(W_{ij}-X_{ij})\sum_{l:u_l<\epsilon W_{lj}/(dv'_j)}u_l
        \ \le\ 2|W-X|\epsilon/d^2\ \le\ 4\epsilon^2/d^2 .
\]
Indeed a decrease requires positive $C_{ijl}(W,d)$, and the inner sum is bounded by $\epsilon p_j/(d v'_j)$.

For the sum on X, using $2x+y\le2w+\min(x,y)$ for $0\le x,y\le w$ gives an upper bound
\[
             \epsilon+\sum_{i,j,l}\min(C_{ijl}(X,d),X_{il}u_j).
\]
We used $C_{jil}(X,d)\le X_{il}u_j$. Moreover
\[
                 C_{ijl}(X,d)\le\epsilon X_{ij}X_{lj}/(d v'_j).
\]
When C is positive this follows by bounding one term in its minimum and using $u_l<\epsilon X_{lj}/(d v'_j)$. For each j of positive column mass $x_j=\sum_i X_{ij}$, the right hand side is a square of that normalized column with coefficient $\epsilon x_j^2/(d v'_j)$. By (3) the sum of minima for this j is at most $\rho\epsilon\max(u_j,x_j^2/(d v'_j))$ since both entries are bounded by this maximum times the respective entries in the minimum of (3). Summing the maximum costs at most $1+1/d^2$ as $x_j\le p_j\le v'_j/d$. We conclude
\[
       \int_d^\infty F^2\le 1+\rho(1+1/d^2)+4\epsilon/d^2\le1+6d .
\]

**Information minimization.** Put, on $0<t<B$,
\[
 f_a(t)=
 \begin{cases}
 \dfrac{a}{(a-1)B}\big(1-(t/B)^{a-1}\big),& a\ne1,\\[3pt]
 B^{-1}\ln(B/t),& a=1,
 \end{cases}
\]
and put it equal to zero for $t\ge B$. It has integral one and squared integral one. Indeed the two integrals of $1-x^{a-1}$ and its square on $[0,1]$ are $(a-1)/a$ and $2(a-1)^2/(a(2a-1))$. At $a=1$ the corresponding log integrals are 1 and 2 by parts. Define $\phi(t)=(a t^{a-1}-1)/(a-1)$ for $a\ne1$, and $1+\ln t$ for $a=1$. For all positive t we have
\[
            \phi(t)\ge\phi(B)-B^a f_a(t),
\]
with equality for $t\le B$. This follows by substitution there and monotonicity beyond B. By (4),
\[
 \int F f_a\le\sqrt{1+6d}+\sqrt{\tfrac32\int_0^d f_a^2}
   \le 1+E,\qquad
       E=(3+2C/(1-2\sigma))d^{1/2-\sigma}.
\]
Here $f_a(t)\le C t^{-\sigma}$ on $(0,1]$ by its formula, at $a=1$ using $\ln(1/t)\le4t^{-1/4}$. Hence
\[
                    \int\phi F\ge \int\phi f_a-B^a E .                  \tag{5}
\]
For $a\ne1$, integrating $a t^{a-1}$ up to each likelihood threshold gives
\[
 1+(a-1)\int\phi F
    =\exp\big((a-1)({\cal D}_a(W\|P)-\ln(1/\epsilon))\big).
\]
The same left side at $f_a$ is $B^a/2$ since $\int_0^1 x^{a-1}(1-x^{a-1})\,dx=(a-1)/(a(2a-1))$. At $a=1$, $\int\phi F={\cal D}_1(W\|P)-\ln(1/\epsilon)$ by integrating the derivative of $t\ln t$, and $\int\phi f_1=\ln2-1$. The divergence decomposition at order one follows by expanding the logarithm, with nonnegativity of marginal divergences from $\ln x\le x-1$.

By the choice of d, $E\le3\eta/(64(1+a))$, so $2|a-1|E\le1/2$. For $a>1$, (5) gives a factor at least $1-2(a-1)E$ relative to $B^a/2$. For $a<1$ it gives a factor at most $1+2(1-a)E$, with reversed inequality on dividing the log by $a-1$. Using $\ln(1-x)\ge-2x$ for $0\le x\le1/2$ and $\ln(1+x)\le x$ for $x\ge0$, we obtain in all cases
\[
             {\cal D}_a(W\|P)\ge\ln(1/\epsilon)+c_a-4E .
\]
Since $P\ge(1-d)u\otimes v$, replacing P by $u\otimes v$ on the left loses at most $-\ln(1-d)\le2d$ by the divergence formulas. This gives (1) since $4E+2d\le\eta$. The infimum can be taken over positive laws by approximating both arms by mixtures with an arbitrarily small uniform fraction. At every finite divergence the formulas converge to the desired value, also for $a<1$ with missing support.


**Optimizing the weights in a matching construction.** We change the affine-plane construction of be5687861b4553be. In particular, we omit equal points for all orders a. Work over the plane of ordered residue pairs modulo a prime q tending to infinity. Parallel lines in any of the $q+1$ directions partition the points into q lines of size q. Two lines of different directions meet once since their direction vectors are a basis. Order the directions arbitrarily. Set
\[
 k=\lfloor q^{1/10}\rfloor,\qquad s=\lfloor\sqrt k\rfloor,\qquad
 \Delta=k/q,\qquad m=\lfloor s/\Delta\rfloor .
\]
The first m directions are active. To specify their weights we use a decreasing nonnegative function for $r\ge0$,
\[
 g(r)=
 \begin{cases}
 B(1+(1-a)Br/a)^{-1/(1-a)},&a<1,\\
 2\exp(-2r),&a=1,\\
 B\big(1-(a-1)Br/a\big)_+^{1/(a-1)},&a>1 .
 \end{cases}
\]
The length of the set $\{r:g(r)>x\}$ is $f_a(x)$ for $x>0$. Thus
\[
   \int g=1,\qquad 2\int r g(r)\,dr=\int f_a^2=1,\qquad
   \int g^a=\int a x^{a-1} f_a(x)\,dx=B^a/2\quad(a\ne1).
\]
At $a=1$ we have $\int g\ln g=\int(1+\ln x)f_1(x)\,dx=\ln2-1$ with zero terms interpreted by continuity. These are integrations over the region $0<x<g(r)$ in the two orders with weights $1,2r,a x^{a-1}$ and $1+\ln x$, respectively. All the absolute integrals are finite by the displayed formulas and the integrability of the squared logarithm at zero.

For each $1\le l\le m$ take a rational $h_l\ge0$ with $|h_l-g(l\Delta)|\le2 k^{-6}$. For fixed rational $a\ne1$ rounding down on a mesh of width $k^{-6}$ uses comparisons of rational powers of bounded degrees, decided by raising nonnegative rationals to integer powers. At $a=1$ take the Taylor polynomial for the exponential at zero through degree $N-1$ with $N=100 k^2$. On the negative real axis its error here, after the factor two, is bounded by $2(2s)^N/N!\le 2(8s^2/N)^{N/2}$ by the derivative remainder and the last half of the factorial factors. Clip to $[0,2]$. This meets the error target for large q and uses polynomial bit lengths, for example with the common denominator built from $N!$ and the Nth power of q.

For these choices,
\[
 Z=\Delta\sum_l h_l\to1,\qquad
 \Delta^2\sum_l(l-1)h_l\to1/2,\qquad
 \begin{cases}
 \Delta\sum_l h_l^a\to B^a/2,&a\ne1,\\
 \Delta\sum_l h_l\ln h_l\to\ln2-1,&a=1 .
 \end{cases}                                                         \tag{6}
\]
For exact heights these are Riemann sums on each bounded interval. On the remaining mesh intervals $((l-1)\Delta,l\Delta]$, the terms before integration are bounded by $g(r), r g(r), g(r)^a$ respectively, using monotonicity of g. For the log moment use $|x\ln x|\le C'\sqrt x$ on $[0,3]$ for an absolute constant $C'$, with $\sqrt g$ integrable at order one. Hence the tails are uniformly small. The perturbations cost $O((s+s^2)k^{-6})$ on the first two sums. For the power use Lipschitz continuity on bounded intervals at $a>1$ and $|x^a-y^a|\le |x-y|^a$ at $a<1$. For the logarithmic expression the derivative is bounded by a constant times $x^{-1/2}$ on $(0,3]$ and integration gives an error $O(s k^{-3})$. All these errors tend to zero.

There is one public vertex per point. Choose direction l with probability $\alpha_l=\Delta h_l/Z$, then a uniform parallel line, then two uniform ordered distinct points on it. This gives W with uniform public marginal p. Its likelihood on distinct points joined by direction l is $W_{ij}/(p_i p_j)=q^2\alpha_l/(q-1)$. All other W entries vanish. For each old type include a nonpublic vertex for each subset S of at most $2k^2 q$ points and each copy index from 1 to $q^2$. Make the following designations on distinct triples, with fixed tie breaking.
* For three public vertices designate the point opposite the earliest pair direction.
* For two public vertices and one nonpublic vertex with subset S designate the nonpublic vertex if their direction is active and neither point belongs to S. Otherwise designate a public vertex.
* For one public vertex designate it. For three nonpublic vertices use the old tournament on three distinct types, and designate a vertex of a repeated type in every other case.

For a fixed public test z and W samples i,j, the first point i coincides with z with probability $1/q^2$. If $i\ne z$ the probability of the sampled direction being that of iz is at most $\max_l\alpha_l$ since the sampled direction is independent of i. Outside these cases the three are noncollinear. For i to lose the line zj must have earlier direction than l, so conditional on i,l there are at most $l-1$ choices for j giving this event, one per earlier direction. By symmetry the total loss of i and j is bounded by the first entry in
\[
 \epsilon=\max\left(
         2\left(q^{-2}+\max_l\alpha_l+
             \sum_{l=1}^m\frac{l-1}{q-1}\alpha_l\right),\
         \frac{4k^2}{q}\right).
\]
The second entry bounds the probability that either endpoint is in S for any nonpublic test, the only way it could avoid losing. Thus $\min_i T(i;W)\ge1-\epsilon$. By (6), $\max_l\alpha_l=O(k/q)$ and $\epsilon\sim1/k$. With $\lambda=\epsilon q k/((q-1)Z)\to1$ we have $\epsilon W_{ij}/(p_ip_j)=\lambda h_l$ on each active direction. For $a\ne1$ the expectation under W of this likelihood ratio scaled by $\epsilon$ and raised to power $a-1$ is
\[
                 \lambda^{a-1}\frac{\Delta\sum_l h_l^a}{Z}\ \to\ B^a/2 .
\]
At order one the expectation of the log is $\ln\lambda+(\Delta/Z)\sum_l h_l\ln h_l\to\ln2-1$. This proves the desired expansion for the marginal product.

**Transfer and the infimum over products.** For arbitrary vertex laws u,v put in S all public points receiving more than $1/(k^2 q)$ under either law. This uses at most $2k^2 q$ points. Let r,t be the public sublaws outside S, each of squared Euclidean norm at most $1/(k^2 q)$. For each active direction l, let $J_l$ average vectors on each parallel line, and J average on the plane. These are orthogonal projections and $J_l J_b=J$ for distinct directions by the unique intersections. The projections $J_l-J$ therefore have mutually orthogonal ranges and their sum has operator norm at most one. The mass of distinct active pairs outside S is bounded, by allowing equal points on each line, by
\[
        q\sum_{l=1}^m r^\top J_l t
          \le m/q+q\|r\|_2\|t\|_2
          \le 1/\sqrt k+1/k^2 .
\]
If u is public choose a nonpublic test i with this S and $v_i\le1/q^2$, available by copy indices. The last bound plus $1/q^2$ bounds its first-slot score against u,v by the rules, including repeats. For (2) take $u=v=x$ and choose a test i with this S for any old type b. Public pairs contribute to $D_i$ at most half the last bound. Distinct mixed pairs contribute zero. Pairs using another nonpublic vertex of type b contribute at most $x_0(b)-x_i$ by counting each such vertex with partner mass at most one. Together with the singleton this gives at most $x_0(b)$. All other contributing pairs must have distinct old types outside b and contribute at most the old unordered sum. Minimizing over b gives (2). In particular no law supported on the marginal support has a fixed H guarantee on these examples as q grows. For each fixed rational $\eta>0$ up to $1/2$, the algorithm must therefore give (1) for large q. As $\eta$ was arbitrary, this supplies the matching lower bound on $J_a$.

All enumeration and arithmetic, including listing the subsets by increasing lists, take polynomial bit cost in the constructed tournament size and input lengths. Take q to be the largest prime up to $\lfloor\sqrt{\log_2(2n)}\rfloor$ by trial division, using a sufficiently large fixed prime as a lower cutoff. This tends to infinity since one plus the product of a finite list of primes has a prime divisor outside it. The number of subsets is at most $(1+q^2)^{2k^2q}$ with log $O(q^{6/5}\log q)=o(\log(2n))$ for large n. Thus one has polynomial cost in the old input.

Finally suppose a deterministic polynomial solver obtains H at fixed rational $\alpha>0$ whenever $\epsilon$ is sufficiently small and $J_a(W)\le\ln(1/\epsilon)+c_a+\eta$ for some fixed $\eta>0$, with no restriction on its output support. The expansion for the marginal product ensures this promise on the construction at a sufficiently large lower cutoff. Choose it also to give $4/\sqrt k\le\alpha/2$. By (2) the old projection is nonzero and after normalization, which only increases the scores, gives H at level $\alpha/2$. By 638275a869c50ecf this would give the game goal in polynomial bit time with
\[
     \xi=\min(1/100,\alpha/2),\quad h=\xi/10^6,\qquad
     \tau=h^4,\quad t=\tau^2/1000,\quad c=2+t,\qquad
     m_0=\lceil1000/(t^2\tau)\rceil .
\]
This last implication is conditional.
