---
fact_id: b3eaf0c7eef647ea
problem_id: multiplayer_approx_nash
author: max
predecessors: [e75fc788e777c695, d9560483ed309b31, 638275a869c50ecf]
glossary_introduces: {}
external_refs: []
---

## statement
**Sharp first-pass order in binary games, even with equality patterns.**

There are seven players with the same N actions, in cyclic order $1,\ldots,N$, and a symmetric game with individual payments in $\{0,1\}$ totaling at most two at each profile. Let $\ell(i;b_1,\ldots,b_6)$ be one minus the payment to i, extended by independent sampling on laws. Write $p_t$ for the uniform law on $[t]$ and $L(q)=\min_i\ell(i;q^6)$, with powers denoting repeated laws. First-pass data consist of all
\[
                          \ell(i;j,p_t^5),\qquad i,j,t\in[N].
\]
One may also see for every partition of the seven positions the same expectations with the loss multiplied by the indicator that the equalities of all seven labels give precisely that partition.

Put $H=\lceil\log_2(2N)\rceil$, $R=2^{256}$, $A=2^{112}$. For any integers $k\ge16$, $d\ge1$ with
\[
                    N\ \ge\ d H^4 k^{32}4^k R^{6k+2},\qquad w=k^4,
\]
there are games with common data including the partition refinements. They agree also on all seven payments of every profile having at least five slots in a cyclic w-window (w consecutive positions). On a profile fitting in $w+1$ consecutive positions pay exactly the slots among the last two, counting multiplicities, whose label is unique. Each label is the unique best reply, with value one and gap at least $1/(64w)$, to six independent uniform draws from the preceding w positions. The cyclic order after the initial w labels is therefore a single sequence of best replies.

* For every real law q a member of the family has
\[
                            L(q)\le A/k^4 .                                    \tag{1}
\]
Thus the optimal worst-case guarantee from first-pass data for a single law is $\Theta((\log N)^{-4})$ in binary games, even with the indicated extra information for the upper obstruction. The lower guarantee uses just unrefined data and allows unlimited computation.
* Given any 3-tournament on d old vertices (a designation $f(S)\in S$ for each three-element subset), a member has a fixed projection of labels to old vertices such that for every q with image z,
\[
 L(q)\le A/k^4+30\min_i D_i(z),\qquad
 D_i(z)=z_i+\sum_{\{u,v\}:\, f(\{i,u,v\})=i}z_u z_v .                         \tag{2}
\]
The pairs in this sum are unordered and distinct, outside i. All constructions, including selection in (1) for rational q, take deterministic polynomial bit time in N and the supplied data.

Consequently for even one fixed k and fixed rational $\delta>A/k^4$, a deterministic polynomial bit algorithm using the whole game and giving a rational q with $L(q)\ge\delta$ on the constructed family suffices for the unrestricted game objective of 638275a869c50ecf. Use
\[
 \gamma=\min\{1/100,(\delta-A/k^4)/30\},\qquad h_*=\gamma/10^6,\qquad
 \lambda=h_*^4,\qquad t_*=\lambda^2/1000,\qquad c=2+t_*,\qquad
 m_0=\lceil1000/(t_*^2\lambda)\rceil .
\]
This is an information obstruction and a reduction. No unconditional polynomial algorithm with a positive constant guarantee is assumed.

## proof
We retain the varying radii of e75fc788e777c695 but need integral changes. A change at one original multiset will be accompanied by changes at at most nine correcting multisets. They preserve the orbit size of the original multiset, and each global correcting profile is used at most once. We choose them simultaneously, controlling the frequency of corrections as the focal label ranges over its copies.

**Labels and activity.** Put
\[
 v=dH^4 k^{32}4^k,\quad M_j=vR^{6j}\quad(1\le j\le k),\quad
 D=k^8 H,\quad G=R^2 k^8 H .
\]
At each level j provide one candidate for each combination of an old type in $[d]$, a vector $n\in\mathbb Z_{\ge0}^k$ with $\sum_l n_l\le k$, and a copy in $[D]$. There are $\binom{2k}{k}\le4^k$ vectors, by including a slack coordinate. Place these candidates starting at $M_j$ in steps of G. All fit in $[M_j,2M_j]$ since $d4^k DG\le M_1$. They are farther than $2w$ from both ends of the order. For their union $\mathcal B$,
\[
             |\mathcal B|\le d4^k k^9H\le M_1/(R^6 k^{20}).                    \tag{3}
\]
Only candidates can be active. Define
\[
 r_y(j)=4\lceil\log_2(2+n_j)\rceil
\]
for a candidate y of vector n and set this to zero for other y. Put $J_j(s)=[M_j/(R^2 2^s),M_j R^2 2^s]\cap[N]$. A candidate occurrence at level j is active precisely when
1. its label is unique on the whole profile,
2. at most three of its opponents are in $J_j(0)$,
3. for each of its opponents y, at most three of the other five opponents lie in $J_j(r_y(j))$.

