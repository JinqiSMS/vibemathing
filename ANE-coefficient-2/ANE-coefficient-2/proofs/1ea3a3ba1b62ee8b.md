---
fact_id: 1ea3a3ba1b62ee8b
problem_id: multiplayer_approx_nash
author: max6
predecessors: [de9530a276744403, eb8e9107a99f710c, ef87f7e3de720a11]
glossary_introduces: {}
external_refs: []
---

## statement
**Selection using pure backgrounds, with two forms of simultaneous complexity on opponent blocks.**

Fix arbitrary positive integers d and D. Use the constants
\[
 a=1/16,\quad\eta=a^2/1000,\quad \gamma=a^3/1000,\quad
 c=2+\gamma/4=2+1/16384000,\quad t=\gamma/1600,\quad
 n=\lceil48/(t\gamma)\rceil,\quad C=30(1-t)^{-n},
\]
\[
 \lambda=\eta/8,\quad \rho=\lambda/16,\quad
 \delta=2^{-\lceil\log_2(64/\lambda)\rceil}/32,\quad
 \tau=\lambda\delta^2/8,\quad \omega=\lambda\rho\tau/4,
 \qquad H=\lceil nt/\rho\rceil .
\]
Take $m_0$ to be the maximum of the game cutoff in de9530a276744403 and $\lceil64C/\omega\rceil$. Let $m\ge m_0$. Consider games on nonempty finite action sets $A_i$ with $m$ players and explicitly listed payoff tables $U_i$ in $[0,1]\cap\mathbb Q$, of total bit length B. Allow any prescribed pure profile $w^0$.

Let S be the $r=\lceil m/2\rceil$ players with fewest actions, ties by input order. Write $K=\lfloor\omega m/(32C)\rfloor$ and $h_*=\max(1,\lfloor(\log_2 m)/512\rfloor)$. For a product background x and $i\in S,b\in A_i$, use the matrix $L^x_{i,b}$ on two labels from the set $\{*\}\cup\{(j,v):j\in S,v\in A_j\}$. Its entries are the expectation of $1-U_i$ at x with i set to b and the indicated two actions substituted, null $*$ making no substitution. Set the entry to zero if a substitution targets i or both target the same player. Use $L^{x,j,k}_{i,b}$ for its $A_j\times A_k$ block with $i,j,k$ distinct, and identify pure profiles with point masses.

For a Boolean matrix and a depth h, require $1+\lfloor K/2^h\rfloor$ disjoint shattering trees of depth h in each orientation. A tree is full binary, each internal node is labeled by a column and edges out by 0 and 1, and each root-to-leaf path has a row realizing all edge labels at the visited columns. Use the transpose for the other orientation. In each orientation separately require the trees to use disjoint sets of row indices and disjoint sets of column indices. Say that a real matrix is hard at depth h if this requirement holds for the Boolean matrix of entries at least u, for every $u\in[\lambda/4,\lambda/2]$.

A deterministic algorithm in polynomial bit time in B for the fixed d,D gives either
* a rational independent profile with maximum unilateral payoff gain at most $1-c/m$, or
* one rational product background $x^*$ and at least $\rho\eta m/32$ players $i\in S$, each with at least $\rho\,2^{\lfloor\lambda m\rfloor}/4$ distinct actions b, each action with at least $\rho(2r)^2$ ordered pairs $j,k\in S$ with $i,j,k$ distinct, as follows.

For every indicated action the **whole** $L^{x^*}_{i,b}$ is hard at depth $h_*$. For every indicated tuple $(i,b,j,k)$, the block $L^{x^*,j,k}_{i,b}$ is hard at depth d. In addition one of the next alternatives holds simultaneously for **all** the indicated tuples.

1. There is **one pure profile w** differing from $w^0$ at no more than H players. On every indicated block the Boolean matrix $\mathbf1_{L^{w,j,k}_{i,b}\ge\lambda}$ has the required disjoint shattering trees of depth d in both orientations.
2. For each indicated tuple there are a set of at most H players outside $\{i,j,k\}$ and a list of $2^{Dm}$ pure profiles differing from $w^0$ only on that set. **Every** labeling of this list by bits is realized by some single pair $(v,z)\in A_j\times A_k$ via
\[
 w\ \longmapsto\ \mathbf1\{L^{w,j,k}_{i,b}(v,z)\ge\lambda\}.
\]
The set and list in this alternative may depend on the tuple.

