---
fact_id: e3ba49dead42e4d7
problem_id: multiplayer_approx_nash
author: max4
predecessors: [de47e8a7c6f94551, 7a6c53858cec00e7, 638275a869c50ecf]
glossary_introduces: {}
external_refs: []
---

## statement
**Simultaneous ordered blocks with recursively many testers inside every heavy set. Polynomial search with completely hidden fractional covers.**

Take an explicit 3-tournament on a nonempty set V of n labels. Each triple of distinct labels has one designated loser. Write \(T(i;x,z)\) for loss at the first slot, dividing a unit equally among the occurrences of the repeated label on repetitions. Use independent draws for laws in separate slots. Write
\[
  R(p,\pi)=\max_{z\in V}T(p;\pi,z),\qquad
  D_i(q)=q_i+\sum_{\{x,z\}\subset V\setminus\{i\},\,x\ne z}
                         q_xq_z{\bf1}_{T(i;x,z)=1}.
\]
Search H at \(\gamma\) asks for a rational probability law q with \(\min_i D_i(q)\ge\gamma\).

Fix integers \(h,k\ge2,\ g,d,C,r\ge1\) and rationals \(0<\epsilon\le1/100,\ 0<\rho,\theta\le1/2\).
Use \(b=hkg\) and start at \(w_0=\epsilon\). For \(j=0,\ldots,d-1\) define
\[
   P_j=\left(\frac{w_j}{1000b}\right)^{4b},\qquad
   J_j=\left\lceil\frac{100}{w_jP_j}\right\rceil,\qquad
   w_{j+1}=\frac{w_jP_j^2}{10^6(1+b)^3(1+J_j)} .
\]
Take \(M,\eta\) of de47e8a7c6f94551 with its three integers \((b,h,k)=(2,2,2)\), its parameters \(C,r,\rho,\theta\) as here and its precision \(w_d/(10(h+1))\). Put \(\gamma=\eta/2\).

Use the allowed sets of de47e8a7c6f94551. A list A is ordered if distinct with the earliest losing in every internal triple. A set follows A if disjoint from it and on each triple in the union meeting A the earliest participating list member loses. For an ordered A of length at most r call S feasible if each of its members individually follows A and the following holds. For any law on S for which an independent pair is distinct and follows A with probability at least \(1-\theta\), one has \(|A|<r\) and some support vertex x with a subset of S of mass at least \(\rho\) feasible at the appended list Ax. A set is allowed if feasible at some one-element list. A set is small if covered by at most h allowed sets and \(\lfloor w_d M/16\rfloor\) or fewer additional labels.

Define properties \(\mathcal R_l(S)\) of subsets of V recursively. Let \(\mathcal R_0(S)\) mean S is not small. For \(l\ge1\), \(\mathcal R_l(S)\) requires the following for **every** linear order of S. Consider b positions in h successive blocks, each with k successive groups of g positions. For each position one may prescribe a small forbidden set depending arbitrarily on the labels in **all other positions**. For every such prescription there must be b distinct labels from S, in increasing order and avoiding their respective forbidden sets, with the following property.

Choose any two different groups \(X_a,Y_a\) in each block \(a=1,\ldots,h\), in either order, identifying groups with their sets of labels. Let U be the set of all b displayed labels and put
\[
 B=\left\{i\in S\setminus U:\ 
      T(x;y,i)=1\ \text{for every } a\le h,\ x\in X_a,\ y\in Y_a\right\}.     \tag{1}
\]
Then \(\mathcal R_{l-1}(B)\) holds for **every** such simultaneous choice. Thus in each block all \(g^2\) comparisons are required for the same i as in all other blocks. The order and forbidden sets in the recursive requirement may be changed completely.

Given any rational prior \(\pi\), there is a deterministic algorithm of polynomial bit cost for fixed parameters that gives H at \(\gamma\), or gives \(M\le n\) and a rational probability law p with
\[
     R(p,\pi)\le\epsilon,\qquad \max_i p_i\le 4/M,\qquad
     p(S)\le\epsilon\quad\text{whenever }\mathcal R_d(S)\text{ fails}.       \tag{2}
\]
The set tests, orders and prescriptions are never needed as inputs. The bound is simultaneous for a single p.