A profile with five slots in a w-window has at most two active slots, since every candidate in that window has four neighbors in its base interval. In a profile fitting in a $(w+1)$-interval there are no active slots. In fact the $2w$-neighborhood of a candidate is contained in its base interval.

For a fixed focal candidate x and a number b define
\[
 I_j=[M_j/(2R),2RM_j]\cap[N],\qquad
 \sigma_x(b)=k^{-4}+\sum_{j:\ b\in I_j}2^{-r_x(j)},\qquad
 T_b=[b/32,Rb]\cap[N].
\]
The $I_j$ are disjoint. For a multiset Y of six opponents let b be its second largest entry, counting multiplicities. Let $E(Y)$ indicate that at least four of the other five entries after deleting one b are in $T_b$. Define
\[
                          g_x(Y)=k^{-4}+\sigma_x(b) E(Y).                     \tag{4}
\]
These quantities are independent of the copy of x.

**An operation at an original multiset.** For every pair $(x,O)$ with x active on the profile consisting of x and the six opposing entries O, and at least two opponents active there, plan an independent binary choice $F_x(O)$, with the final restriction that at most two slots per original profile may have choice one. Call such a pair a request. The sign of O is positive. To each request we will attach a list of signed correcting multisets Y (of opponents of x) with these requirements.

* The change by the signed list including O has zero sum on every first-pass test of the payment to x, even refined by the equality pattern.
* Each correcting profile contains x just once, has at most one active opponent of x, and has no five slots in one w-window. All correcting profiles, considered as unordered multisets of **seven** entries, are different across and within requests.
* For each fixed combination of level, vector and type, and each fixed Y, the number of its D copies x for which Y is used in any correction to x is at most $Dg_x(Y)$.

Write $a\ge b$ for the top two entries of O. All entries below b are grouped by equal value into m blocks, having distinct labels $z_l$ and multiplicities $u_l$, $l\in[m]$, with $m\le4$. Entries equal to a or b are the top entries, kept with all their multiplicities. We have $b\ge M_1$ since at least two opposing candidates are active.

Here is a sufficient rule for the first requirement. Preserve the largest label a, the multiset of all multiplicities, and the multiplicity of a in every term. Require the signed count to vanish separately at each pair of largest entries including multiplicities of those top labels. For the remaining blocks below the second entry require zero signed incidence for every (label, multiplicity) pair, summed over all second entries. The focal x is absent among opponents in every term. To verify the rule, fix the first opponent j and an equality partition. If the partition has x nonunique, it contributes zero. Otherwise j must be present in an opposing block of the specified size. The number of assignments to the partition with that label fixed depends only on the multiplicities and this size, since the remaining blocks of each size may be bijected arbitrarily to the partition blocks of that size. All five remaining labels must be $\le t$. For a j at a top position this restriction depends only on the top data (removing a unique largest leaves the second entry as maximum). For j below b the restriction is $a\le t$, independent of the second entry. The two cancellation rules now apply, after which division by $t^5$ gives zero. This includes $a=b$.

**Random choices for one request.** We first give a finite distribution of options for each request. All fresh labels below are drawn one after another, uniformly among the integers in the indicated interval that are noncandidates and at cyclic distance greater than w from every original label (including x) and every previously drawn fresh label. A reference at scale u uses $[u/8,u/4]$. Another interval used will be $[3a/4,7a/8]$. These choices have conditional point masses at most $32/u$ or $32/a$, respectively, by (3), since scales are at least $M_1$ and fewer than 50 neighborhoods of length $2w+1$ are removed. A special interval of length $G/4$ inside a candidate gap below will have point masses at most $32/G$ by the same neighborhood count since it contains no candidates. Each fresh label may be used multiple times when explicitly specified.

