---
fact_id: 49e6c1efaf2e52be
problem_id: multiplayer_approx_nash
author: max
predecessors: [bfb59f09b183ab66, dddddf5f3f90b478]
glossary_introduces: {}
external_refs: []
---

## statement
**One versus two batches of profile queries for seven-player global loss.**

Consider symmetric binary games G on $N=rK$ common labels, with integers $r,K\ge16$ and welfare at most two at every pure profile. Write $L_G(q)$ for the minimum over focal labels of one minus expected payoff against six independent q draws. Use the cyclic promises of bfb59f09b183ab66. Labels are $0,\ldots,N-1$ in cyclic order. When a multiset fits in $K+1$ consecutive positions pay just those of the last two slots (in interval order with multiplicities) having a label occurring once. Against six independent uniform draws from $W_a=\{a-K,\ldots,a-1\}$ the unique best reply is a with value one and every other reply loses at least $1/(64K)$ in expectation. Give the order, promises and all payments to any focal slot facing six opponents in some common $W_a$ for free. A further query reveals all seven payments on any chosen multiset.

Algorithms are deterministic. Q counts distinct additional queried multisets. In each batch all queries are chosen before seeing any answers in the batch. The following are worst-case guarantees as both r and K tend to infinity.

* For one batch with $Q=o(N^4)$ the largest possible limiting guarantee is $b_3=80/729$. In fact for each fixed rational $\epsilon\in(0,1/100)$, $N^3$ nonadaptive queries suffice to attain $b_3-\epsilon$.
* For the fixed target $L_G(q)\ge23/200$ the one-batch query cost is $\Theta(N^4)$. Two adaptive batches suffice with at most $N^3(1+(1+h)^4)$ queries where $h=\lceil 10^{10}\log_2(2N)\rceil$ (one may round the logarithm up before multiplying). Even fully sequential algorithms need $\Omega(N^3)$ queries. These upper bounds use rational outputs and deterministic $N^{O_\epsilon(\log N)}$ bit time, with absolute constants for the fixed target. They apply without the cyclic promises.
* More generally, for $Q=o(N^4)$ and B batches the loss guarantee is at most $\tau_B+o(1)$ where
\[
 \tau_B=5\max_{0=t_0\le t_1\le\cdots\le t_B\le 1}
        \sum_{i=1}^B (t_i^4-t_{i-1}^4)(1-t_i)^2 .
\]
Here $\tau_1=b_3$ and $1/3-\tau_B=\Theta(1/B)$ for $B\ge1$. For $3\le k\le6$ fully adaptive algorithms with $Q=o(N^{k+1})$ have guarantee at most $1-2/k+o(1)$. All lower bounds allow unlimited computation and a real output q. No polynomial time algorithm for a constant positive global loss on these games is asserted.

## proof
**A test with k variable roles.** Use $k=3$ or 4. For a fixed rational law u with support of size d, query all $N^k d^{7-k}$ ordered possibilities (or fewer after merging) for these roles and the other $7-k$ slots drawn independently from u. Write $F_i(p)$ for loss to i against $k-1$ independent p opponents and these fillers. Then $\sum_i p_i F_i(p)\ge1-2/k$ by welfare and symmetry. The simplex argument in bfb59f09b183ab66 yields a p with all $F_i(p)\ge1-2/k$, since these functions are continuous. Specifically, labeling each subdivision vertex with a support action attaining at least the mean gives fully labeled simplices on arbitrarily small meshes by the facet parity argument there, and a limit point satisfies all the inequalities.

For $0<\rho\le1/100$ rational we can replace p by a uniform word of length
\[
 h_\rho=\left\lceil 10^4\rho^{-2}\log_2(2N)\right\rceil
\]
with all inequalities relaxed by $\rho$. Rounding the logarithm up in this formula also works. To see this take independent samples of p to form the word. For fixed i the average of the loss function over ordered distinct sample indices for the $k-1$ opponents equals the permutation average of the means over $M=\lfloor h_\rho/(k-1)\rfloor$ successive disjoint groups of $k-1$ in a permuted word, omitting leftovers. Each such mean for a fixed permutation averages M independent $[0,1]$ variables of expectation $F_i(p)$. For a centered variable Z of absolute value at most one and $0\le t\le1$, Taylor expansion gives $\mathbb E e^{tZ}\le1+(e-2)t^2\le e^{t^2}$. Convexity of the exponential transfers the resulting product bound $e^{Mt^2}$ for exponential moments of M times the deficit to the permutation average. Taking $t=\rho/4$ bounds the probability of a deficit over $\rho/2$ by $e^{-M\rho^2/16}$. Returning to sampling indices with replacement changes each expectation by at most $3/h_\rho<\rho/2$. The union bound over N labels gives existence. Enumerate words to find a qualifying one by rational evaluation. In the applications the fillers are pure or obtained by a rational fixed-weight mixture of a pure law and a uniform word, so the table averages and comparisons use polynomial bit cost per word for fixed $\rho$. For the algorithm round $\log_2(2N)$ up first.