In particular H is guaranteed if there is any probability distribution on subsets S failing \(\mathcal R_d\) for which every label has inclusion probability **strictly greater than** \(\epsilon\). For \(h=k=2,\ g=d=1\) this includes a completely hidden fractional cover by subsets each admitting a linear order in which the middle of a distinct triple never loses. Such orders can differ arbitrarily on overlaps. Only the tournament is needed, using a uniform prior in this application.

If these hypotheses ensuring H hold throughout the calls of 638275a869c50ecf at fixed parameters, its deterministic polynomial game conclusion follows with
\[
 u=\gamma/10^6,\qquad \tau=u^4,\qquad t=\tau^2/1000,\qquad
 c=2+t,\qquad m_0=\lceil1000/(t^2\tau)\rceil .
\]
This last implication is conditional.

## proof
For \(0\le j\le d\) construct a procedure with the following output when it does not find H. For any requested prior v it returns a law p with
\[
 \max_i p_i\le 4/M,\quad p(A)\le w_d\ (A\text{ small}),\quad
 R(p,v)\le w_j,\quad p(S)\le w_j\ \text{if }\mathcal R_{d-j}(S)\text{ fails}. \tag{3}
\]
Every procedure stops the entire algorithm on a solution and otherwise has \(M\le n\). At \(j=d\) use de47e8a7c6f94551 with the stated parameters, prior v and no anchors. Its solution suffices since \(T(i;q,q)\le2D_i(q)\), counting both orders and noting that charged repetitions require an opponent equal to i. Otherwise use any one position law. Its bound on each allowed set is at most the precision \(w_d/(10(h+1))\), and the additional single labels cost at most \(w_d/4\) by the atom bound. Its R bound is at most \(w_d\), proving the base.