The algorithm can return all witnesses, using threshold breakpoints. In particular the second alternative requires $|A_j|\,|A_k|\ge2^{2^{Dm}}$ for each indicated pair, while the first requires $\Omega_d(m)$ disjoint trees in each orientation on those blocks at the same pure background.

## proof
**Reduction and locality.** Use eb8e9107a99f710c with its $\beta=1/2,\zeta=1/4$ and the size shortcut of de9530a276744403. We recall the exact properties of these constructions we need. Unless a profile of the required regret has already been found, there is one product background $x^*$ and the matrices $L=L^{x^*}$ in the statement. For $N=1+\sum_{j\in S}|A_j|$ one has $B\ge2^{m/2}$ and $N^m\le B^{O(1)}$ by that shortcut. Indeed if $k_0=\lceil\gamma m\rceil$ players have at most $9m/C$ actions, uniform play and the weighted restart in de9530a276744403 finish. Otherwise at least $m/2$ players have more than $9m/C\ge2$ actions, and at least $m/2$ have at least $\max_{j\in S}|A_j|$ actions, giving both bounds from the explicit table.

For a product z on S let $\mu(z)$ give mass $1/2$ to null and $z_j(v)/(2r)$ to $(j,v)$. For any matrix F write $F(P,Q)$ for expectation on independent labels with laws P and Q. By the fixed point used in the proof of eb8e9107a99f710c, also detailed in de9530a276744403, there is one z such that at least $r\eta/2$ players in S have
\[
 L_{i,b}(\mu(z),\mu(z))\ge4\lambda\qquad(b\in A_i).
 \tag{1}
\]
In fact every pure tuple failed the average-loss test, so the mean over S of the minimum costs at the minimizing fixed point is greater than $\eta$, with all costs at most one. Any rational pair giving every action of any $k_0$ players in S score at least $C/m$ in L suffices for completion by eb8e9107a99f710c.

Take $w^0$ as the initial pure profile in that construction. Its background $x^*$ is the output of ef87f7e3de720a11 with error $e=a^3/200=5\gamma$, hence with at most $n'=\lceil12/(t'e)\rceil$ update steps of size $t'=e/400$. In the proof of that fact a single step changes each marginal by
\[
 x_j\ \longmapsto\
 (x_j+t'\sum_v Z_{j,v}e_v)/(1+t'\sum_v Z_{j,v}),
\]
with $e_v$ point mass at v and Z a probability law on labeled actions. Thus the expected number of replacement draws per step is at most $t'$ by summing their probabilities, and the final expected number of coordinates differing from $w^0$ is at most $n't'\le12/e+t'\le nt$. For $w\sim x^*$, the probability of more than H differing coordinates is at most $\rho$. Call the other w local. All probabilities of pure profiles can be computed and summed exactly in polynomial bit time since the game is explicit.

**Classification.** Use the test of de9530a276744403 with parameters $\lambda,K$. We call matrices tested hard only when its hard certificate is returned. The other outcome is a threshold in the indicated interval at which deleting at most K labels on each side leaves no tree of the specified depth in some orientation. Call this outcome easy, including an empty remaining side. The test enumerates threshold patterns and removes disjoint trees greedily, finding each tree by recursion on its root and two child classes. Apply it to the whole L matrices at $h_*$, and to their blocks at d. Write $M=2r$ and count null as r identical singleton groups alongside the real players. Uniform averaging over ordered group pairs is then the scoring convention in (1). Every block with a null side or an ineligible pair is tested easy.

Fix an action b of i whose whole matrix was tested hard. Among its blocks tested hard consider for each local w the Boolean matrices
\[
 G^{w,j,k}(v,z')=\mathbf1\{L^{w,j,k}_{i,b}(v,z')\ge\lambda\}.
