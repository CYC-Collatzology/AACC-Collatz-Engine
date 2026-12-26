# Unified Modulo-4 Chiral Dynamics of Generalized Collatz Maps & the AACC Verification Suite

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25547928.svg)](https://doi.org/10.5281/zenodo.25547928)
[![Lean 4](https://img.shields.io/badge/Lean_4-v4.37.1_(22_Zero--Sorry_Lemmas)-blue)](#5-formal-verification-in-lean-4)
[![C++17](https://img.shields.io/badge/C%2B%2B17-GMP_Arbitrary_Precision-00599C)](#6-the-crucible-fuzzer-and-pocket-deployment)
[![Code License: MIT](https://img.shields.io/badge/Code_License-MIT-green.svg)](#license-and-citation)
[![Monograph: CC BY 4.0](https://img.shields.io/badge/Monograph-CC_BY_4.0-lightgrey.svg)](https://creativecommons.org/licenses/by/4.0/)

*Can you tell whether a generalized Collatz system pulls orbits downward or blasts them upward—before running a single step? And could that structural test eventually settle boundedness for every integer seed?*

For decades, the classic `3x + 1` problem and its symmetric cousins (`Nx + p`) have been studied largely as isolated, stubborn puzzles. This project takes a step back and looks at the wider sky: **Arithmetic Chiral Topodynamics (ACT)** places `3x + 1` inside a modulo-4 asymmetric family, separating a clean, unconditional algebraic skeleton from the single open pointwise conjecture that remains.

This repository hosts the standalone C++17/GMP verification engine (`AACC_Crucible_v6.10.cpp`) and both machine-checked Lean 4 modules (`ACT_Classic3x1.lean`, `ACT_Conservation.lean`) accompanying the 45-page monograph:

> **Unified Modulo-4 Chiral Dynamics of Generalized Collatz Maps: Exact Drift Decomposition, the 524-Class Almost-All Contraction Theorem, and the Nine-Type Hybrid-Stochastic Spectrum**  
> Ying-Chao Chen, MD ([ORCID: 0009-0001-5119-7048](https://orcid.org/0009-0001-5119-7048))  
> **Canonical Preprint & Complete Archive (PDF + Lossless Typst Source + Companion Scripts + Audited Logs):**  
> https://doi.org/10.5281/zenodo.25547928 *(supersedes `20549111`, `21975712`, and `21996041`)*

One line matters above all others: **negative statistical drift is not, by itself, a proof of universal boundedness.** Everything here is built to make that gap crystal clear—and to invite both humans and AI to prove it, sharpen it, or break it.

---

## 1. Why Modulo 4? Finding the Sweet Spot Inside Conway's Landscape

In 1972, John Horton Conway proved a landmark result: once you allow general residue-dependent rational-affine rules, generalized Collatz maps become Turing-complete and algorithmically undecidable (and Kurtz & Simon later showed universal reachability in a natural class is `Π₂⁰`-complete).

We don't challenge Conway's theorem. Instead, we stay strictly inside the pure integer-affine rules of classical Collatz—no fractions, and every even integer is always halved (`x ↦ x / 2`)—and ask a simple question: **what is the smallest modulus where the hidden traffic geometry actually comes into focus?**

* **Modulo 2 is too blurry.** It separates even from odd, but lumps two completely different kinds of even numbers together: **shallow evens (`4k + 2`)**, which bounce back to an odd number in one halving, and **deep evens (`4k`)**, which sink through at least two halvings.
* **Modulo 4 is the natural sweet spot.** It is the smallest dyadic lens that separates shallow exits (`S₂ = {4k + 2}`) from deep sinks (`4k`), while splitting odd numbers into two distinct branches, `S₁ = {4k + 1}` and `S₃ = {4k + 3}`. Every nonzero odd return has to pass through the single gateway `4k + 2`, whose halving feeds *both* odd branches—making the 2-adic routing remarkably clean and tractable.
* **Modulo 8 and beyond start splintering the road.** Once you move to `mod 8`, that shared exit `4k + 2` fractures into separate one-way doors (`8k + 2 → {1, 5}` and `8k + 6 → {3, 7}`), allowing rules with negative average drift to trap orbits on disconnected residue islands.

Modulo 4 sits right at the cleanest vantage point for seeing how local arithmetic routing drives global drift.

---

## 2. The Extended Collatz Function (`ECF`) & USB Backward Compatibility

Pick any four odd integers `N₁, N₂, p₁, p₂`. The **Modulo-4 Extended Collatz Function**, written `ECF(N₁x + p₁, N₂x + p₂)`, acts on all integers `ℤ` by `T(0) = 0` and, for `x ≠ 0`:

* `T(x) = x / 2` — when `x ≡ 0 (mod 2)`
* `T(x) = N₁x + p₁` — when `x ≡ 1 (mod 4)`
* `T(x) = N₂x + p₂` — when `x ≡ 3 (mod 4)`

*(All congruences use standard Euclidean residues `mod 4 ∈ {0, 1, 2, 3}`, including for negative integers.)*

To make sure this doesn't look like an unrelated toy invention, ECF is built with strict **"USB" backward compatibility**, zooming out smoothly across three cosmic scales:

* **USB 1.0 (Earth — Classic `3x + 1`):** Set `N₁ = N₂ = 3` and `p₁ = p₂ = 1`. The two odd branches merge right back into the classic Collatz map.
* **USB 2.0 (Solar System — Symmetric `Nx + p`):** Set `N₁ = N₂ = N` and `p₁ = p₂ = p`, recovering every standard symmetric Collatz-type system (`3x − 1`, `5x ± 1`, `7x ± 1`, and beyond).
* **USB 3.0 (Galaxy — Asymmetric `ECF`):** Let the two odd branches carry independent rules. Suddenly, order matters: swapping the two rules gives a genuinely different dynamical system (`ECF(A, B) ≠ ECF(B, A)`), unlocking **arithmetic chirality** and sharp drift transitions that single-rule maps completely hide.

---

## 3. The Deterministic Sandwich, `Δ*`, and the 524-Class Galaxy

### The Deterministic Sandwich

Look at `3x + 1` and `3x − 1` on their own, and they feel mysterious. Pair them together across the two modulo-4 odd branches, and something startling snaps into place—classic `3x + 1` turns out to be sandwiched dead-center between two 100% deterministic extremes:

* **The Rocket Wall (`ECF(3x − 1, 3x + 1)`):** Both odd branches route straight into the shallow exit `4k + 2` (only one halving). Every odd iterate with `|x| > 1` strictly grows (`|(3x ± 1) / 2| > |x|`), forcing unconditional divergence for every orbit outside the fixed points `±1`.
* **The Black Hole Wall (`ECF(3x + 1, 3x − 1)`):** Simply swap the two branches. Now both odd branches drop into the deep sink `4k` (at least two halvings). Every odd iterate with `|x| > 1` strictly shrinks (`|(3x ± 1) / 4| < |x|`), forcing unconditional collapse into small cycles.

No statistics needed—just pure integer routing. And classic `3x + 1` sits at the exact arithmetic midpoint of those two chiral walls.

### The `b² − 4ac` of Generalized Collatz: `Δ*`

To capture that behavior across the entire galaxy, check each branch's modulo-4 routing signature `Cᵢ = (Nᵢ + pᵢ) mod 4 ∈ {0, 2}`. Because the `4k + 3` branch carries an intrinsic `+2 (mod 4)` chiral phase shift, the stationary even-to-odd halving ratio in the 2-adic Haar model quantizes to just three exact integers:

```text
ρ(C₁, C₂) = 2 + (C₂ − C₁) / 2   ∈ {1, 2, 3}
```

| Regime | Routing Signatures `(C₁, C₂)` | Stationary Halvings `ρ` |
| :--- | :---: | :---: |
| **Regime I — Chiral Repulsion** | `(2, 0)` | `1` |
| **Regime II — Symmetric Split** | `(0, 0)` or `(2, 2)` | `2` |
| **Regime III — Chiral Capture** | `(0, 2)` | `3` |

Now pit multiplicative growth (`½ log₂|N₁N₂|`) against stationary halving (`ρ`), and you get the **Topological Drift Discriminant**:

```text
Δ* = ½ log₂|N₁N₂| − ρ(C₁, C₂)
```

Think of `Δ*` like the `b² − 4ac` discriminant from high school algebra—except here it classifies the system's macroscopic statistical drift before you run a single step:

* **Zero Drift Is Impossible (`Δ* ≠ 0`):** Hitting `Δ* = 0` would require `|N₁N₂| = 4^ρ ∈ {4, 16, 64}`. Since `N₁` and `N₂` are odd, their product is always odd, so no ECF system ever sits on the knife-edge of zero.
* **Exactly 524 Negative-Drift Classes:** Negative drift obeys the clean algebraic rule `Δ* < 0 ⟺ |N₁N₂| < 4^ρ`. That caps `|N₁N₂|` at `3`, `15`, and `63` in Regimes I, II, and III respectively (with global ceiling `|N₁N₂| ≤ 63`). Out of the entire infinite parameter space, this isolates **exactly 524 signed multiplier–residue signature classes** (`131` per sign quadrant: `3` in Regime I, `36` in Regime II, `92` in Regime III), each covering an infinite lattice of offsets `(p₁ + 4u, p₂ + 4v)`.
* **The 7–9 Cliff Edge:** The sharpest edge in the whole negative-drift universe is `ECF(7x + 1, 9x + 1)`. Sitting in Regime III (`ρ = 3`), its product `63` falls just shy of `64`, leaving a razor-thin negative drift of `Δ* = ½ log₂(63) − 3 ≈ −0.011360`. Swap the two branches to `ECF(9x + 1, 7x + 1)`, and `ρ` drops to `1`—shooting `Δ*` all the way up to `+1.989`. Same multipliers, same offsets, opposite worlds.
* **Instant Classification (No Trajectory Needed):** Because `Δ* < 0 ⟺ |N₁N₂| < 4^ρ` with `ρ ∈ {1, 2, 3}`, checking the sign of `Δ*` takes only a constant number of arithmetic operations (`O(1)` in the unit-cost model—no orbit simulation and no logarithms required; for arbitrary-length inputs, bit complexity naturally depends on input length). Remember the boundary: this classifies the **statistical drift regime** unconditionally; turning it into a universal orbitwise boundedness test depends on the open conjecture below.

### Visual Map: The Collatz Galaxy Phase Diagram

Now that the pieces are on the table, here is what a small slice of the galaxy actually looks like:

![Collatz Galaxy 8x8 Focus Phase Diagram](./collatz_galaxy_8x8_extended.png)

*Figure 1 — An `8 × 8` focus window (`3x ± 1` through `9x ± 1`) inside the infinite Mod-4 Collatz Galaxy `Δ*` phase diagram (first multiplier-sign quadrant).*

* **How to read it:** Rows pick the `S₁` rule (`x ≡ 1 mod 4`); columns pick the `S₃` rule (`x ≡ 3 mod 4`).
* **Blue vs. Pink:** Each cell shows its exact `Δ*`—**blue (`ND`, `Δ* < 0`)** for negative drift and **pink (`PD`, `Δ* > 0`)** for positive drift.
* **Infinite Lattice (`⋯` / `⋮`):** The grid extends endlessly in every direction across all four sign quadrants, containing exactly `524` negative-drift signature classes worldwide.
* **Landmarks:** Gold marks classic `3x + 1` (`−0.415`), framed immediately by its chiral Black Hole (`BH`, `−1.415`) and Rocket (`ROCKET`, `+0.585`) walls. Further out, teal (`CLIFF`) marks the sharpest negative-drift edge `(7x + 1, 9x + 1)` at `−0.011`, contrasted against its dashed red swapped twin (`SWAP`) `(9x + 1, 7x + 1)` at `+1.989`.

---

## 4. The AACC Conjecture & the Black Swan Challenge

In Part II of the monograph, we present an analytical proof of the **524-Class Almost-All Contraction Theorem**: for every system in all 524 negative-drift classes, the set of contracting integers has **natural density `1` on `ℤ`** (extending Korec's contraction framework symmetrically across `ℤ`). The full proof is in the Zenodo preprint for independent scrutiny.

What remains open is the leap from *almost all* integers to *every single integer*—the **Absolute Asymptotic Convergence Condition (AACC) Conjecture**:

```text
Δ* < 0   ⟹   ∀ x₀ ∈ ℤ,   sup_{n ≥ 0} |Tⁿ(x₀)| < ∞
```

For a deterministic map on `ℤ`, a forward orbit is bounded if and only if it is **eventually periodic** (landing in a finite cycle, including `0`). AACC is an explicit, falsifiable **open conjecture**—not a proved theorem.

### The Black Swan Challenge

Human mathematicians, hackers, independent researchers, and AI systems are all equally invited: **verify it, sharpen it, or break it.**

* **Primary Target (Refute AACC):** Find **one** admissible ECF system with `Δ* < 0` and **one** integer seed `x₀` whose forward orbit can be rigorously proved **unbounded** (equivalently, **not eventually periodic**). One certified Black Swan is enough to falsify AACC.
* **Stronger Target (Refute 2-adic Stationary-Frequency Realization):** Analytically construct an infinite zero-avoiding orbit—**not eventually periodic**, in any `Δ* ≠ 0` class—whose empirical branch or halving frequencies never settle to the predicted 2-adic stationary law. *(Note: Finite cycles—and orbits entering them—trivially have biased frequencies without refuting either target. Likewise, breaking the stronger frequency conjecture inside a `Δ* > 0` system does not refute AACC, which specifically requires an unbounded orbit in a `Δ* < 0` class.)*

**What does *not* count as a Black Swan?** Finite computation can uncover great leads, but proving divergence requires math. A trajectory that hasn't closed after millions of steps, a 100,000-digit seed, a wild transient peak, or a `[U]` unresolved log from our engine is *not* a counterexample on its own.

**Where the sweep stands today:** Across all `131 / 131` first-quadrant negative-drift classes (`3,004`- and `12,004`-digit seeds), `100,001`-digit mixed-sign trajectories, `2,001`-bit 2-adic adversarial "pseudo-black-swans" aimed straight at the `ECF(7x + 1, 9x + 1)` cliff edge, and Mersenne seeds up to `2^(10⁷) − 1`, every finite-horizon run so far remains consistent with AACC. *(Spotted a suspicious candidate? Open a GitHub Issue with `(N₁, N₂, p₁, p₂)`, exact `x₀`, step horizon, and the SHA-256 record from `AACC_Crucible_v6.10.cpp`.)*

---

## 5. Formal Verification in Lean 4

Two Lean 4 modules in this repository mechanically verify **22 finite modular and integer arithmetic lemmas** from Parts I and II. Both compile cleanly on **Lean 4 `v4.37.1` (Stable)** with zero errors, zero warnings, and zero `sorry` placeholders—checked directly inside the Lean kernel (with no `native_decide` and no custom axioms):

| Module | Lemmas | Scope | Dependencies | Command |
| :--- | :---: | :--- | :--- | :--- |
| `ACT_Classic3x1.lean` | 14 | Part I (`3x+1` mod-4 boundary flow, Mersenne block exits, scaling identities) | `Init` only (zero external deps) | `lean ACT_Classic3x1.lean` |
| `ACT_Conservation.lean` | 8 | Part II (chiral `+2 mod 4` shift, `ρ ∈ {1, 2, 3}` quantization, `Δ* ≠ 0`, &#124;N₁N₂&#124; ≤ 63) | Mathlib (`Ring`, `NormNum`) + core `omega` | `lake env lean ACT_Conservation.lean` |

Want to check them in 10 seconds without installing anything? Paste either file straight into the [Lean Web Playground (`live.lean-lang.org`)](https://live.lean-lang.org/) under `Stable Release (v4.37.1)`.

**Clear Formalization Boundary:** These files certify the 22 finite arithmetic lemmas above. They do **not** formalize the open AACC Conjecture, the analytical 2-adic measure and density-1 contraction arguments, or the stochastic Foster–Lyapunov proofs in Part III—all of which live in the Zenodo monograph for conventional mathematical audit and future formalization.

---

## 6. The Crucible Fuzzer and Pocket Deployment

Included right here is **`AACC_Crucible_v6.10.cpp`** (archival build `v6.10-TH`), a standalone arbitrary-precision C++17/GMP engine built to stress-test ECF systems and generate auditable logs:

* **Tri-State Cryptographic Outcome Records:** Every finite-horizon run ends with a clear status—`[C]` Canonical Cycle Certificate, `[Z]` Terminal Zero-Absorption Witness, or `[U]` Finite-Horizon Unresolved Record—sealed with embedded SHA-256 digests for tamper-evident reproducibility.
* **Memory-Efficient Cycle Hunting:** Uses Floyd's tortoise-and-hare algorithm with crash-safe checkpoint/resume to capture massive cycles (`λ > 390,000`) without saving trajectory histories. The number of stored states stays constant regardless of step count (while individual arbitrary-precision integers still use memory proportional to their digit length).
* **4,096-Cell Phase Scanner & Offset Diagnostics:** Sweeps the full `64 × 64` first-quadrant grid (`131` negative-drift classes) and logs empirical drift alongside affine-offset decay in real time.

### Desktop Compilation (Linux / macOS / WSL)

```bash
# Install GMP (Ubuntu / Debian)
sudo apt-get install libgmp-dev

# macOS (Homebrew)
brew install gmp

# Compile with maximum optimization
clang++ -O3 -std=c++17 -pthread AACC_Crucible_v6.10.cpp -lgmpxx -lgmp -o aacc_v6

# Launch the interactive engine
./aacc_v6
```

### No Supercomputer Required: The Pocket Fuzzer

Collatz stress-testing is often treated like an exclusive game for server clusters and heavy Linux workstations. Because `AACC_Crucible_v6.10.cpp` keeps only a fixed handful of GMP states in memory rather than caching full trajectories, you don't need a research grant—or even a laptop—to hunt for anomalies. It runs smoothly on a standard mid-range smartphone (such as a Google Pixel) and handles multi-million-step sweeps on 10,000-digit seeds without choking your RAM.

**Three-step mobile run (Android):**
1. Install a mobile C++ IDE with built-in GMP support (e.g., **Cxxdroid**, or **Termux** with `clang` and `libgmp`).
2. Paste `AACC_Crucible_v6.10.cpp` into the editor.
3. Hit **Run**—the interactive menu launches right in your pocket.

*(Companion tools—including `Collatzology_Suite.cpp` (`v7.2-TH`), `verify_100digit_bounds.py`, `ha_adm_experiment.py`, `ha_adm_adversary.py`, and full audited execution logs—are permanently archived on [Zenodo `10.5281/zenodo.25547928`](https://doi.org/10.5281/zenodo.25547928).)*

---

## 7. Inside the 45-Page Monograph & Open Proof Obligations

For researchers and AI auditing systems looking for the full mathematical map, the canonical Zenodo monograph (`10.5281/zenodo.25547928`) unfolds in three parts:

* **Part I — Single-Star Microscopic Geometry (`3x + 1` & Symmetric `Nx + p`):** Exact multiplicative drift decomposition, seed-independent `O((ln m)/m)` harmonic-number offset bounds, the mod-4 boundary flow identity `N(S₂) = m + δ₂`, Mersenne-tail block dynamics, conditional two-phase scaling limit `Λ = ln 12 / ln 4` (audited to 100 digits), and a `12.2556%` Jensen tightening of the Sinisalo Diophantine cycle window.
* **Part II — Deterministic Modulo-4 Chiral Dynamics (`ECF` on `ℤ`):** Arithmetic chirality, quantized stationary regimes `ρ ∈ {1, 2, 3}`, the exact 524-class negative-drift classification, 2-adic cylinder constructions, the 524-Class Almost-All Contraction Theorem, the pointwise AACC Conjecture, and arbitrary-precision falsification experiments.
* **Part III — Nine-Type Hybrid-Stochastic Spectrum & Higher Moduli:** Nine hybrid-stochastic routing types spanning half-integer regimes `ρ ∈ {1.0, 1.5, 2.0, 2.5, 3.0}`, weighted stationary-distribution superposition, the parabolic valuation-variance law `Var(ν₂) = (ρ − 1)(4 − ρ)`, Péclet evaporation diagnostics, unconditional pointwise Foster–Lyapunov recurrence under uniform 2-adic offset randomization, and structural extensions to higher moduli.

### Open Proof Obligations

Closing the gap between statistical negative drift and universal pointwise boundedness remains wide open. Concrete avenues for future human or AI breakthroughs include:

* **Arithmetic Realizability:** Can noncontracting symbolic itineraries actually be sustained forever by ordinary integer orbits?
* **Pointwise Frequency Control:** Can 2-adic stationary frequency laws be tightened beyond density-one sets for deterministic trajectories?
* **Exceptional-Orbit Exclusion:** Can unbounded orbits inside the 524 negative-drift classes be ruled out—or explicitly constructed?
* **Sharper Invariants & Formalization:** Are there stronger arithmetic invariants beyond `Δ*`, and can the analytical 2-adic and density-one arguments be formalized in Lean 4?

*(These are open research directions, not established intermediate theorems.)*

---

## 8. Research Philosophy & Final Invitation

This project is offered as an open mathematical foundation, not a claim of having solved the Collatz conjecture. Proof audits, sharp criticisms, new structural lemmas, Lean formalizations, counterexample hunts, and human–AI collaborations are all warmly welcome. Even a counterexample to AACC wouldn't erase the algebraic and 2-adic structure here—it would expose the exact boundary of pointwise predictability and uncover something genuinely new in integer dynamics.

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