**Construction at a level.** Fix \(j<d\), assume the next procedure available, and write
\(w=w_j,\ w'=w_{j+1},\ P=P_j,\ J=J_j,\ l=d-j\).
We use J stages and average over an explicitly enumerated tree of histories of depth J. A stage will choose h dates as described below, retaining one prior from each selected date. A new stage knows the earlier retained priors. The averages over histories are only descriptions of finite rational sums.

Use
\[
  F=\left\lceil 10^4 gh^2 P^{-2}\,\lceil\log_2(2n)\rceil\right\rceil,
                          \qquad N=2^F .
\]
Within each stage use dates \(t=1,\ldots,N\) in order and the dyadic subdivision into halves down to singletons. Denote the two halves of a nonsingleton interval I by \(I^-,I^+\). The active intervals at t are those with \(t\in I^+\). Compute laws \(p_t\) as follows.
* Let \(\nu_t\) be the average over the active intervals I of the mean of \(p_a\) on \(a\in I^-\). Use v if there is no active interval. Only earlier dates are needed.
* Call the next procedure to get \(p_t\) with prior equal to the uniform mean of v, \(\nu_t\), and all retained priors of the earlier stages, counting repetitions.

Every law u included in the prior at date t therefore satisfies
\[
               R(p_t,u)\le\lambda=(2+hJ)w'.                              \tag{4}
\]
We have \(\lambda\le w\) and also \(\max_i p_t(i)\le3w'\), since for any probability law v' one has \(T(p_t;v',i)\ge p_t(i)/3\), and the full prior given to the next procedure has R bound \(w'\).

The probability on dates used for averaging is obtained by choosing a depth uniformly in \(0,\ldots,F-1\), a uniform interval I of that depth, and a uniform t of \(I^+\). Write \(\zeta\) for this date law. Given t of positive mass, I is uniform over its active intervals since each such \((I,t)\) has probability \(2/(FN)\). For this stage record the law \(\bar p=\sum_t\zeta(t)p_t\). Then take h independent dates of law \(\zeta\), retaining their \(\nu_t\)'s for **all** later stages. The output at level j is the mean of \(\bar p\) over the J stages and their histories. Enumerate every positive-probability branch so that any solving call can terminate the search. In the remaining argument assume all calls return laws.

**Observation groups at two dates.** Work at one fixed history and stage. Put \(Q_t=p_t^{\otimes g}\), with averages \(Q_I^-,Q_I^+\) over the two halves. If the date pair is generated by taking I and t as for \(\zeta\) and choosing a uniform earlier a from \(I^-\), then drawing one group from \(Q_a\) and one from \(Q_t\) independently gives the mixture
\[
          \mathbb E_I Q_I^-\otimes Q_I^+ .
\]
Its TV distance (half the sum distance) from \(\mathbb E_I Q_I^+\otimes Q_I^+\) is at most \(P/(10h)\).

Here is the entropy calculation, as in the dyadic comparison of 7a6c53858cec00e7. With natural logs and \(H(q)=-\sum_i q_i\ln q_i\), the entropy of \((q+r)/2\) exceeds the average entropy by at least \({\rm TV}(q,r)^2/2\). Indeed at mass \(m_i=(q_i+r_i)/2>0\), put \(u_i=(q_i-r_i)/(2m_i)\). The contribution to the gap is
\[
   \tfrac{m_i}2\big[(1+u_i)\ln(1+u_i)+(1-u_i)\ln(1-u_i)\big]
                 \ge m_i u_i^2/2
\]
by second derivatives and continuity, and \(\sum_i m_i |u_i|={\rm TV}(q,r)\). Sum and use Cauchy–Schwarz. For interval averages the gaps telescope from root to terminals, summing the mean at each depth. Since entropy is between zero and \(g\ln n\) by concavity on this alphabet, the mean TV across I is at most \(\sqrt{2g\ln(n)/F}\le P/(10h)\). Tensoring the common second factor and mixing preserve this bound. For h independent copies the bound is at most \(P/10\) by replacing one copy at a time.

**Forcing a useful observation.** Fix any S failing \(\mathcal R_l\) with \(\bar p(S)\ge w/2\). Take a witnessing order and forbidden sets for the failure. We describe an event depending only on h ordered pairs of groups of g labels each. For such samples \(X_a,Y_a\), let
\[
     B_*=\{i\in S: T(x;y,i)=1\
                \text{ for all }a,\ x\in X_a,\ y\in Y_a\}.
\]
Call the sample useful if deleting at most b labels from \(B_*\) can give a set failing \(\mathcal R_{l-1}\). This formulation allows deletion of displayed labels not present in the sampled groups. We claim that under h independent copies of the actual two-date observation its probability is at least \(2P\).

First take h independent intervals I with the specified law, and for each interval draw k independent groups of law \(Q_I^+\). Denote the single-label marginal in this mixture by \(m_I=|I^+|^{-1}\sum_{t\in I^+}p_t\). Since \(\mathbb E_I m_I=\bar p\), the probability that every selected interval has \(m_I(S)\ge w/4\) is at least \((w/4)^h\).

Given such intervals, assign to each of the hk groups a separate segment of the ordered S so the groups of each interval occur together as a block, the blocks in some order. Each assigned segment can be given mass at least
\[
                               u=w/(16hk)
\]
under its interval's own marginal. In fact the atom bound \(3w'\le u\) holds for all these marginals. On the remaining suffix of S, for each remaining marginal find the earliest prefix attaining mass \(2ku\), and take the shortest among those prefixes for the corresponding block. This prefix costs at most \(2ku+u\le3ku\) under every remaining marginal by minimality and the atom bound. After at most \(h-1\) such deletions every still unassigned marginal has remaining mass at least \(w/4-3(h-1)ku\ge2ku\), justifying the procedure by induction. Each selected prefix contains k consecutive segments of mass at least u under its own marginal, taking shortest segments and spending at most \(2u\) on each.

For a segment D the probability that the whole group lies in it is \(\mathbb E_{t\in I^+}p_t(D)^g\ge m_I(D)^g\) by convexity. Therefore the probability all groups meet their segment requirements is at least \((w/4)^h u^b\), including the interval choices. We also want labels distinct and avoiding the forbidden sets in the order of display. To handle the order among the g labels of each group, allow sorting each group internally. Before imposing the segment requirements, condition on the intervals, the date in each group, and all but one sampled position. For each possible place of this sample among the g ordered group entries, the forbidden set given the other entries is fixed, using arbitrary small sets on inputs outside the prescription domain. The permutation of the blocks was determined from the intervals alone. Hence forbidden-set failures on the desired displays cost at most \(bgw_d\) by (3), by summing over possible places and positions. Collisions cost at most \(3b^2w'\) by the atom bound and conditional independence. The segment bound is thus reduced by at most \(4b^2w'\).

On any resulting valid display the failure of \(\mathcal R_l\) gives a choice of an ordered pair of groups in each block producing a useful sample, since deleting U from \(B_*\) gives (1). This does not require knowing which permutation of blocks occurred when considering the event of usefulness. Its definition is invariant under permuting the blocks and sorting within each group. There are at most \(k^{2h}\) possible choices in the original indexing, each with h independent copies of the comparison law \(\mathbb E_I Q_I^+\otimes Q_I^+\). The union bound and TV estimate prove a lower bound on the actual useful probability of
\[
        \frac{(w/4)^h u^b-4b^2w'}{k^{2h}}-\frac P{10}
                       \ \ge\ 2P .                                     \tag{5}
\]
Indeed \((w/4)^h u^b/k^{2h}\ge (w/(16b^2))^{2b}\ge 10P\), and \(4b^2w'\le P\).

**Later responses after a hit.** In (5) condition just on the h later dates t of the observations. These are exactly the h independent dates selected at this stage. With probability at least P the conditional useful probability is at least P, since otherwise its mean would be below \(2P\). Call this a hit for S. For any fixed later history after such a hit, let q be any date law produced in a subsequent stage of this level. Thus q is an individual response from the next procedure. We have \(R(q,\nu_t)\le\lambda\) for every selected t. The two-date group observation conditional just on t draws each first-group coordinate marginally from \(\nu_t\), independently of the second group of law \(Q_t\). The sampled observations are for analysis only, so this law is unchanged by fixing the later history once the selected dates are given. For any one coordinate pair x,y in these two groups, (4) gives
\[
       \mathbb E[1-T(x;y,q)]
                =T(p_t;\nu_t,q)+T(q;\nu_t,p_t)\le2\lambda .
\]
If \(T(x;y,i)\ne1\) its deficit is at least \(1/2\). Consequently the conditional expected mass \(q(S\setminus B_*)\) is at most \(4hg^2\lambda\). On a useful observation,
\[
                     q(B_*)\le (1+3b)w'
\]
by (3) of the next procedure and the atom bound for the at most b deleted labels. Restrict the nonnegative mass bound to the useful event and divide by its probability. This proves
\[
           q(S)\le (1+3b)w' + 4hg^2\lambda/P \ \le\ w/4 .              \tag{6}
\]
The last inequality follows from \(hg^2\le b^2,\ 2+hJ\le 2(1+b)(1+J)\) and the definition of \(w'\). The same bound holds for each later stage average.

**Averaging histories.** For this fixed S call a stage heavy at a history if \(\bar p(S)\ge w/2\). At any heavy stage the conditional probability of a hit is at least P, and by (6) a hit at a heavy stage precludes all later heavy stages. Thus the sum over stages of probabilities of a hit at a heavy stage is at most one. The expected number of heavy stages is at most \(1/P\). Averaging the J stage laws over histories therefore gives S mass at most
\[
                              w/2+1/(JP)\le w .
\]
This argument works for each S without knowing any S. The atom and small-set bounds pass to the average, and (4) for v gives \(R(p,v)\le \lambda\le w\). This proves (3) by descending induction, hence (2).

**Implementation.** Date counts are polynomial in n at the fixed parameters, since \(F=O(\log(2n))\). The number of stages, number of dates selected at one stage, and number of recursive levels are constants, so full branch enumeration takes polynomially many calls. For rational sizes use the implementation of de47e8a7c6f94551 used in the proof of 7a6c53858cec00e7. With the base parameters a nonsolving position law is an average of \(\lceil4\lceil\log_2(2n)\rceil/\xi\rceil^r\) uniform laws on sets of size \(M/4\), with \(\xi\) the constant from de47e8a7c6f94551. Hence its bit bound is independent of the prior. At each higher level the returned law is a sum of polynomially many such next-level laws with weights determined only by uniform stages and products of date probabilities of denominator \(FN\). Induction gives a polynomial bit bound on nonsolving outputs independent of the prior size. Each prior supplied at a date is made from the input v and polynomial sums of these output laws, since retained \(\nu_t\)'s are themselves averages of such laws or v. Exact arithmetic thus remains polynomial, including in the prior bit length. The exponent may depend on all the fixed parameters. None of the auxiliary observations or property tests need be implemented.

**Hidden covers.** If S has a distribution as in the statement then under (2) its expected p-mass is at most \(\epsilon\), whereas summing inclusion probabilities against p gives strictly more. For the stated order specialization, in any display \(x_1<x_2<x_3<x_4\) choose ordered pairs \((x_2,x_1)\) and \((x_3,x_4)\). Now i must be to the left of \(x_2\) and to the right of \(x_3\), which is impossible. Hence (1) is empty for this selection, and the empty set fails \(\mathcal R_0\). If there is no display the requirement already fails. Finally apply 638275a869c50ecf for the game implication.