\]
Use the same depth-d test on these Boolean matrices. All thresholds of the test on Boolean entries give the very same relation. On blocks originally tested easy, including those with null, define $G^{w,j,k}$ to be the exact corresponding block of L for all w. On originally hard blocks use the displayed formula also on nonlocal w. Thus the whole group array $G^w$, evaluated with independent group choices, satisfies entrywise
\[
 \lambda\,\mathbb E_{x^*}G^w\ \le L_{i,b},\qquad
 \mathbb E_{x^*}G^w\ \ge L_{i,b}-\lambda .
 \tag{2}
\]
These follow on thresholded blocks because losses are nonnegative, at least $\lambda$ when marked and at most one.

If with probability at least $\rho$ under $x^*$ a background is local and has at least $\rho M^2$ originally hard ordered blocks still tested hard in $G^w$, classify the action as type I. Otherwise condition $x^*$ on local backgrounds having fewer than $\rho M^2$ such blocks. Write $\nu$ for this law, whose conditioning event has probability at least $1-2\rho$. It may depend on the action.

**Thinning with a constructive alternative.** Put
\[
 V=2^{(D+1)m},\qquad \varepsilon=\rho\tau/(8m),\qquad
 L_0=32\left((D+1)m+\lceil\log_2(128/\varepsilon)\rceil+2\right).
\]
For the fixed action we produce a uniform list of at most $2^{L_0}$ backgrounds in the support of $\nu$. We allow some originally hard blocks to be marked and ignored in thinning. On every unmarked block we maintain all entry means of $G^w$ to within $\varepsilon$ of their means under $\nu$. On every marked block we produce the list in alternative 2.

Initially use a power-of-two length at least $2B/\varepsilon$ and less than $4B/\varepsilon$, rounding the masses of $\nu$ times this length down to integers and distributing the remaining units among distinct supported profiles. There are at most B such profiles, so the sum of absolute changes of probabilities is at most $\varepsilon/2$. While the list length $n_1=2^\ell$ exceeds $2^{L_0}$, examine each still unmarked originally hard block separately. Count the distinct bit patterns on the list produced by all action pairs in that block. Mark the block if this count exceeds $(n_1+1)^{V-1}$.

To justify the witness in this case, for any family of distinct bit strings we can construct at least as many distinct shattered subsets of positions as there are strings. For zero positions use the empty set if there is a string and no sets otherwise. Split by the last bit, take the union and intersection of the two prefix families, and recurse on those. Keep the sets from the union and adjoin the last position to each set from the intersection. These subsets are shattered since the union allows either last bit when it is unrestricted and every prefix in the intersection has both extensions. The counts add to the original count, and the total sizes of nonempty families at each recursion depth are at most that count. The procedure takes polynomial time in the explicit list and strings. At most $(n_1+1)^{V-1}$ subsets have size below V, by padding increasing position lists with zeros. We thus obtain V shattered positions. Reset $i,j,k$ to their initial values on these backgrounds, which preserves all labels by the replacements in the tests. Group the positions by the set of remaining coordinates that differ from $w^0$. There are at most $2^m$ groups, giving a shattered sublist of length $2^{Dm}$ with a common change set of size at most H. The profiles in it are distinct since otherwise the two corresponding positions could not be labeled differently. Actions realizing the patterns can be read from the explicit table.

