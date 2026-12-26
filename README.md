# Unified Modulo-4 Chiral Dynamics of Generalized Collatz Maps & the AACC Verification Suite

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25547928.svg)](https://doi.org/10.5281/zenodo.25547928)
[![Lean 4](https://img.shields.io/badge/Lean_4-v4.37.1_(22_Zero--Sorry_Lemmas)-blue)](#5-formal-verification-lean-4)
[![C++17](https://img.shields.io/badge/C%2B%2B17-GMP_Arbitrary_Precision-00599C)](#6-the-aacc-crucible-verification-suite)
[![Code License: MIT](https://img.shields.io/badge/Code_License-MIT-green.svg)](#license-and-citation)
[![Monograph: CC BY 4.0](https://img.shields.io/badge/Monograph-CC_BY_4.0-lightgrey.svg)](https://creativecommons.org/licenses/by/4.0/)

*Can the statistical drift of an entire family of generalized Collatz systems be classified before computing a single trajectory—and can that classification eventually become a rigorous criterion for every integer orbit?*

This repository hosts the arbitrary-precision verification engine (`AACC_Crucible_v6.10.cpp`) and machine-checked Lean 4 arithmetic modules (`ACT_Classic3x1.lean`, `ACT_Conservation.lean`) accompanying the 45-page mathematical monograph:

> **Unified Modulo-4 Chiral Dynamics of Generalized Collatz Maps: Exact Drift Decomposition, the 524-Class Almost-All Contraction Theorem, and the Nine-Type Hybrid-Stochastic Spectrum**  
> Ying-Chao Chen, MD ([ORCID: 0009-0001-5119-7048](https://orcid.org/0009-0001-5119-7048))  
> **Canonical Preprint & Complete Research Archive (PDF + Lossless Typst Source + Companion Scripts + Audited Logs):**  
> https://doi.org/10.5281/zenodo.25547928 *(supersedes `20549111`, `21975712`, and `21996041`)*

The central distinction is essential: negative statistical drift is not, by itself, a proof of universal boundedness. This framework separates a rigid, unconditional algebraic and 2-adic skeleton from the single open pointwise conjecture that remains.

---

## 1. From an Isolated Puzzle to a Collatz Galaxy

The classical Collatz conjecture asks whether every positive integer eventually reaches `1` under a deceptively simple rule: divide by `2` when even, and apply `3x + 1` when odd. Despite extensive computational verification, a complete proof remains elusive.

A natural question is whether `3x + 1` should be studied not merely as an isolated arithmetic curiosity, but as one distinguished member of a broader family of piecewise-affine dynamical systems. This project develops that perspective across three nested levels:

* **Earth (Classical Collatz):** The familiar `3x + 1` system.
* **Solar System (Symmetric Generalizations):** Single-rule maps of the form `Nx + p`, including `3x − 1`, `5x ± 1`, and `7x ± 1`.
* **Galaxy (Asymmetric Modulo-4 Dynamics):** Two independent odd-branch affine rules, generating a vast family of integer dynamical systems with distinct macroscopic drift regimes.

### Why Modulo 4?

In 1972, John Horton Conway proved that sufficiently general residue-dependent rational-affine iterations are Turing-complete and algorithmically undecidable, and Kurtz and Simon (2007) showed that universal reachability in a natural generalized Collatz class is `Π₂⁰`-complete. Rather than disputing those undecidability results, this framework focuses on pure integer-affine rules with uniform parity-driven halving (`x ↦ x / 2` for all even `x`) at the most economical dyadic scale:

* **Modulo 2 is too coarse:** It distinguishes even from odd integers, but cannot separate **shallow even states (`4k + 2`)**, which return to an odd integer after a single halving, from **deep even states (`4k`)**, which require at least two halvings.
* **Modulo 4 is the natural sweet spot:** It is the smallest dyadic partition that separates shallow and deep even states while splitting odd integers into two branches, `S₁ = {4k + 1}` and `S₃ = {4k + 3}`. Every nonzero odd return passes through the unique shallow-even gateway `S₂ = {4k + 2}`, whose single halving reaches *both* odd branches (`4k + 1` and `4k + 3`), supporting an exact and tractable 2-adic stationary routing structure.
* **Higher moduli (`mod 8+`) fracture the gateway:** Splitting `4k + 2` into isolated one-way exits (`8k + 2 → {1, 5}` and `8k + 6 → {3, 7}`) introduces disconnected residue islands and more intricate routing behavior.

Modulo 4 therefore provides a particularly clean setting for studying how local arithmetic routing governs global dynamical drift.

---

## 2. The Mod-4 Extended Collatz Function (`ECF`) & Backward Compatibility

For odd integer parameters `N₁, N₂, p₁, p₂`, the **Modulo-4 Extended Collatz Function**, denoted `ECF(N₁x + p₁, N₂x + p₂)`, is defined on the full integer ring `ℤ` by `T(0) = 0` and, for `x ≠ 0`:

* `T(x) = x / 2` — if `x ≡ 0 (mod 2)`
* `T(x) = N₁x + p₁` — if `x ≡ 1 (mod 4)`
* `T(x) = N₂x + p₂` — if `x ≡ 3 (mod 4)`

All congruences use canonical Euclidean residues `mod 4 ∈ {0, 1, 2, 3}`, including for negative integers.

### Backward Compatibility

The ECF architecture contains familiar Collatz maps as symmetric special cases:

* **USB 1.0 (Classical `3x + 1`):** `N₁ = N₂ = 3, p₁ = p₂ = 1`.
* **USB 2.0 (Symmetric `Nx + p`):** `N₁ = N₂ = N, p₁ = p₂ = p`.
* **USB 3.0 (Asymmetric `ECF`):** Allowing independent multipliers and offsets across the two odd branches exposes **arithmetic chirality**: exchanging the two rules generally produces a fundamentally different dynamical system (`ECF(A, B) ≠ ECF(B, A)`).

---

## 3. The Drift Discriminant (`Δ*`) & the 524-Class Skeleton

For each odd branch, define its modulo-4 routing signature `Cᵢ = (Nᵢ + pᵢ) mod 4 ∈ {0, 2}`. Because the `4k + 3` branch introduces an intrinsic `+2 (mod 4)` chiral phase shift, the 2-adic stationary even-to-odd halving ratio quantizes onto three exact integers:

```text
ρ(C₁, C₂) = 2 + (C₂ − C₁) / 2   ∈ {1, 2, 3}
```

| Regime | Routing Signatures `(C₁, C₂)` | Stationary Ratio `ρ` |
| :--- | :---: | :---: |
| **Regime I — Chiral Repulsion** | `(2, 0)` | `1` |
| **Regime II — Symmetric Split** | `(0, 0)` or `(2, 2)` | `2` |
| **Regime III — Chiral Capture** | `(0, 2)` | `3` |

Balancing multiplicative expansion (`½ log₂|N₁N₂|`) against stationary halving (`ρ`) yields the **Topological Drift Discriminant**:

```text
Δ* = ½ log₂|N₁N₂| − ρ(C₁, C₂)
```

### No Neutral Drift & Exactly 524 Negative-Drift Classes

* **Odd-Product Parity Barrier (`Δ* ≠ 0`):** Neutral drift (`Δ* = 0`) would require `|N₁N₂| = 4^ρ ∈ {4, 16, 64}`. Since `N₁N₂` is odd, `Δ* ≠ 0` holds unconditionally for every admissible ECF system.
* **Exact 524 Negative-Drift Signature Classes:** Negative drift is characterized by the exact algebraic inequality:

```text
Δ* < 0   ⟺   |N₁N₂| < 4^ρ
```

  This imposes regime-dependent multiplier ceilings: `|N₁N₂| ≤ 3` in Regime I, `|N₁N₂| ≤ 15` in Regime II, and `|N₁N₂| ≤ 63` in Regime III (giving the global ceiling `|N₁N₂| ≤ 63`). Globally, this isolates **exactly 524 signed multiplier–residue signature equivalence classes** (`131` per sign quadrant: `3` in Regime I, `36` in Regime II, and `92` in Regime III), each spanning an infinite lattice of offset pairs `(p₁ + 4u, p₂ + 4v)`.

### Two Chiral Surprises

* **The Rocket and Black Hole Walls:** `ECF(3x − 1, 3x + 1)` has `ρ = 1` and `Δ* ≈ +0.585`, forcing unconditional odd-return expansion outside the trivial fixed points `±1`. Reversing the two branches to `ECF(3x + 1, 3x − 1)` yields `ρ = 3` and `Δ* ≈ −1.415`, forcing strict contraction outside the finite core. Classical `3x + 1` (`ρ = 2, Δ* ≈ −0.415`) sits at their exact arithmetic mean.
* **The 7–9 Cliff Edge:** `ECF(7x + 1, 9x + 1)` sits in Regime III (`ρ = 3`) with `Δ* = ½ log₂(63) − 3 ≈ −0.011360`, lying razor-close to the negative-drift boundary. Simply swapping the two branches produces `ECF(9x + 1, 7x + 1)` in Regime I (`ρ = 1`) with `Δ* ≈ +1.989`. Identical multipliers and offsets can flip macroscopic drift solely through branch assignment.

### Visual Map: The Collatz Galaxy Phase Diagram

![Collatz Galaxy 8x8 Focus Phase Diagram](./collatz_galaxy_8x8_extended.png)

*Figure 1 — An `8 × 8` focus slice (`3x ± 1` through `9x ± 1`) of the infinite Mod-4 Collatz Galaxy `Δ*` phase diagram in the first multiplier-sign quadrant.*

* **Axes:** Each row selects the `S₁` branch rule (`x ≡ 1 mod 4`), and each column selects the `S₃` branch rule (`x ≡ 3 mod 4`).
* **Cell Values & Colors:** Each cell displays the exact discriminant `Δ*` — **blue (`ND`, `Δ* < 0`)** for negative-drift systems and **pink (`PD`, `Δ* > 0`)** for positive-drift systems.
* **Infinite Extension (`⋯` / `⋮`):** The lattice extends indefinitely in all directions across all four multiplier-sign quadrants, containing exactly `524` negative-drift signature classes globally.
* **Highlighted Benchmarks:** Gold marks classic `3x + 1` (`−0.415`); blue (`BH`) and red (`ROCKET`) show the chiral Black Hole / Rocket reversal bracketing it; teal (`CLIFF`) marks the sharpest negative-drift edge `(7x + 1, 9x + 1)` at `−0.011`, contrasted against its dashed red swapped twin (`SWAP`) `(9x + 1, 7x + 1)` at `+1.989`.

### Constant-Operation Drift Classification

Because `Δ* < 0 ⟺ |N₁N₂| < 4^ρ` with `ρ ∈ {1, 2, 3}`, determining the sign of `Δ*` requires neither trajectory simulation nor numerical logarithm evaluation. In the **unit-cost arithmetic model**, this classification takes a constant number of arithmetic and comparison operations (`O(1)`); for arbitrary-length integer inputs, bit complexity depends on input representation and length. Crucially, this classifies the **statistical drift regime** unconditionally; only if the AACC Conjecture below is proved would `Δ* < 0` also serve as a universal orbitwise boundedness certificate.

---

## 4. The AACC Conjecture & the Black Swan Challenge

### From Statistical Drift to Pointwise Boundedness

Part II of the monograph presents an analytical proof of the **524-Class Almost-All Contraction Theorem**, showing that for every system in the 524 negative-drift classes, the contracting set has **natural density `1` on `ℤ`**. That proof is published in full in the Zenodo preprint for independent mathematical scrutiny.

What remains open is the pointwise leap to *every* individual integer seed—the **Absolute Asymptotic Convergence Condition (AACC) Conjecture**:

```text
Δ* < 0   ⟹   ∀ x₀ ∈ ℤ,   sup_{n ≥ 0} |Tⁿ(x₀)| < ∞
```

For a deterministic map on `ℤ`, a forward orbit is bounded if and only if it is **eventually periodic** (entering a finite cycle, including possible absorption at `0`). AACC remains an open conjecture, not an established theorem.

### The AACC Black Swan Challenge

Human mathematicians, AI systems, and independent researchers are equally welcome: verify it, sharpen it, or break it.

* **Primary Target (Refuting AACC):** Exhibit **one** admissible ECF system with `Δ* < 0` and **one** integer seed `x₀` whose forward orbit is rigorously proved **unbounded** (equivalently, **not eventually periodic**). A single certified counterexample refutes AACC.
* **Stronger Target (Refuting 2-adic Stationary-Frequency Realization):** Analytically construct an infinite zero-avoiding trajectory—**not eventually periodic**, in any `Δ* ≠ 0` class—whose empirical odd-branch or halving frequencies fail to converge to the predicted 2-adic stationary law.
  * *Logical Distinction:* Finite cycles (and orbits that eventually enter them) trivially exhibit persistent frequency bias without refuting either target. Likewise, refuting the stronger stationary-frequency conjecture in a `Δ* > 0` system does not refute AACC, which strictly requires an **unbounded** orbit inside a `Δ* < 0` class.

### What Counts as a Black Swan?

A valid counterexample requires a mathematical proof of unboundedness. The following are **not** sufficient on their own:

* A trajectory that has not closed after millions of iterations.
* An initial seed with hundreds of thousands of digits.
* An exceptionally large transient peak or finite interval of positive empirical drift.
* A `[U]` finite-horizon unresolved record emitted by the verification engine.

Finite computation can surface promising candidates, but cannot by itself prove infinite-horizon divergence.

### Current Computational Evidence

Within tested finite horizons, empirical sweeps remain consistent with AACC without exception:

* Complete finite-horizon resolution across all `131 / 131` first-quadrant negative-drift classes (`3,004`-digit and `12,004`-digit seeds).
* Mixed-sign ECF trajectories starting from `100,001`-digit seeds.
* Structured `2,001`-bit 2-adic adversarial "pseudo-black-swan" stress tests on the cliff-edge system `ECF(7x + 1, 9x + 1)`.
* Mersenne-family trajectories extending to `2^(10⁷) − 1`.

These results test and stress the conjecture; they do not establish universal boundedness.

* **Found a Candidate Counterexample?** Open a GitHub Issue specifying `(N₁, N₂, p₁, p₂)`, the exact seed `x₀`, the step horizon, and the SHA-256 cryptographic outcome record emitted by `AACC_Crucible_v6.10.cpp`.

---

## 5. Formal Verification: Lean 4

This repository includes two Lean 4 modules formalizing **22 finite modular and integer arithmetic lemmas** from Parts I and II. Both modules compile on **Lean 4 `v4.37.1` (Stable)** with zero errors, zero warnings, and zero `sorry` placeholders, verified directly in the Lean kernel (without `native_decide` or custom axioms):

| Module | Lemmas | Scope | Dependencies | Verification Command |
| :--- | :---: | :--- | :--- | :--- |
| `ACT_Classic3x1.lean` | 14 | Part I (`3x+1` mod-4 boundary flow, Mersenne block exits, scaling identities) | `Init` only (zero external deps) | `lean ACT_Classic3x1.lean` |
| `ACT_Conservation.lean` | 8 | Part II (chiral `+2 mod 4` shift, `ρ ∈ {1, 2, 3}` quantization, `Δ* ≠ 0`, &#124;N₁N₂&#124; ≤ 63) | Mathlib (`Ring`, `NormNum`) + core `omega` | `lake env lean ACT_Conservation.lean` |

* **Zero-Install Web Inspection:** Paste either `.lean` file directly into the [Lean Web Playground (`live.lean-lang.org`)](https://live.lean-lang.org/) under `Stable Release (v4.37.1)`.

### Formalization Scope

These modules mechanically certify the 22 finite arithmetic lemmas listed above. They do **not** formalize:

* The AACC Conjecture (which remains open).
* The analytical 2-adic Haar measure construction and natural-density-one contraction theorem.
* The stochastic Foster–Lyapunov recurrence proofs of Part III.

Those analytical arguments are presented in the Zenodo monograph for conventional mathematical audit and future formalization.

---

## 6. The AACC Crucible Verification Suite

This repository includes the standalone arbitrary-precision C++17 / GMP engine **`AACC_Crucible_v6.10.cpp`** (archival build `v6.10-TH`), designed for reproducible finite-horizon exploration and falsification testing on desktop or compatible mobile C++ environments (e.g., Termux / Cxxdroid).

### Core Features

* **Tri-State Cryptographic Outcome Records:** Every finite-horizon run is classified as `[C]` (Canonical Cycle Certificate), `[Z]` (Terminal Zero-Absorption Witness), or `[U]` (Finite-Horizon Unresolved Record), sealed with embedded SHA-256 digests over canonical ASCII outputs for reproducibility.
* **Memory-Efficient Cycle Detection:** Uses Floyd's tortoise-and-hare algorithm with crash-safe checkpoint/resume to extract macroscopic cycles (`λ > 390,000`) without storing full trajectory histories. The number of stored states remains bounded independently of the iteration count, while arbitrary-precision integer storage still scales with the magnitudes of the values being processed.
* **4,096-Cell Phase Classification:** Algebraically classifies the `64 × 64` first-quadrant parameter grid (`N₁, N₂ ∈ {1, 3, …, 63}`) and audits all `131` negative-drift signature representatives.
* **Numerical Drift Diagnostics:** Logs empirical finite-time drift and normalized affine-offset contributions along trajectories for direct comparison with the theoretical stationary model.

### Compilation & Usage

```bash
# Install GMP (Ubuntu / Debian)
sudo apt-get install libgmp-dev

# macOS (Homebrew)
brew install gmp

# Compile with maximum optimization
clang++ -O3 -std=c++17 -pthread AACC_Crucible_v6.10.cpp -lgmpxx -lgmp -o aacc_v6

# Execute the engine
./aacc_v6
```

### Companion Research Software (Archived on Zenodo)

The complete companion software package—including `Collatzology_Suite.cpp` (`v7.2-TH`, nine-type hybrid-stochastic simulator and cycle hunter), `verify_100digit_bounds.py` (100-digit `mpmath` audit), `ha_adm_experiment.py`, `ha_adm_adversary.py` (2,001-bit 2-adic adversarial tests), and full execution logs—is permanently archived at:

https://doi.org/10.5281/zenodo.25547928

---

## 7. The Unified Monograph & Open Proof Obligations

The canonical 45-page monograph on Zenodo (`10.5281/zenodo.25547928`) develops the theory in three progressive parts:

* **Part I — Single-Star Microscopic Geometry (`3x + 1` & Symmetric `Nx + p`):** Exact multiplicative drift decomposition, seed-independent `O((ln m)/m)` harmonic-number offset bounds, the mod-4 boundary flow identity `N(S₂) = m + δ₂`, Mersenne-tail block dynamics, conditional two-phase scaling limit `Λ = ln 12 / ln 4` (audited to 100 digits), and a `12.2556%` Jensen tightening of the Sinisalo Diophantine cycle window.
* **Part II — Deterministic Modulo-4 Chiral Dynamics (`ECF` on `ℤ`):** Arithmetic chirality, quantized stationary regimes `ρ ∈ {1, 2, 3}`, the exact 524-class negative-drift classification, 2-adic cylinder constructions, the 524-Class Almost-All Contraction Theorem (generalizing Korec's contraction theorem symmetrically on `ℤ`), the pointwise AACC Conjecture, and arbitrary-precision falsification experiments.
* **Part III — Nine-Type Hybrid-Stochastic Spectrum & Higher Moduli:** Nine hybrid-stochastic routing types spanning half-integer regimes `ρ ∈ {1.0, 1.5, 2.0, 2.5, 3.0}`, weighted stationary-distribution superposition, the parabolic valuation-variance law `Var(ν₂) = (ρ − 1)(4 − ρ)`, Péclet-type finite-time evaporation diagnostics, unconditional pointwise Foster–Lyapunov recurrence under uniform 2-adic offset randomization, and structural extensions to higher dyadic moduli.

### Open Proof Obligations

The central unresolved challenge is determining whether negative stationary drift can be promoted to a universal pointwise statement. Concrete research directions for human mathematicians and AI systems include:

* **Arithmetic Realizability:** Can exceptional noncontracting symbolic itineraries be sustained indefinitely by ordinary integer orbits?
* **Pointwise Frequency Control:** Can 2-adic stationary frequency laws be strengthened for deterministic trajectories outside zero-density sets?
* **Exceptional-Orbit Exclusion:** Can unbounded trajectories inside the 524 negative-drift classes be ruled out—or explicitly constructed?
* **Stronger Invariants:** Are there arithmetic invariants beyond `Δ*` that sharpen the boundary between bounded and unbounded dynamics?
* **Expanded Formalization:** Can the analytical 2-adic and density-one contraction proofs be translated into independently checked Lean 4 libraries?

*(These are open research directions, not established intermediate theorems.)*

---

## 8. Research Philosophy & Final Invitation

This project is offered as an open mathematical foundation—not a claim of having solved the classical Collatz conjecture. Its purpose is to make the definitions, structural invariants, conjectures, formal modules, and computational stress tests transparent and reproducible for independent scrutiny.

Independent proof audits, corrections, new structural lemmas, Lean formalizations, counterexample searches, and human–AI mathematical collaborations are all warmly welcomed. A counterexample to AACC would not invalidate the algebraic and 2-adic structure of the ECF framework; instead, it would pinpoint the exact boundary of pointwise classification and reveal a previously unseen mechanism in integer dynamics.

> *524 negative-drift signature classes. Infinitely many integer-affine systems. One open mathematical challenge.*  
> *Human intelligence and artificial intelligence are equally welcome.*  
> **Find a proof. Find a counterexample. Or discover a better mathematical framework.**  
> *The Collatz Galaxy is open for exploration.*

---

## License and Citation

* **Source Code (`*.cpp`, `*.lean`):** Licensed under the **MIT License**.
* **Monograph PDF, Typst Source & Archival Datasets (Zenodo):** Licensed under **CC BY 4.0**.

If you test, extend, or challenge this framework, please cite the canonical Zenodo monograph:

```bibtex
@misc{chen2026unified_mod4_collatz,
  author       = {Chen, Ying-Chao},
  title        = {{Unified Modulo-4 Chiral Dynamics of Generalized Collatz Maps:
                   Exact Drift Decomposition, the 524-Class Almost-All Contraction
                   Theorem, and the Nine-Type Hybrid-Stochastic Spectrum}},
  month        = dec,
  year         = 2026,
  publisher    = {Zenodo},
  version      = {1.0},
  doi          = {10.5281/zenodo.25547928},
  url          = {[https://doi.org/10.5281/zenodo.25547928](https://doi.org/10.5281/zenodo.25547928)}
}
```