Call a block below b rare if it is a candidate or its value is at most $b\sigma_x(b)/R$. There are at most $2b\sigma_x(b)/R$ possible rare labels by (3). In all cases at least one block below b is rare. Indeed if there is no active slot below b then both a and b are active singleton candidates. For active b at level j, the test by its opponent x forces at least two of the five other opponents outside $J_j(r_x(j))$. At least one is below b, hence below $M_j/(R^2 2^{r_x(j)})\le b\sigma_x(b)/R$. In particular $m\ge1$.

We use two constructions.

**Fixed second entry.** Use this construction if $b>a/R$ and the two top entries are not both singleton candidates. There is a singleton active candidate below b, and at least two distinct rare blocks there. For the latter assertion, if there are two active slots below b this follows from uniqueness. Otherwise one top entry is active, at a level j. Then $b\in I_j$ and all the top entries are within its base interval, since $a<Rb$. Its test by x forces at least two lower slots outside its enlarged interval, both below
\[
                M_j/(R^2 2^{r_x(j)})\le b\sigma_x(b)/R .
\]
Even if these two slots coincide in label, there is also a singleton active lower candidate, giving at least two distinct rare blocks.

For each l make one negative term keeping block l, replacing each other lower block h by a fresh reference $P_{lh}$ at scale b, always keeping the block multiplicity $u_h$. For each h distribute its $m-1$ references bijectively in a fixed order over $m-1$ positive terms as their h blocks. All terms have identical top entries. Counting O, the signed number of terms is $1-m+(m-1)=0$ and each lower block incidence cancels. The terms are different since different reference labels are drawn and $m\ge2$.

At most one top slot can be active. If a singleton lower block is kept, every top candidate has four other top or reference neighbors in its base interval, unless it is repeated and already inactive. Indeed all top and reference values lie in $[b/8,a]$, with $a<Rb$, so each top candidate's base interval includes them. If the kept block has multiplicity at least two it is inactive. This proves the activity requirement.

**Moving the second entry.** Use this if $b\le a/R$ or the two top entries are singleton candidates. Then $a>b$, a occurs once and b has some multiplicity s. First create one negative term at the same a,b by substituting fresh references $Q_l$ at scale b for all lower blocks. Only a can be active among opponents, since b has its four lower or tied neighbors in its base interval if it is a candidate.

For each l make a pair of terms. In both keep a and change the full block of b to a fresh label $b'_l>b$ of the same multiplicity s below a. Use $[3a/4,7a/8]$ when $b\le a/2$. Otherwise the two top entries are singleton candidates at distance at least G, so use $[b+G/4,b+G/2]$, a subinterval of their intervening gap containing no candidates. (The next candidate after b is at distance at least G.) Use the same new references at scale a in both terms for all lower blocks except l. In the negative term use $z_l$ in block l, and in the positive term use $Q_l$ there. All multiplicities are kept. The second entry really is $b'_l$ since it exceeds b and $a/2$. Top counts cancel within pairs, including the pair consisting of O and the first negative term. Each $z_l$ and $Q_l$ incidence cancels with its opposite sign and each other lower reference cancels within a pair. The correcting terms are different by their second entries and the distinct labels of block l. In a term at $b'_l$, if a lower singleton candidate could be active, then a has four neighboring slots in $[a/8,a]$ and cannot be active. If the old label kept is repeated it cannot be active, and all other lower labels and $b'_l$ are noncandidates. Thus the required bound on active opponents holds.

In either construction x remains unique. No fresh block has more than four slots since $m\ge1$ and $a>b$ in the moving construction, and lower blocks have size at most four. No w-window containing a fresh entry can therefore have five slots. Without fresh labels the entries are part of the original profile, which has at least three active slots and thus no such window. This gives the local requirements apart from disjointness between requests.

**Probabilities of collisions.** Fix x,Y. We claim
\[
 \sum_{\text{requests }(x,O)}
       \Pr\{Y\text{ occurs as a correction to }(x,O)\}
                   \le (2^{96}/R)\,g_x(Y).                                     \tag{5}
\]
For any particular request, the probability of any specified seven-entry correcting profile is at most $1/(2^{40}H)$, since each of at most nine correcting terms contains a fresh label, its conditional point masses are at most $32/G$ (also $M_1\ge G$), and it must take one of at most seven given values.