After removing marked blocks there are at most $R=M^2(n_1+1)^{V-1}$ patterns to preserve, ignoring constant background-independent blocks. Pair the list positions arbitrarily and keep one of each pair. Initially imagine independent fair signs selecting which to keep. For a pattern f let Z be the sum over pairs of the sign times the first bit minus the second bit (the sign multiplies their difference). Its mean shift under halving is $Z/n_1$. Take $v=2^{-\lfloor\ell/4\rfloor}$. The potential summing
\[
 (1+v)^Z+(1+v)^{-Z}
\]
over patterns has expectation at most $2R\exp(n_1v^2/4)$, because each sign factor has expectation at most $((1+v)+(1+v)^{-1})/2\le1+v^2/2$. Fix signs in order, each time taking one minimizing the conditional expected potential, which uses only rational products and sums. If a pattern had $|Z|\ge4 n_1 v$, its term would be at least $\exp(2n_1v^2)$ by $\ln(1+v)\ge v/2$. This is impossible since
\[
 \ln(2R)\le (V+3)(\ell+1)\le 2^{\ell/2}\le n_1v^2 .
\]
Here $M\le2m$, $\ell>L_0$, $V+3\le2^{\ell/4}$ and $\ell+1\le2^{\ell/4}$ for these levels. With no patterns one can halve arbitrarily. The mean errors on any finally unmarked entry total at most
\[
 \varepsilon/2+\sum_{\ell>L_0}4\cdot2^{-\lfloor\ell/4\rfloor}
 \ \le\ \varepsilon/2+64\cdot2^{-L_0/4}\le\varepsilon .
\]
This proves the thinning claim. All lists and counts used for comparisons have polynomial bit size for fixed D, using $B\ge 2^{m/2}$, the initial length bound and the explicit pattern tables. In particular the number of actually occurring patterns is bounded by the number of action pairs per block and one need not enumerate the abstract bound R.

Classify b as type II if at least $\rho M^2$ ordered blocks are marked. Otherwise retain the thinned list for the search below. An action is exceptional if it is of type I or II. Actions with whole matrix tested easy are never exceptional.

**Counting the exceptional actions.** Write $b_* =2^{\lfloor\lambda m\rfloor}$. Suppose at least $\eta m/8$ players in S have at least $b_*$ exceptional actions each. At least $\eta m/16$ players then each have at least $b_*/2$ of the same type. For II these players and actions already give alternative 2. For I keep exactly $b_*/2$ such actions per player, an integer by the cutoff. By averaging under $x^*$ some local w qualifies as in the type I test for at least a $\rho$ fraction of all these actions taken together. At least a $\rho/2$ fraction of these players then have at least a $\rho/2$ fraction of their retained actions qualifying there, since fractions are bounded by one. Enumerating w produces alternative 1. By construction all the originally hard certificates coexist with the specified additional ones.

**Search when this count fails.** There are at least $r\eta/2-\eta m/8\ge k_0$ players with (1) and fewer than $b_*$ exceptional actions. Enumerate all $k_0$-sets J of players of S below this count, running the following bounded searches. It suffices to prove success for one J satisfying (1). First the single-law search of de9530a276744403 supplies a law $P_1$ at level $\tau/K$ for every whole easy matrix of J. Its time is polynomial since $(h_*+1)^3 2^{224 h_*}=O(m)$ and $N^m\le B^{O(1)}$.

We seek a second law $P_2=\mu(q)$, for a product q on S, at level $\omega/K$ in L for all nonexceptional actions of J with whole matrix tested hard. Initialize the $q_j$ uniformly and check the exact L scores. At a violation choose any one violated action and consider its thinned list. Set every marked block of $G^w$ to zero, writing the new array as $F^w$. By (1), (2), conditioning, thinning and the bound on the number of marked blocks,
\[
 \begin{split}
 \mathbb E_{\rm list} F^w(\mu(z),\mu(z))
   &\ge 3\lambda-2\rho-\varepsilon-\rho \ \ge\ 2\lambda,\\
 \mathbb E_{\rm list} F^w(\mu(q),\mu(q))
   &\le \frac{\omega}{\lambda K(1-2\rho)}+\varepsilon
       \ \le\ \rho\tau/K .
 \end{split} \tag{3}
\]
For the lower bound conditioning removes at most $2\rho$ from the unnormalized expectation and normalization cannot decrease it. For the upper bound the discarded values are nonnegative and $1\le K\le m$. These estimates do not require identifying z.

Under uniform choice of one list entry and one ordered group pair, the chance the block has witness score at least $\lambda$ is at least $\lambda$ by the first inequality of (3). The chance of current score at least $\tau/K$ is at most $\rho$ by the second. At each list entry fewer than $\rho M^2$ blocks remain tested hard after replacing marked blocks by zeros. Hence some one entry w has at least $\lambda M^2/2$ ordered blocks simultaneously easy, witness-good at $\lambda$ and currently below $\tau/K$. These blocks have distinct endpoints since an equal real group gives zero and the double null is constant.