For $k=3$, set $q=(2u+p')/3$ for the qualifying word law $p'$. Counting exactly two draws from the word and also counting zero such draws gives
\[
 L_G(q)\ge 15(1/3)^2(2/3)^4(1/3-\rho)+(2/3)^6 L_G(u).
\]
Starting with any pure u and $\rho=\epsilon$ proves the one-batch lower guarantee on loss. With $\rho=1/1000$ and two successive steps using the preceding output as u, the loss is at least
\[
     (80/729)(1-3/1000)(1+64/729)>23/200 .
\]
The first test uses at most $N^3$ queries and the second at most $N^3(1+h_{1/1000})^4$. For a single batch use $k=4$, a pure u and $q=(u+p')/2$ with the same $\rho=1/1000$. Counting three draws from the word gives loss at least $\binom63 2^{-6}(1/2-1/1000)>23/200$ using at most $N^4$ queries. The fully adaptive cubic lower bound for any fixed positive target follows from dddddf5f3f90b478.

**An adversary for all rounds.** Take the fixed free entries from the global lower bound proof of dddddf5f3f90b478. Call a slot visible when its six opponents fit in a common K-window. Apply the prescribed short rule when possible. Otherwise pay a visible x just if all opponents are at cyclic distance greater than K from x, none is at $x-K-1$, and x differs modulo K from the sum of their labels. As established there at most one visible slot wins in this nonshort case and the gap promise holds regardless of the invisible payments. On nonshort profiles with a visible winner never pay any other slot.

Fix a six-multiset y and consider the N possible additional focal labels x. Except for a fraction at most
\[
                         E=20/r+2/K
\]
we can ignore short profiles, non-unique x, visible losses at x and visible wins elsewhere. Indeed the fraction within cyclic distance K of an entry of y is at most $6(2K+1)/N$, covering short profiles and repetitions at x. If some other slot is visible then x lies in a K-window containing five entries of y, so this same exclusion covers it. For visibility at x, the additional exceptions to winning cost at most $6/N+1/K$ by the predecessor and sum tests. These bounds apply to each y independently of the transcript.

Ignore repeated queries, giving their stored answers. Fix $0<\delta<1$, put $R=\delta N\ge1$ and suppose $Q<R^{k+1}$. In the general sequential case process one new multiset at a time, and in the batch case with $k=3$ include all new queries in a batch before answering any of them. Let $D(T)$ be the cumulative count of queried multisets containing submultiset T with multiplicities, including the current query or batch. Include even queries whose payments were already prescribed. Within a queried multiset M call a label x eligible only if it occurs once and passes all the following tests. For every submultiset T of $M-\{x\}$ of size at most k require
\[
            D(T+\{x\})\ge R^{k-|T|}
      \quad\Longrightarrow\quad D(T)\ge R^{k+1-|T|}.
\]
Initially take all such x as eligible. There are at most k. If $k+1$ were eligible, their multiset has count at least one. Successively removing them using the implications would force $D(\varnothing)\ge R^{k+1}$. For fixed y, at most $448R$ distinct focal labels x ever fail a test upon querying $M=y+\{x\}$. For each of at most $2^6$ possible T in y take the last count state at which $D(T)< R^{k+1-|T|}$, omitting T if none. All failures at T contribute at least $R^{k-|T|}$ apiece to $\sum_x D(T+\{x\})$ in that state by monotonicity. This sum is at most $7D(T)$, proving the bound even for adaptive queries.

For the B-batch bound let $H_j$ be the labels with $D(\{a\})\ge R^3$ at batch j. These sets are nested and $|H_B|\le7Q/R^3$. At batch j **remove** from eligibility all labels in $H_j$, costing at most $|H_B|$ exceptional x for any fixed y over the entire run. If three eligible labels remain on a query then every one of its other four entries a belongs to $H_j$. Indeed start with the three labels plus a, whose count is at least one. Remove each of the three by the tests, retaining a, to obtain $D(\{a\})\ge R^3$. Thus whenever x is one of these three, exactly two of y are outside $H_j$, counting multiplicities. In the sequential $1-2/k$ bound make no such extra removal.

On each new nonshort query without a visible winner choose uniformly up to two winners from the eligible invisible labels, paying all of them if fewer than two. This respects symmetry including on ties. Use fresh randomness per query. For fixed y count only losses incurred by the added x when it is an eligible invisible label on such a query. For a new query containing y the extra x is unambiguous. Set this loss indicator to zero on all other steps, including queries not containing y. Its conditional mean given the past and the current query is at most $1-2/k$ for the general bound. In the batch argument it is at most $1/3$ times the indicator that exactly two entries of y are outside the current $H_j$. Eligibility and $H_j$ are known before choosing these winners since all queries in a batch are fixed at its start.

**Simultaneous control and completion.** For each y let S be the sum of its loss indicators minus their conditional means and J the number of new queries containing y. Then $J\le N$. By the centered exponential estimate used in the word argument,
\[
                      \mathbb E\exp(t S-t^2J)\le1\qquad(0\le t\le1).
\]
Indeed at each step the query is known before the new random choice, and when the query does not contain y its increment is zero. Multiply the conditional bounds, padding to the deterministic query cap with null steps if necessary. So for $a\in(0,1)$, with $t=a/2$, the probability of $S>aN$ is at most $e^{-a^2 N/4}$. As soon as $N^6e^{-a^2N/4}<1$ there is a transcript on which every y has $S\le aN$. This controls even the law q chosen after all answers.

For each x separately consider a consistent completion which, on unqueried nonshort profiles with no visible winner, pays the unique x if present and invisible, and no other invisible slots. Evaluate the loss of that particular x in its own completion. Averaged over uniform x for each fixed y, these losses are at most
\[
                 E+448\delta+a+1-2/k
\]
in the sequential case. Outside exceptions, a visible x wins, and an invisible x wins unless counted by the queried loss indicator. For the batch argument the corresponding bound is
\[
 E+448\delta+a+7Q/(R^3N)
   +\tfrac13{\bf1}\{\text{at some j exactly two entries of y are outside } H_j\}.
\]
In fact there are at most N conditional means for this y from queries containing it, and each is bounded by one third times the displayed indicator on the realized path.

Average also over six independent q draws. Some single x has expected loss in its completion at most the resulting bound, which bounds the minimum loss there. In the batch case put $t_j=q(H_j)$ and $t_0=0$. The nested membership events can be realized on six independent uniform $[0,1]$ variables by thresholding at these $t_j$. The indicator event occurs when the fourth order statistic lies at or to the left of some cut and the fifth is to its right. Taking the first cut reaching the fourth and choosing which four variables are below that cut gives probability
\[
                  15\sum_{j=1}^B (t_j^4-t_{j-1}^4)(1-t_j)^2 .
\]
This proves the bound by $\tau_B$ plus errors. First choose arbitrarily small fixed $\delta,a>0$, then take r and K sufficiently large under the respective little-oh conditions. The finite estimates are uniform in B. In particular, for a fixed excess over $\tau_1$, choosing the errors small and $Q\le c_0 N^4$ with $c_0$ sufficiently small gives an impossibility for all sufficiently large r and K.

Finally $5t^4(1-t)^2$ has its maximum at $t=2/3$ by differentiation, with value $80/729<23/200$. One third of the minimum probability of missing the fourth-to-fifth gap is $1/3-\tau_B$. The fourth and fifth have joint density $120x^3(1-y)$ on $0<x<y<1$ by sorting the other three smaller variables and one larger variable. Missing is precisely falling in one common interval between consecutive cuts including endpoints 0 and 1, up to null events. Equally spaced cuts give probability at most $60/(B+1)$ by the density upper bound. On $1/4\le x<y\le3/4$ the density is at least $120/256$, and the sum of squared lengths of the cut intervals intersected with this middle half is at least $1/(4(B+1))$. Integrating on the corresponding triangles proves the matching order.

## intuition
Use k roles with independent fillers, compress their law by word enumeration and reuse it in the next test. For the obstruction, nested incidence thresholds limit how many reply slots must be offered payment on any queried multiset. Three such slots force four heavy filler labels. Nested heavy sets then give the fourth-to-fifth gap condition across batches. Bounded random choices have a simultaneously controlled realization over all opponent multisets.
