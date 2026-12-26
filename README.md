# Unified Modulo-4 Chiral Dynamics of Generalized Collatz Maps & The AACC Verification Suite

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25547928.svg)](https://doi.org/10.5281/zenodo.25547928)
[![Lean 4](https://img.shields.io/badge/Lean_4-v4.37.1_(22_Zero--Sorry_Lemmas)-blue)](#5-formal-verification-lean-4--22-zero-sorry-lemmas)
[![C++17](https://img.shields.io/badge/C%2B%2B17-GMP_Arbitrary_Precision-00599C)](#6-the-crucible-fuzzer-v610--companion-suite)
[![Code License: MIT](https://img.shields.io/badge/Code_License-MIT-green.svg)](#license--citation)
[![Monograph: CC BY 4.0](https://img.shields.io/badge/Monograph-CC_BY_4.0-lightgrey.svg)](https://creativecommons.org/licenses/by/4.0/)

*Can the macroscopic drift of a broad asymmetric Collatz family be classified a priori—separating a rigid, unconditional algebraic and 2-adic skeleton from a single falsifiable pointwise conjecture?*

Official arbitrary-precision verification engine and machine-checked Lean 4 arithmetic modules accompanying the 45-page unified monograph:

> **Unified Modulo-4 Chiral Dynamics of Generalized Collatz Maps: Exact Drift Decomposition, the 524-Class Almost-All Contraction Theorem, and the Nine-Type Hybrid-Stochastic Spectrum**  
> Ying-Chao Chen, MD ([ORCID: 0009-0001-5119-7048](https://orcid.org/0009-0001-5119-7048))  
> **Canonical Preprint & Complete Evidence Package (PDF + Lossless Typst Source + Python Audits + Logs):**  
> https://doi.org/10.5281/zenodo.25547928 *(supersedes `20549111`, `21975712`, and `21996041`)*

![Collatz Galaxy 8x8 Focus Phase Diagram](./collatz_galaxy_8x8_extended.png)

---

## 1. Why Modulo 4? A Natural Boundary Before Undecidability

In 1972, John Horton Conway proved that sufficiently general residue-dependent rational-affine iterations are Turing-complete and algorithmically undecidable; Kurtz and Simon (2007) subsequently showed that universal reachability in a natural generalized Collatz class is `Π₂⁰`-complete.

This framework does not dispute those undecidability theorems. Instead, it isolates the **exact maximal integer-affine boundary (`k = 2`, modulo 4)** that preserves pure integer arithmetic and uniform parity-driven halving (`x ↦ x / 2` for all even `x`):

* **Too coarse (`k = 1`, mod 2):** Merges deep sinks (`4n`, `≥ 2` halvings) with the unique shallow exit (`4n + 2`, `1` halving).
* **Natural sweet spot (`k = 2`, mod 4):** Every odd return passes exclusively through `S₂ = {4n + 2}`, and a single halving reaches *both* odd doors (`4k + 1` and `4k + 3`), guaranteeing global connectivity and uniform odd-branch equipartition.
* **Too fine (`k ≥ 3`, mod 8+):** Splits `4n + 2` into isolated one-way gates (`8n + 2 → {1, 5}`, `8n + 6 → {3, 7}`), allowing rules with negative uniform-average drift to trap orbits on disconnected positive-drift residue islands.

---

## 2. The Mod-4 Extended Collatz Function (`ECF`) & Backward Compatibility

The **Mod-4 Extended Collatz Function**, `ECF(N₁x + p₁, N₂x + p₂)`, is defined on the full integer ring `ℤ` by `T(0) = 0` and, for `x ≠ 0`:

* `T(x) = x / 2` — if `x ≡ 0 (mod 2)`
* `T(x) = N₁x + p₁` — if `x ≡ 1 (mod 4)`
* `T(x) = N₂x + p₂` — if `x ≡ 3 (mod 4)`

where `N₁, N₂, p₁, p₂` are any odd integers (using standard Euclidean `mod 4 ∈ {0, 1, 2, 3}` for all `x ∈ ℤ`).

**Seamless Backward Compatibility:**
* **Classic `3x+1` (Earth / USB 1.0):** `N₁ = N₂ = 3, p₁ = p₂ = 1`.
* **Symmetric `Nx+p` (Solar System / USB 2.0):** `N₁ = N₂ = N, p₁ = p₂ = p`.
* **Asymmetric Mod-4 `ECF` (Galaxy / USB 3.0):** Four independent odd parameters exposing **Chiral Non-Commutativity** (`ECF(A, B) ≠ ECF(B, A)`) and quantized routing phase transitions.

---

## 3. Core Discriminant (`Δ*`), 524 Negative-Drift Classes & The AACC Conjecture

With routing signatures `Cᵢ = (Nᵢ + pᵢ) mod 4 ∈ {0, 2}`, an intrinsic `+2 (mod 4)` chiral phase shift on `4k + 3` quantizes the 2-adic stationary even-to-odd ratio onto three exact integers:

> **`ρ(C₁, C₂) = 2 + (C₂ − C₁) / 2 ∈ {1, 2, 3}`**

* **Regime I — Chiral Repulsion (`ρ = 1`):** `(C₁, C₂) = (2, 0)`
* **Regime II — Symmetric Split (`ρ = 2`):** `(C₁, C₂) ∈ {(0, 0), (2, 2)}`
* **Regime III — Chiral Capture (`ρ = 3`):** `(C₁, C₂) = (0, 2)`

Combining `ρ` with expansion yields the **Topological Drift Discriminant**:

> **`Δ* = ½ log₂|N₁N₂| − ρ(C₁, C₂) ≠ 0`**

* **Odd-Product Parity Barrier (`Δ* ≠ 0`):** Because `|N₁N₂|` is odd while `4^ρ ∈ {4, 16, 64}` is even, neutral drift is mathematically impossible.
* **Exact 524 Negative-Drift Classes:** `Δ* < 0 ⟺ |N₁N₂| < 4^ρ` (i.e., `|N₁N₂| ≤ 3, 15, 63` in Regimes I, II, III respectively, giving the global ceiling `|N₁N₂| ≤ 63`), isolating exactly **524 signed multiplier–residue signature classes** globally (`131` per sign quadrant: `3` in Regime I, `36` in Regime II, `92` in Regime III), each spanning an infinite shift lattice `(p₁ + 4u, p₂ + 4v)`.
* **Chiral Fate Reversals:**
  * `ECF(3x − 1, 3x + 1)` (`ρ = 1, Δ* ≈ +0.585`, **Rocket Wall**) vs. `ECF(3x + 1, 3x − 1)` (`ρ = 3, Δ* ≈ −1.415`, **Black Hole Wall**), bracketing classic `3x + 1` (`ρ = 2, Δ* ≈ −0.415`) at their exact arithmetic mean.
  * `ECF(7x + 1, 9x + 1)` (`ρ = 3, Δ* ≈ −0.01136`, **Sharpest Cliff Edge**) vs. `ECF(9x + 1, 7x + 1)` (`ρ = 1, Δ* ≈ +1.989`, **Unconditional Rocket**).

### Unconditional Contraction vs. Pointwise Target (The AACC Conjecture)

Part II of the monograph proves unconditionally that for every system in all 524 negative-drift classes, the contracting set has **natural density `1` on `ℤ`**. What remains open—the explicit target of the **Absolute Asymptotic Convergence Condition (AACC) Conjecture**—is the pointwise guarantee for every individual integer seed:

```text
┌──────────────────────────────────────────────────────────┐
│   Δ* < 0   ⟹   ∀ x₀ ∈ ℤ,   sup_{n ≥ 0} |Tⁿ(x₀)| < ∞     │
└──────────────────────────────────────────────────────────┘
```

*(Under a deterministic map on `ℤ`, boundedness is equivalent to every orbit entering a finite cycle, including the fixed point `0`. Note that deciding the sign of `Δ*` requires only a constant-time `O(1)` algebraic check in the unit-cost model—with no trajectory simulation or logarithm evaluation; for arbitrary-length inputs, bit complexity depends on input length. Only if the AACC Conjecture is proved would this `Δ* < 0` check certify universal boundedness across all 524 classes.)*

---

## 4. The AACC Black Swan Challenge

Human intelligence and artificial intelligence are equally welcome: verify it, sharpen it, or break it.

* **Primary Target (Refuting AACC):** Exhibit **one** rigorously certified **unbounded** integer orbit (equivalently, an orbit that is **not eventually periodic**, never entering any finite cycle) inside any of the **524 negative-drift signature classes** (`Δ* < 0`).
* **Stronger Target (Refuting 2-adic Stationary-Frequency Realization):** Analytically construct an infinite zero-avoiding trajectory—**not eventually periodic**, in any `Δ* ≠ 0` class—whose empirical odd-branch or halving frequencies fail to converge to the 2-adic stationary law.
  * *Logical Distinction:* Finite cycles (and orbits that eventually enter them) trivially exhibit persistent frequency bias without refuting either target. Likewise, refuting the stronger stationary-frequency conjecture does not by itself refute AACC: by definition, refuting AACC requires an **unbounded** orbit inside a `Δ* < 0` class.
* **Current Empirical Status:** Finite-horizon arbitrary-precision sweeps across all `131 / 131` first-quadrant negative-drift classes (`3,004`- and `12,004`-digit seeds), `100,001`-digit mixed-sign trajectories, `2,001`-bit 2-adic adversarial "pseudo-black-swans" on `ECF(7x + 1, 9x + 1)`, and Mersenne seeds up to `2^(10⁷) − 1` remain consistent with AACC without exception.
* **Found a Candidate Counterexample?** Open a GitHub Issue specifying `(N₁, N₂, p₁, p₂)`, exact seed `x₀`, step horizon, and the SHA-256 cryptographic outcome record emitted by `AACC_Crucible_v6.10.cpp`.

---

## 5. Formal Verification (Lean 4 — 22 Zero-`sorry` Lemmas)

All 22 modular and finite-arithmetic lemmas across Parts I and II compile with **zero errors, zero warnings, and zero `sorry` placeholders** on **Lean 4 `v4.37.1` (Stable)**:

| Module | Lemmas | Scope | Dependencies | Verification Command |
| :--- | :---: | :--- | :--- | :--- |
| `ACT_Classic3x1.lean` | 14 | Part I (`3x+1` mod-4 boundary flow, Mersenne block exits, scaling identities) | `Init` only (zero external deps) | `lean ACT_Classic3x1.lean` |
| `ACT_Conservation.lean` | 8 | Part II (chiral `+2 mod 4` shift, `ρ ∈ {1, 2, 3}` quantization, `Δ* ≠ 0`, &#124;N₁N₂&#124; ≤ 63) | Mathlib (`Ring`, `NormNum`) + core `omega` | `lake env lean ACT_Conservation.lean` |

* **Zero-Install Web Verification:** Paste either `.lean` file directly into [Lean Web (`live.lean-lang.org`)](https://live.lean-lang.org/) under `Stable Release (v4.37.1)`.
* **Note:** Lean 4 mechanically certifies these 22 finite arithmetic lemmas directly in the Lean kernel (without `native_decide` or custom axioms); analytic 2-adic Haar measures, natural-density contraction, and stochastic Foster–Lyapunov proofs remain conventional mathematical proofs in the Zenodo monograph.

---

## 6. The Crucible Fuzzer (`v6.10`) & Companion Suite

The standalone C++17 / GMP engine in this repository is lightweight enough to compile and run directly on a **mid-range smartphone** (e.g., Termux / Cxxdroid) as well as Linux/macOS/WSL desktops:

* **`AACC_Crucible_v6.10.cpp` (in this repository, archival build `v6.10-TH`):**
  * **Tri-State Cryptographic Outcome Records:** Seals every finite-horizon run with embedded SHA-256 digests: `[C]` Canonical Cycle Certificates, `[Z]` Terminal Zero-Absorption Witnesses, and `[U]` Finite-Horizon Unresolved Records.
  * **`O(1)` Memory Anatomy Trace:** Floyd's tortoise-and-hare cycle extraction capable of capturing macroscopic cycles (`λ > 390,000`) without RAM exhaustion, plus crash-safe checkpoint/resume.
  * **Full 4,096-Cell Matrix Scanner:** Algebraically maps the `64 × 64` first-quadrant grid and audits all 131 negative-drift classes.
* **Additional Companion Scripts (archived on [Zenodo `10.5281/zenodo.25547928`](https://doi.org/10.5281/zenodo.25547928)):**
  * `Collatzology_Suite.cpp` (`v7.2-TH`) — Nine-type hybrid/DCT spectrum simulator, Péclet transition metrics, and cycle hunter.
  * `verify_100digit_bounds.py`, `ha_adm_experiment.py`, `ha_adm_adversary.py` — 100-digit `mpmath` audit and 2,001-bit 2-adic pseudo-black-swan stress tests with full execution logs.

### Compilation & Usage

```bash
# Install GMP (Ubuntu / Debian)
sudo apt-get install libgmp-dev

# macOS (Homebrew)
brew install gmp

# Compile the Black Swan Crucible Fuzzer (desktop or mid-range smartphone)
clang++ -O3 -std=c++17 -pthread AACC_Crucible_v6.10.cpp -lgmpxx -lgmp -o aacc_v6
./aacc_v6
```

---

## 7. Monograph Architecture & Archival Scope (For Researchers & AI Auditing Systems)

This repository hosts the core executable C++17/GMP verification engine (`AACC_Crucible_v6.10.cpp`) and both zero-`sorry` Lean 4 formalization modules (`ACT_Classic3x1.lean`, `ACT_Conservation.lean`). The canonical 45-page monograph PDF, lossless Typst source archive, companion `Collatzology_Suite.cpp`, Python audit scripts, and MD5/SHA-256 telemetry logs are permanently archived on **Zenodo**:

* **Zenodo Record (DOI):** [`10.5281/zenodo.25547928`](https://doi.org/10.5281/zenodo.25547928)
* **Three-Part Unified Architecture:**
  * **Part I — Single-Star Microscopic Geometry (`3x+1` & `Nx+p`):** Seed-independent `O((ln m)/m)` harmonic-number offset bound, exact mod-4 boundary flow identity `N(S₂) = m + δ₂`, conditional Mersenne scaling limit `Λ = ln 12 / ln 4` (audited to 100 digits), and a `12.2556%` Jensen tightening of the Sinisalo Diophantine cycle window.
  * **Part II — Deterministic Mod-4 Chiral Dynamics (`ECF` on `ℤ`):** Exact drift discriminant `Δ* ≠ 0`, the **524-Class Almost-All Contraction Theorem** (generalizing Korec's contraction theorem symmetrically across all 524 negative-drift classes on `ℤ`), and the pointwise **AACC Conjecture**.
  * **Part III — Nine-Type Hybrid-Stochastic Spectrum & `ECF` Tower:** Full nine-type spectrum `ρ ∈ {1.0, 1.5, 2.0, 2.5, 3.0}`, parabolic valuation-variance law `Var(ν₂) = (ρ − 1)(4 − ρ)`, Péclet evaporation metrics, and unconditional pointwise Foster–Lyapunov recurrence under uniform 2-adic offset randomization.
* **Strict Scope Boundary:** Unconditional finite-arithmetic, 2-adic statistical, and natural-density-1 contraction theorems are strictly separated from pointwise open conjectures (the AACC Conjecture).

---

## License & Citation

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
