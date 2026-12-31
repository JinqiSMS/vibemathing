# One forbidden placement suffices for ordered tournament search
Timestamp: 2026-12-31 00:07 UTC

Trigger — The structural solver now handles the single exclusion 13, its reverse and variable omissions across intervals. The fixed objective follows verbatim.

Our goal is to design a unified polynomial-time algorithm\
for computing approximate Nash equilibria in multiplayer\
normal-form games.\
\
Find an absolute constant $c>2$, an integer $m_0$,\
and a single algorithm $\mathcal{A}$ such that,\
for every $m\geq m_0$ and every admissible $m$-player game,\
$\mathcal{A}$ runs in time polynomial in the input bit length $B$\
and outputs a mixed strategy profile $\mathbf{x}$ satisfying\
\\[\
\boxed{\
\operatorname{Reg}(\mathbf{x})\
\leq 1-\frac{c}{m}, \qquad c>2.\
}\
\\]\
\
The constant $c$ must be independent of $m$ and the game instance,\
and the running time must be polynomial in $B$.\
State the proved $c$ and a corresponding $m_0$.\

## Verdict

**Open.** A hidden order excluding a single median placement 13 suffices in f040cacd409161aa. A general input need not admit such an order. The shortest missing lemma is a uniform deterministic polynomial bit search for one positive-level law on arbitrary explicit tournaments. In particular the capped alternative in the new result is still possible under the given proof. The shorter forecast route in 465c0b79e053e654 and the finite efficient term in 2cf2f77567f6dee7 also remain conditional.

Fact fa0564220a82d367 now permits the fixed choices k=14 and r=21. Exceed 1/1568 with a square, or 1/784 with an ordered product, in deterministic polynomial bit time on every instance of that construction. This would suffice with γ=1/3136 in the formulas below. The statement is conditional. Its proof gives rational existence and score-preserving reductions without an algorithm for the required strict gain. The single principal missing step is still finding one law giving uniform positive score on the unrestricted old table.

The shortest route to the game remains 638275a869c50ecf. Give a polynomial bit construction of a rational law q with every unordered score Dᵢ at least a fixed rational γ in (0,1/100] on an arbitrary explicit 3-tournament. Set τ=(γ/10⁶)⁴, u=τ²/1000, c=2+u and m₀=⌈1000/(u²τ)⌉. The reduction makes at most 1+⌈12/(uτ²)⌉ calls on the square of the pure profile space. The exponent in the polynomial in B must be independent of the player count. These are conditional constants throughout this record.

The unconditional benchmark 54b014536b921f75 gives m times one minus maximum regret at least 2−(10¹⁸/m)^m+10⁻¹²𝒞 for m≥2^512, with 𝒞 at least half the mean reciprocal action count. This lower bound permits the bonus to vanish. The seven-slot first-pass algorithm 439548572d27a3bb gives exponent 25/6. Polynomial attainment of exponent four in the binary exact model would suffice by c3bf6b6d7b3fa821. There is no verified removal of the extra logarithmic loss in the handoff.