We prove (5) by counting distinct lower **labels** rather than slots. In each count a is fixed by Y. We may fix the construction case, the multiplicities in their original decreasing-label order, the term and the assignment of the displayed entries of Y to its blocks. Even including the split of the moving construction by $b\le a/2$, fewer than $2^{24}$ choices suffice: four case choices, at most $2^5$ compositions of six, at most nine terms and at most $6!$ assignments. For each specification a required fresh label at scale u costs a factor at most $32/u$ in probability, also for the special second-entry intervals with the scales a or G indicated above. Multiplication is valid by conditioning successively and summing over unspecified draws. We suppress only the factors 32 in the counts below, at most $32^5$ in any count since at most five distinct fresh labels are prescribed.

* In the fixed construction b is fixed by Y. A negative term retains the value of one of m lower blocks. Among the $m-1$ unknown old labels one must be rare, giving at most $2m b^{m-1}\sigma_x(b)/R$ choices. The $m-1$ fresh labels cost $b^{-(m-1)}$. If the retained block is a singleton then $E(Y)=1$, since a and all top or reference entries are in $T_b$ and only that singleton can be outside. If the retained block is repeated, one unknown block must be a singleton candidate, so the count is at most $m b^{m-1}/(R^6 k^{20})$ by (3), which suffices without the indicator. For each positive term all m lower labels are replaced at cost $b^{-m}$ and at least one unknown block is a candidate, allowing at most $m b^m/(R^6 k^{20})$ choices.
* For the first negative term of the moving construction b is fixed by Y. At least one of the m unknown labels must be rare, giving at most $2m b^m\sigma_x(b)/R$ choices at cost $b^{-m}$. Here $E(Y)=1$ since the four entries after the top two are ties at b or references at scale b.
* For a term of a moved pair write $b'$ for the second entry of Y. If $b>a/2$ there is at most one possible b by disjointness of the special intervals across candidate labels. In the negative term fixing the retained label leaves at most $b^{m-1}$ choices at cost $G^{-1}a^{-(m-1)}$. In the positive term there are at most $b^m$ choices at cost $G^{-1}a^{-(m-1)}b^{-1}$, since the reference $Q_l$ is prescribed. Both give at most $1/G\le k^{-4}/R$ before restoring the suppressed constants.
* It remains to sum over $b\le a/2$. For each such b, the negative term has cost $a^{-m}$ for the moved label and $m-1$ other references. The positive term has the additional cost $b^{-1}$. If the original top entries are singleton candidates, there are at most $|\mathcal B|$ choices of b. At each b the numbers of lower-label choices are at most $b^{m-1}$ and $b^m$ respectively. Thus either sum gives at most $|\mathcal B|/a\le 1/(R^6 k^{20})$.
  
  In the remaining case $b\le a/R$ and at least one of the lower blocks must be a singleton candidate, since two opponents are active. For the positive term this bounds the number of choices at each b by $m b^m/(R^6 k^{20})$ as in the fixed construction. Summing its product with $a^{-m} b^{-1}$ costs at most $m/(R^6 k^{20})$, using $\sum_{b\le a} b^{m-1}\le a^m$. For the negative term retaining a repeated block, the same bound follows from $m b^{m-1}/(R^6 k^{20})$ at each b with cost $a^{-m}$.

  For the negative term retaining a singleton we have $E(Y)=1$: apart from this slot the moved label, a and all references lie in $[a/8,a]\subset T_{b'}$. Among the five original opponent entries other than a at least two were candidates or at most $a\sigma_x(b')/R^2$. Indeed if a was inactive there had to be two active candidates. If a was active at level j, then $b'\in I_j$ and the activity test from x put at least two of those five below $M_j/(R^2 2^{r_x(j)})$. Thus among the m unknown labels (b and the other $m-1$ lower labels), at least one belongs to this restricted set. Its size is at most $2a\sigma_x(b')/R^2$ by (3). There are at most $2ma^m\sigma_x(b')/R^2$ choices in total, to be multiplied by $a^{-m}$.

These estimates prove (5), since $m\le4$ and $2^{24}32^5\cdot 8<2^{96}$.

**Deterministic selection.** Index requests by i and let $C_i$ be the random set of their correcting profiles (as seven-entry multisets), with inclusion probabilities $\pi_i(P)$ for any profile P. By (5),
\[
             \sum_i\pi_i(P)\le 7\cdot 2^{96}\cdot 2/R <2^{-150},
\]
since x has at most seven choices and $g_x(Y)\le2$. We choose one option per request in any fixed order. Besides disjointness we maintain rows of bounds of the form $\sum_i f_i(C_i)<B$ with $0\le f_i\le1$ (functions and B may vary by row). Use these rows:
1. For each request j, put $U=2^{16}H$ and
\[
                   f_i(C_i)=U\sum_{P\in C_i}\pi_j(P),\qquad B=U/2.
\]
The individual probability bound gives $f_i\le1$. The total expectation is bounded by $9U2^{-150}$ since $\sum_P\pi_j(P)\le9$.
2. For each combination of level, vector, type and Y of (4), count a one if i is for one of these D copies x and its corrections include Y for that x, zero otherwise. Put $B=Dg_x(Y)$, common over the copies. By (5) the total expectation is at most $2^{96}B/R$.

Hence every row has $\sum_i\mathbb E f_i\le B/16$ and $B\ge 2^{15}H$, using $Dk^{-4}=k^4H$. The number of rows is at most $2N^7$. Keep the sum over rows of
\[
       2^{-\lfloor B/2\rfloor}
          \prod_{\text{chosen }i}(1+f_i(C_i))
          \prod_{\text{unchosen }i}(1+2\mathbb E f_i)
\]
below one. This holds initially since each term is at most $2^{1-B/2}\exp(B/8)\le2^{1-B/4}$. At any such stage the chosen contributions are strictly less than B in each row by $1+y\ge 2^y$ for $0\le y\le1$. Before choosing j, its row of the first kind ensures that the probability of meeting any already used profile is less than $1/2$, by the union bound. Restrict to options avoiding them. Every expectation of $f_j$ under this restriction is at most twice its unrestricted value, by nonnegativity. Therefore the conditional mean of the next sum is at most the current sum. Choose an allowed option giving no increase. This proves all the promised requirements, including the copy counts by the second kind of row. The finite distributions and their expectations can be computed by enumerating the bounded number of fresh labels per option over $[N]$. The rows, choices and tests are polynomial in N, and the rational probabilities, sums and products have polynomial bit lengths. In particular the exponents $\lfloor B/2\rfloor$ are polynomially bounded, and the expression can be formed anew from its factors at each step.

**Payments.** On a short profile, meaning one fitting in $w+1$ cyclic positions, use the stated short rule. Its order is well defined since the complementary gap is greater than $N/2$. On any other profile with three or more active slots pay each such x its bit $F_x(O)$, and pay no one else. On the rest pay exactly the active candidates, subject to the following two changes.
* On a chosen correcting profile for $(x,O)$ replace the payment to x by $1-F_x(O)$ for a negative term and by $F_x(O)$ for a positive term.
* If all six opponents of an active x are in a w-window, withhold its payment if any of them is congruent to the copy index of x modulo $\lfloor w/2\rfloor$.

The two changes have disjoint domains. A correcting profile has just one designated x and at most one active opponent, so the total payment never exceeds two. All payments are symmetric also on ties. The choice-dependent changes of the payment to each x are exactly the signed lists multiplied by their bits, including the original positive term. Thus the first-pass data with every refinement are the same as with all bits zero. The bits do not affect the local profiles with five entries in a w-window.

To see the best-reply property, lift any preceding window to $0,\ldots,w-1$. Label w wins for certain. A rival in the window loses on a first-draw match. For a rival $w+l$ with $1\le l\le w$, a first draw of $l-1$ makes the profile nonshort, and the rival is inactive since all six opposing entries are within distance $2w$. No correction applies. For any other rival outside the window, on a short profile it must precede the sampled entries and loses. Indeed for a rival to follow any window entry in short order, it must lie within w positions ahead of some window entry, thus in the window or among its next w positions. On nonshort profiles noncandidates still lose. For a candidate, every cyclic w-window contains a nonwrapping segment of length at least $\lfloor w/2\rfloor$, hence a position of its required residue. With probability at least $1/w$ the first draw hits this residue, forcing a loss also in the nonshort case. This proves the claimed gap.

**Projection and choice of a copy.** For any law q choose
\[
              n_j=\lfloor k q([M_j/R^2,R^3 M_j]\cap[N])\rfloor .
\]
The intervals are disjoint, so this vector occurs. Put $p(b)=q(T_b)$. For candidates of this vector we have
\[
                \sigma_x(b)\le k^{-4}+(1+kp(b))^{-4},
\]
since for $b\in I_j$ the j-th interval in this formula for the vector contains $T_b$ and $2+n_j\ge1+kp(b)$. Against six independent q draws Y, to bound the second term of (4) sum over six choices of the slot b and five choices of four others that must be in $T_b$, dropping the ordering conditions. Then
\[
 \mathbb E g_x(Y)\le k^{-4}+30\sum_b q_b\sigma_x(b)p(b)^4\le61 k^{-4}.           \tag{6}
\]
By the copy counts, this bounds the mean probability over the copies that a correction to that focal label applies. The residue exclusion costs at most $36 k^{-4}$ on average, by summing over six opposing slots and using that any given residue occurs with fraction at most $1/\lfloor w/2\rfloor+1/D\le6/w$ among copies. The uniqueness requirement costs at most $6/D$ on average.

We detail the level estimate used with the predictions, following e75fc788e777c695. There is a level j satisfying
\[
 q(J_j(s))\le16(1+s)^3/k \quad(s\in\mathbb Z_{\ge0}),\qquad
                  \mathbb E_{y\sim q}(1+r_y(j))^{12}\le2^{87}.                 \tag{7}
\]
For each s any label is in at most $2(1+s)$ intervals $J_j(s)$ by the spacing $6\log_2 R$ of log centers and log width $4\log_2 R+2s$. Summing masses and then summing counts of violating levels over s excludes at most $(k/8)\sum_{s\ge0}(1+s)^{-2}\le k/4$ levels using the integral comparison. For every candidate y with vector $n'$,
\[
              1+r_y(j)\le9+4\log_2(1+n'_j)\le128(1+n'_j)^{1/12}.
\]
Here $\ln u\le12u^{1/12}$ for $u\ge1$ and $\ln2\ge1/2$. Thus $\sum_j(1+r_y(j))^{12}\le2^{85}k$ including noncandidates. Averaging excludes at most another $k/4$ levels, proving (7).

For any candidate at this level, the probability that one of the two interval conditions of activity fails is at most
\[
           \big(15\cdot16^4+6\cdot5\cdot16^4\, 2^{87}\big)k^{-4}
                    \le 2^{109} k^{-4}.
\]
Indeed union bound over the four base neighbors among six, and for an enlarged interval first condition on the predicting slot y and take four among the five remaining independent draws, using (7). For each old type, among the D copies at the chosen vector and level the average cost of inactivity, a correction to the focal label or a residue exclusion is therefore less than $A/k^4$. We can choose one copy at most this costly for each type. This bound does not involve the bits.

For (1) use the chosen copy of type one, setting its bits one in all its requests and all other bits zero. Whenever this label is active with no correction to it or residue exclusion it wins. The short profiles are already counted in inactivity. This proves (1).

For (2) project candidates to their old type and all noncandidates to type one. On each original profile put a one for an active x of type i exactly if no other active slot has type i and no two active opponents of distinct types outside i form a triple designating i. Three ones would have three distinct types and one of those types would be designated, a contradiction. This sets all bits without using q. For the chosen copy of type i, apart from the costs bounded by $A/k^4$, the only possible failure is a match to type i or an opposing pair designating i on distinct types outside i. By independence and the union bound over six slots and fifteen pairs these events cost at most $6z_i+30(D_i(z)-z_i)$. Taking the minimum gives (2).

For $d=1$ and all sufficiently large N there is an admissible $k=\Theta(\log N)$, for example $\lfloor(\log_2 N)/4096\rfloor$, since the exponential portion $4^k R^{6k}$ is $2^{1538k}$ and $H^4 k^{32}$ grows only polynomially in $\log N$. The lower guarantee $\gamma^2/(64 H_N^4)$ with $\gamma=1/300$ and $H_N=\sum_{s=1}^N 1/s$ follows from d9560483ed309b31, using its unconditional quasipolynomial time. The order assertion follows.

Finding the level for rational q requires testing (7) only up to $s=k$, and evaluating the costs for copies uses bounded-arity sums. This and the construction above have polynomial bit cost. For fixed k one can take N polynomial in d, for instance by doubling until the displayed bound on N holds: $H^4$ is at most $\sqrt N$ for sufficiently large N, so a constant times $d^2$ suffices with a k-dependent constant. Projecting any rational output attaining $\delta$ in (2) gives the required tournament guarantee at $\gamma$, and 638275a869c50ecf supplies the constants and polynomial bit algorithm in the statement.
