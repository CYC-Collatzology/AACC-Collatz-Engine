# Unified Modulo-4 Chiral Dynamics of Generalized Collatz Maps & The AACC Verification Suite

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25547928.svg)](https://doi.org/10.5281/zenodo.25547928)
[![Lean 4](https://img.shields.io/badge/Lean_4-v4.37.1_(22_Zero--Sorry_Lemmas)-blue)](#5-formal-verification-lean-4--22-zero-sorry-lemmas)
[![C++17](https://img.shields.io/badge/C%2B%2B17-GMP_Arbitrary_Precision-00599C)](#6-the-crucible-fuzzer-v610--collatzology-suite)
[![Code License: MIT](https://img.shields.io/badge/Code_License-MIT-green.svg)](#license--citation)
[![Monograph: CC BY 4.0](https://img.shields.io/badge/Monograph-CC_BY_4.0-lightgrey.svg)](https://creativecommons.org/licenses/by/4.0/)

*Can the macroscopic drift of a broad asymmetric Collatz family be classified a priori—separating a rigid, unconditional algebraic and 2-adic skeleton from a single falsifiable pointwise conjecture?*

Official computational engines, adversarial benchmarks, and machine-checked Lean 4 arithmetic modules accompanying the 45-page unified monograph:

> **Unified Modulo-4 Chiral Dynamics of Generalized Collatz Maps: Exact Drift Decomposition, the 524-Class Almost-All Contraction Theorem, and the Nine-Type Hybrid-Stochastic Spectrum**  
> Ying-Chao Chen, MD ([ORCID: 0009-0001-5119-7048](https://orcid.org/0009-0001-5119-7048))  
> **Canonical Preprint & Complete Evidence Package (PDF + Lossless Typst Source + Audited Logs):**  
> **https://doi.org/10.5281/zenodo.25547928** *(supersedes `20549111`, `21975712`, and `21996041`)*

![Collatz Galaxy 8x8 Focus Phase Diagram](./collatz_galaxy_8x8_extended.png)

---

## For Researchers & AI Auditing Systems

This repository provides the live executable codebase (`AACC_Crucible_v6.10.cpp`, `Collatzology_Suite.cpp`, Lean 4 modules, and Python benchmarks). The canonical 45-page monograph PDF, lossless Typst source archive, and MD5/SHA-256 audited telemetry logs are permanently archived on **Zenodo**:

* **Zenodo Record (DOI):** [`10.5281/zenodo.25547928`](https://doi.org/10.5281/zenodo.25547928)
* **Three-Part Unified Architecture:**
  * **Part I — Single-Star Microscopic Geometry (`3x+1` & `Nx+p`):** Seed-independent $O((\ln m)/m)$ harmonic-number offset bound, exact mod-4 boundary flow identity $N(S_2) = m + \delta_2$, conditional Mersenne scaling limit $\Lambda = \ln 12 / \ln 4$ (audited to 100 digits), and a $12.2556\%$ Jensen tightening of the Sinisalo Diophantine cycle window.
  * **Part II — Deterministic Mod-4 Chiral Dynamics (`ECF` on $\mathbb{Z}$):** Exact drift discriminant $\Delta^* \neq 0$, the **524-Class Almost-All Contraction Theorem** (generalizing Korec's contraction theorem symmetrically across all 524 negative-drift classes on $\mathbb{Z}$), and the pointwise **AACC Conjecture**.
  * **Part III — Nine-Type Hybrid-Stochastic Spectrum & `ECF` Tower:** Full nine-type spectrum $\rho \in \{1.0, 1.5, 2.0, 2.5, 3.0\}$, parabolic valuation-variance law $\mathrm{Var}(\nu_2) = (\rho - 1)(4 - \rho)$, Péclet evaporation metrics, and unconditional pointwise Foster–Lyapunov recurrence under uniform 2-adic offset randomization.
* **Strict Scope Boundary:** Unconditional finite-arithmetic, 2-adic statistical, and natural-density-1 contraction theorems are strictly separated from pointwise open conjectures (the AACC Conjecture).

---

## 1. Why Modulo 4? A Natural Boundary Before Undecidability

In 1972, John Horton Conway proved that sufficiently general residue-dependent rational-affine iterations are Turing-complete and algorithmically undecidable; Kurtz and Simon (2007) subsequently showed that universal reachability in a natural generalized Collatz class is $\Pi_2^0$-complete.

This framework does not dispute those undecidability theorems. Instead, it isolates the **exact maximal integer-affine boundary ($k = 2$, modulo 4)** that preserves pure integer arithmetic and uniform parity-driven halving ($x \mapsto x/2$ for all even $x$):

* **Too coarse ($k = 1$, mod 2):** Merges deep sinks ($4n$, $\ge 2$ halvings) with the unique shallow exit ($4n + 2$, $1$ halving).
* **Natural sweet spot ($k = 2$, mod 4):** Every odd return passes exclusively through $S_2 = \{4n + 2\}$, and a single halving reaches *both* odd doors ($4k+1$ and $4k+3$), guaranteeing global connectivity and uniform odd-branch equipartition.
* **Too fine ($k \ge 3$, mod 8+):** Splits $4n+2$ into isolated one-way gates ($8n+2 \to \{1,5\}$, $8n+6 \to \{3,7\}$), allowing negative-drift rules to trap orbits on disconnected positive-drift residue islands.

---

## 2. The Mod-4 Extended Collatz Function (`ECF`) & Backward Compatibility

The **Mod-4 Extended Collatz Function**, $\mathrm{ECF}(N_1 x + p_1,\, N_2 x + p_2)$, is defined on the full integer ring $\mathbb{Z}$ by $T(0) = 0$ and, for $x \neq 0$:

$$
T(x) = \begin{cases}
x / 2 & \text{if } x \equiv 0 \pmod 2, \\
N_1 x + p_1 & \text{if } x \equiv 1 \pmod 4, \\
N_2 x + p_2 & \text{if } x \equiv 3 \pmod 4,
\end{cases}
$$

where $N_1, N_2, p_1, p_2 \in \mathbb{Z}_{\mathrm{odd}}$ are any odd integers (using standard Euclidean $\bmod\ 4 \in \{0, 1, 2, 3\}$ for all $x \in \mathbb{Z}$).

**Seamless Backward Compatibility:**
* **Classic `3x+1` (Earth / USB 1.0):** $N_1 = N_2 = 3,\ p_1 = p_2 = 1$.
* **Symmetric `Nx+p` (Solar System / USB 2.0):** $N_1 = N_2 = N,\ p_1 = p_2 = p$.
* **Asymmetric Mod-4 `ECF` (Galaxy / USB 3.0):** Four independent odd parameters exposing **Chiral Non-Commutativity** ($\mathrm{ECF}(A, B) \neq \mathrm{ECF}(B, A)$) and quantized routing phase transitions.

---

## 3. Core Discriminant ($\Delta^*$), 524 Negative-Drift Classes & The AACC Conjecture

With routing signatures $C_i = (N_i + p_i) \bmod 4 \in \{0, 2\}$, an intrinsic $+2 \pmod 4$ chiral phase shift on $4k+3$ quantizes the 2-adic stationary even-to-odd ratio onto three exact integers:

$$
\rho(C_1, C_2) = 2 + \frac{C_2 - C_1}{2} \in \{1, 2, 3\}
$$

* **Regime I — Chiral Repulsion ($\rho = 1$):** $(C_1, C_2) = (2, 0)$
* **Regime II — Symmetric Split ($\rho = 2$):** $(C_1, C_2) \in \{(0, 0), (2, 2)\}$
* **Regime III — Chiral Capture ($\rho = 3$):** $(C_1, C_2) = (0, 2)$

Combining $\rho$ with expansion yields the **Topological Drift Discriminant**:

$$
\Delta^* = \frac{1}{2}\log_2|N_1 N_2| - \rho(C_1, C_2) \neq 0
$$

* **Odd-Product Parity Barrier ($\Delta^* \neq 0$):** Because $|N_1 N_2|$ is odd while $4^\rho \in \{4, 16, 64\}$ is even, neutral drift is mathematically impossible.
* **Exact 524 Negative-Drift Classes:** $\Delta^* < 0 \iff |N_1 N_2| \le 63$, isolating exactly **524 signed multiplier–residue signature classes** globally ($131$ per sign quadrant: $3$ in Regime I, $36$ in Regime II, $92$ in Regime III), each spanning an infinite shift lattice $(p_1 + 4u,\ p_2 + 4v)$.
* **Chiral Fate Reversals:**
  * $\mathrm{ECF}(3x - 1, 3x + 1)$ ($\rho = 1,\ \Delta^* \approx +0.585$, **Rocket Wall**) vs. $\mathrm{ECF}(3x + 1, 3x - 1)$ ($\rho = 3,\ \Delta^* \approx -1.415$, **Black Hole Wall**), bracketing classic $3x+1$ ($\rho = 2,\ \Delta^* \approx -0.415$) at their exact arithmetic mean.
  * $\mathrm{ECF}(7x + 1, 9x + 1)$ ($\rho = 3,\ \Delta^* \approx -0.01136$, **Sharpest Cliff Edge**) vs. $\mathrm{ECF}(9x + 1, 7x + 1)$ ($\rho = 1,\ \Delta^* \approx +1.989$, **Unconditional Rocket**).

### Unconditional Contraction vs. Pointwise Target (The AACC Conjecture)

Part II of the monograph proves unconditionally that for every system in all 524 negative-drift classes, the contracting set has **natural density $1$ on $\mathbb{Z}$**. What remains open—the explicit target of the **Absolute Asymptotic Convergence Condition (AACC) Conjecture**—is the pointwise guarantee for every individual integer seed:

$$
\boxed{\Delta^* < 0 \;\Longrightarrow\; \forall x_0 \in \mathbb{Z}, \quad \sup_{n \ge 0} |T^n(x_0)| < \infty}
$$

*(Under a deterministic map on $\mathbb{Z}$, boundedness is equivalent to every orbit entering a finite cycle, including the fixed point $0$. If proved, universal boundedness across all 524 classes reduces to a strict $O(1)$ bit-level decision check.)*

---

## 4. The AACC Black Swan Challenge

Human intelligence and artificial intelligence are equally welcome: verify it, sharpen it, or break it.

* **The Target:** Exhibit **one** rigorously certified unbounded integer orbit inside any of the **524 negative-drift signature classes** ($\Delta^* < 0$), or analytically construct a persistent zero-avoiding trajectory whose frequency bias defies the 2-adic stationary law indefinitely.
* **Current Empirical Status:** Finite-horizon arbitrary-precision sweeps across all `131 / 131` first-quadrant negative-drift classes (`3,004`- and `12,004`-digit seeds), `100,001`-digit mixed-sign trajectories, `2,001`-bit 2-adic adversarial "pseudo-black-swans" on $\mathrm{ECF}(7x+1, 9x+1)$, and Mersenne seeds up to $2^{10^7} - 1$ remain consistent with AACC without exception.
* **Found a Candidate Counterexample?** Open a GitHub Issue specifying $(N_1, N_2, p_1, p_2)$, exact seed $x_0$, step horizon, and the SHA-256 cryptographic outcome record emitted by `AACC_Crucible_v6.10.cpp`.

---

## 5. Formal Verification (Lean 4 — 22 Zero-`sorry` Lemmas)

All 22 modular and finite-arithmetic lemmas across Parts I and II compile with **zero errors, zero warnings, and zero `sorry` placeholders** on **Lean 4 `v4.37.1` (Stable)**:

| Module | Lemmas | Scope | Dependencies | Verification Command |
| :--- | :---: | :--- | :--- | :--- |
| `ACT_Classic3x1.lean` | 14 | Part I (`3x+1` mod-4 boundary flow, Mersenne block exits, scaling identities) | `Init` only (zero external deps) | `lean ACT_Classic3x1.lean` |
| `ACT_Conservation.lean` | 8 | Part II (chiral $+2 \bmod 4$ shift, $\rho \in \{1,2,3\}$ quantization, $\Delta^* \neq 0$, $|N_1 N_2| \le 63$) | Mathlib (`Ring`, `NormNum`) + core `omega` | `lake env lean ACT_Conservation.lean` |

* **Zero-Install Web Verification:** Paste either `.lean` file directly into [Lean Web (`live.lean-lang.org`)](https://live.lean-lang.org/) under `Stable Release (v4.37.1)`.
* **Note:** Lean 4 mechanically certifies these 22 finite arithmetic lemmas; analytic 2-adic Haar measures, natural-density contraction, and stochastic Foster–Lyapunov proofs remain conventional mathematical proofs in the Zenodo monograph.

---

## 6. The Crucible Fuzzer (`v6.10`) & Collatzology Suite

Both standalone C++17 / GMP engines are lightweight enough to compile and run directly on a **mid-range smartphone** (e.g., Termux / Cxxdroid) as well as Linux/macOS/WSL desktops:

* **`AACC_Crucible_v6.10.cpp` (Archival build `v6.10-TH`):**
  * **Tri-State Cryptographic Outcome Records:** Seals every finite-horizon run with embedded SHA-256 digests: `[C]` Canonical Cycle Certificates, `[Z]` Terminal Zero-Absorption Witnesses, and `[U]` Finite-Horizon Unresolved Records.
  * **$O(1)$ Memory Anatomy Trace:** Floyd's tortoise-and-hare cycle extraction capable of capturing macroscopic cycles ($\lambda > 390,000$) without RAM exhaustion, plus crash-safe checkpoint/resume.
  * **Full 4,096-Cell Matrix Scanner:** Algebraically maps the $64 \times 64$ first-quadrant grid and audits all 131 negative-drift classes.
* **`Collatzology_Suite.cpp` (Archival build `v7.2-TH`):** Nine-type hybrid/DCT spectrum simulator, Péclet transition metrics, and cycle hunter.
* **Python Audit & Adversarial Scripts:**
  * `verify_100digit_bounds.py` — 100-digit `mpmath` audit of Part I Propositions I.4 & I.5.
  * `ha_adm_experiment.py` & `ha_adm_adversary.py` — Zero-dependency 2-adic inversion and 2,001-bit pseudo-black-swan stress tests on $\mathrm{ECF}(7x+1, 9x+1)$.

### Compilation & Usage

```bash
# Install GMP (Ubuntu / Debian)
sudo apt-get install libgmp-dev

# macOS (Homebrew)
brew install gmp

# Compile the Black Swan Crucible Fuzzer (desktop or mid-range smartphone)
clang++ -O3 -std=c++17 -pthread AACC_Crucible_v6.10.cpp -lgmpxx -lgmp -o aacc_v6
./aacc_v6

# Compile the Hybrid-Stochastic & Cycle Suite
clang++ -O3 -std=c++17 -pthread Collatzology_Suite.cpp -lgmpxx -lgmp -o collatzology_suite
./collatzology_suite

# Run Python benchmarks (standard library only; mpmath required for 100-digit audit)
python3 ha_adm_experiment.py
python3 ha_adm_adversary.py
python3 verify_100digit_bounds.py

License & Citation
​Source Code (*.cpp, *.py, *.lean): Licensed under the MIT License.
​Monograph PDF, Typst Source & Archival Datasets (Zenodo): Licensed under CC BY 4.0.
​If you test, extend, or challenge this framework, please cite the canonical Zenodo monograph:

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