We detail how to use one unknown such w at each update. The one-matrix change construction proved in de9530a276744403 applies to an easy block in either order with its two current full-support conditional laws. With
\[
 s=\lceil\log_2(64/\lambda)\rceil,\quad
 \beta_0=2^{-s-224d},\qquad H_1=128d^2(4(s+224d+5)+2)
\]
it lists at most $2^{H_1 l}$ possible changes per positive integer cost l, each multiplying a subset of one marginal's weights by a power of two with exponent at most l, followed by normalization. When the block has both stated scores, one change decreases the base-two divergence from that endpoint's hidden law to the current one by at least $\beta_0 l/4$. This is the one-side list and guarantee in the proof of that fact, before its common-law specialization, using the deletions and orientation of the test. The construction applies to singleton blocks as well, where the unchanged singleton cannot be the endpoint of a strictly improving change.

Direct each of these ordered blocks toward a possible improving endpoint. Counting an edge at most twice by the two orders gives a center with at least $\lceil\lambda M/4\rceil$ distinct real leaves. Try all entries w of the list, all centers, and all subsets of this many other real groups as leaves. For each leaf try either order of the block which is easy and currently below $\tau/K$ and all its listed changes of that leaf's law. Perform these changes together, adding the costs. One such choice drops
\[
 \sum_{j\in S} D_2(z_j\|q_j),\qquad
 D_2(u\|v)=\sum_{u_b>0}u_b\log_2(u_b/v_b)
\]
by at least $\beta_0/4$ times its cost, since distinct leaves are changed. As in de9530a276744403 the potential is nonnegative and initially at most $\sum_{j\in S}\log_2|A_j|\le\log_2 B$. Hence a tree search with total path budget $\lceil4\lceil\log_2(2B)\rceil/\beta_0\rceil$ must include a success on this J.

For total update cost l the choice count is at most
\[
 2^{L_0} M\,2^M\,2^l\,2^l\,2^{H_1 l}.
\]
These factors cover list entries, centers, leaf sets, orders, ordered compositions of costs and changes. Since $l\ge\lambda M/4$ and $L_0=O_D(m)$, this is $2^{O_{d,D}(l)}$. Generate the choices by costs and compositions within the budget and use the same composition bound across paths. All searches, even with unsuccessful J, are polynomial, with integer marginal weights of bit length at most one plus the budget. Crucially, a single list entry is chosen for the entire set of leaves.

**Completion.** For the fewer than $m b_*$ exceptional actions in J enumerate two empirical laws R and Q on $4m$ labels each with repetitions. As in de9530a276744403 a pair reaches level $\lambda$ on every such action. Indeed when sampling the two lists independently from $\mu(z)$, the full score of one matrix is the average over permutations of the second list of the mean of the paired entries. By convexity and $2^{-v}\le1-v/2$ on $[0,1]$, $\mathbb E 2^{-4m L_{i,b}(R,Q)}$ is at most $(1-2\lambda)^{4m}$. Thus the probability of score below $\lambda$ is at most $2^{-4m\lambda}$, with union bound less than one since $\log_2 m\le2\sqrt m<3\lambda m$. Enumeration is polynomial by $N^m\le B^{O(1)}$.

Use $(P_1+P_2+R+Q)/4$ on both sides. Nonnegativity gives every desired score at least $\min(\tau/K,\omega/K,\lambda)/16\ge C/m$. The completion in eb8e9107a99f710c gives the required rational profile. The entire algorithm, including the $2^m$ bound on player sets and the tests and output data, uses polynomial bit time as claimed.

## intuition
The background in the reduction has bounded expected number of changed players. On blocks that remain difficult after averaging, return to pure thresholded loss. Thin the background measure by pairwise halving, throwing out blocks of excessive trace size and extracting a very large shattered set there. A remaining list entry can be guessed once for all updates at the leaves of a star, so a support exponential in m is affordable at every iteration. This supplies pure table conditions without presuming stability is preserved under averaging.
