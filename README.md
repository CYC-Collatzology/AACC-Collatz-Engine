# Signature Classification and Drift Bounds in Extended Collatz Mappings

**License:** MIT | **Core Architecture:** C++17 (Arbitrary-Precision GMP, O(1) Memory, SHA-256 Cryptographic Sealing) | **Formal Verification:** Lean 4 (`Zero Sorries`)  
**Preprint:** [![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.21996041.svg)](https://doi.org/10.5281/zenodo.21996041)

*Can the macroscopic drift of a broad asymmetric Collatz family be classified a priori—separating a rigid, unconditional algebraic skeleton from a single falsifiable dynamical conjecture?*

To address this, we introduce **Arithmetic Chiral Topodynamics (ACT)**—a deterministic analytical and computational framework for the **Extended Collatz Function (ECF)**.

For decades, the classical `3x+1` problem and generalized `Nx+p` mappings have been studied primarily as single-rule iterations. By extending single-rule Collatz maps to a modulo-4 branch-asymmetric architecture, ACT separates exact modular routing and asymptotic offset decay from the unresolved orbitwise frequency-realization problem.

This repository hosts the preprint, the Lean 4 formalization module (`ACT_Conservation.lean`), and the arbitrary-precision C++17 engine (`AACC_Crucible_v6.10.cpp`). Using the Topological Drift Discriminant (**Δ<sup>∗</sup>**) and machine-checked finite arithmetic lemmas, ACT unconditionally isolates the exact **524 signed negative-drift multiplier–residue signature classes** globally out of the infinite parameter space.

Included here is the **AACC Crucible Fuzzer (v6.10)**—a hardened arbitrary-precision computational engine built to stress-test, dissect, and attempt to falsify the Extended Collatz Function (ECF) with Tri-State Cryptographic Outcome Records.  
*(Note: AACC stands for **Absolute Asymptotic Convergence Condition** / Conjecture 1—the explicit stationary-frequency realization conjecture that this engine is built to stress-test and attempt to falsify.)*

---

## 1. A Structured Two-Branch Subclass within Generalized Collatz Mappings

In 1972, John Horton Conway proved that sufficiently general residue-dependent rational-affine iterations are Turing-complete, rendering their global halting behavior algorithmically undecidable; Kurtz and Simon (2007) subsequently showed that universal reachability in a natural generalized Collatz class is Π₂⁰-complete.

The ACT framework does not dispute these undecidability theorems for rational residue-dependent classes. Instead, it isolates a tightly constrained integer-affine two-branch subclass—preserving pure integer arithmetic and uniform parity-driven halving (`x ↦ x/2` for all even `x`)—within a modulo-4 architecture. Within this subclass, an unconditional algebraic skeleton emerges, reducing the remaining asymptotic classification to a single concrete orbitwise frequency-realization question (Conjecture 1).

---

## 2. The Extended Collatz Function (ECF) & Backward Compatibility

The Extended Collatz Function is denoted as **ECF(N₁x + p₁, N₂x + p₂)** and is defined on **ℤ** by `T(0) = 0` and, for `x ≠ 0`:
* `T(x) = N₁x + p₁` (when `x ≡ 1 mod 4`)
* `T(x) = N₂x + p₂` (when `x ≡ 3 mod 4`)
* `T(x) = x / 2` (when `x ≡ 0 mod 2`)

*(Where `N₁, N₂ ∈ ℤ_odd \ {0}` and `p₁, p₂ ∈ ℤ_odd` are odd integers, and the starting seed `x₀` is any non-zero integer.)*

**Backward Compatibility ("USB" Hierarchy):**
Rather than an isolated toy map, ECF strictly embeds classical Collatz families as symmetric special cases:
* **USB 1.0 (Classic `3x+1`):** Setting `N₁ = N₂ = 3` and `p₁ = p₂ = 1` merges the modulo-4 branches back into the classical Collatz map.
* **USB 2.0 (Symmetric `Nx+p`):** Setting `N₁ = N₂ = N` and `p₁ = p₂ = p` recovers any standard symmetric Collatz-type mapping.
* **USB 3.0 (Asymmetric ECF):** Allowing `N₁ ≠ N₂` or `p₁ ≠ p₂` reveals **Chiral Non-Commutativity** (`ECF(A, B) ≠ ECF(B, A)`) and quantized routing phase transitions obscured in single-rule formulations.

---

## 3. Chiral Non-Commutativity & The Deterministic Sandwich

While symmetric baselines (like `3x+1` or `3x-1`) sit at the balanced Regime II midpoint (`ρ = 2`), pairing `3x+1` and `3x-1` across the two modulo-4 odd branches exposes two unconditional deterministic extremes:

* **The Repulsion Extreme (Regime I, `ρ = 1`):** `ECF(3x-1, 3x+1)` routes both odd branches into the single-halving gateway `4k+2`. Every odd iterate with `|x| > 1` strictly increases in magnitude (`|(3x ± 1)/2| > |x|`), forcing unconditional divergence on all orbits outside the fixed points `±1`.
* **The Capture Extreme (Regime III, `ρ = 3`):** Swapping the branches to `ECF(3x+1, 3x-1)` routes both odd branches into the multi-halving sink `4k` (`v₂ ≥ 2`). Every odd iterate with `|x| > 1` strictly decreases in magnitude (`|(3x ± 1)/4| < |x|`), guaranteeing unconditional convergence to finite cycles.

Because `ECF(A, B) ≠ ECF(B, A)`, the classical `3x+1` drift `Δ*sym(3) = log₂(3) - 2` is literally the exact arithmetic mean of these two chiral extremes (`Δ*sym(N) = [Δ*upper(N) + Δ*lower(N)] / 2`).

---

## 4. The Topological Drift Invariant (Δ<sup>∗</sup>) & The 524-Class Skeleton

Under the 2-adic Haar coarse-grained routing model, the modulo-4 routing signatures `Cᵢ = (Nᵢ + pᵢ) mod 4 ∈ {0, 2}` determine a unique stationary distribution with odd-branch equipartition (`π₁ = π₃`) and quantized even-to-odd ratio:

> **ρ(C₁, C₂) = 2 + (C₂ − C₁) / 2 ∈ {1, 2, 3}**
>
> * **Regime I — Chiral Repulsion (`ρ = 1`):** `(C₁, C₂) = (2, 0)`
> * **Regime II — Symmetric Split (`ρ = 2`):** `(C₁, C₂) ∈ {(0, 0), (2, 2)}`
> * **Regime III — Chiral Capture (`ρ = 3`):** `(C₁, C₂) = (0, 2)`

Combining this stationary ratio with the unconditional Cesàro vanishing of the affine offsets `(p₁, p₂)` along every infinite nonperiodic zero-avoiding orbit (Theorem 3) yields the **Topological Drift Discriminant (Δ<sup>∗</sup>)**:

**Δ<sup>∗</sup> = log₂√(|N₁ · N₂|) − ρ(C₁, C₂) ≠ 0**

*(By the Odd-Product Parity Barrier, `|N₁ · N₂|` is odd while `4^ρ ∈ {4, 16, 64}` is even, so Δ<sup>∗</sup> never vanishes.)*

* **Unconditional 524-Class Negative-Drift Skeleton (Δ<sup>∗</sup> < 0):** Independently of any dynamical conjecture, `Δ<sup>∗</sup> < 0` holds if and only if `|N₁ · N₂| < 4^ρ ≤ 64`, forcing `|N₁ · N₂| ≤ 63` and isolating exactly **524 signed multiplier–residue signature equivalence classes** globally (`131` per sign quadrant: `3` in Regime I, `36` in Regime II, `92` in Regime III).
* **Conditional Dynamical Trichotomy (Under Conjecture 1 / AACC):**
  * **If Δ<sup>∗</sup> < 0:** Conjecture 1 rules out persistent infinite nonperiodic zero-avoiding orbits; every integer trajectory must reach `0` or become eventually periodic (Theorem 5).
  * **If Δ<sup>∗</sup> > 0:** Every orbit either reaches `0`, enters a periodic cycle (subject to the fixed-signature Diophantine ceiling `x_min ≤ R_cycle(m₁, m₂, n)` of Proposition 3), or diverges to infinity along its odd-return subsequence.

---

## 5. Formal Verification (`Lean 4`)

Eight finite modular and integer arithmetic lemmas supporting Theorems 1, 2, 6, Lemma 1, and Corollary 1—covering the `+2 (mod 4)` chiral phase shift on `4k+3`, modulo-4 lattice translational invariance, symmetric split invariance, closed-form quantization of `ρ(C₁, C₂)`, stationary regime arithmetic, the bit-twin gateway congruence core, the odd-product parity barrier (`Δ<sup>∗</sup> ≠ 0`), and the `|P| ≤ 63` negative-drift multiplier ceiling—are formalized in **`ACT_Conservation.lean`** using Lean 4 (`ring`, `omega`, `norm_num`) with **zero `sorry` placeholders**.

*(Note: The Lean 4 module mechanically checks these eight finite arithmetic lemmas; the 2-adic Haar construction, analytical Cesàro limit, and conditional dynamical theorems remain conventional mathematical proofs.)*

---

## 6. The Crucible Fuzzer (`v6.10`): Engineering Highlights

The standalone C++17 engine (`AACC_Crucible_v6.10.cpp`) is built with GMP (`mpz_class`) to execute reproducible finite-horizon falsification tests:
* **Tri-State Cryptographic Outcome Records:** Every finite-horizon run is classified and sealed with embedded SHA-256 digests over canonical ASCII byte strings: `[C]` Canonical Cycle Certificates, `[Z]` Terminal Zero-Absorption Witnesses, and `[U]` Finite-Horizon Unresolved Records (non-closure reports, not proofs of divergence).
* **O(1) Memory Anatomy Trace:** Combines Floyd's tortoise-and-hare cycle detection with streaming gateway diagnostics to extract long cycles (including `λ > 390,000` macroscopic orbits) without RAM exhaustion.
* **Empirical Cesàro Perturbation Tracking:** Directly logs the exact normalized logarithmic offset contribution along trajectories (whose asymptotic decay to zero is proved unconditionally in Theorem 3).
* **Complete 4,096-Cell First-Quadrant Bounding Matrix Scanner:** Algebraically classifies the full `64 × 64` grid (`N₁, N₂ ∈ {1, 3, …, 63}`) and executes all `131` negative-drift classes, achieving `131 / 131` finite-horizon resolution (`[C]` or `[Z]`) across multi-thousand-digit seeds (`3,004` and `12,004` digits).

---

## 7. The AACC Challenge (The Grail Hunt)

We place **Conjecture 1 (AACC)** before the mathematical and computational communities as an explicit, falsifiable target: verify it, sharpen it, or break it.

**The Challenge:** Because bounded integer orbits under a deterministic map are necessarily eventually periodic by the pigeonhole principle, refuting the predicted classification requires either:
1. Exhibiting a certified **unbounded orbit** inside any of the **524 negative-drift signature classes** (`Δ<sup>∗</sup> < 0`), or
2. Analytically constructing an infinite zero-avoiding trajectory whose structural lock—unlike the finite Mersenne transient of Proposition 4—sustains a **persistent frequency bias** (`limsup |m₁/m − 1/2| > 0` or `limsup |n/m − ρ| > 0`) indefinitely.

So far, finite-horizon arbitrary-precision sweeps across all `131` first-quadrant negative-drift classes, `100,001`-digit mixed-sign trajectories, and Mersenne seeds up to `2^(10⁷) − 1` remain consistent with AACC without exception.  
*(If you find a candidate counterexample or an anomalous `[U]` record in a `Δ<sup>∗</sup> < 0` system, please open an issue specifying `N₁, N₂, p₁, p₂`, the exact seed `x₀`, step horizon, and SHA-256 record.)*

---

## 8. Usage & Compilation

**Requirements:** C++17 Compiler (Clang/GCC), GMP Library (`libgmp-dev`).

```bash
# Compile with maximum optimization
clang++ -O3 -std=c++17 -pthread AACC_Crucible_v6.10.cpp -lgmpxx -lgmp -o aacc_v6

# Execute the Fuzzer
./aacc_v6
