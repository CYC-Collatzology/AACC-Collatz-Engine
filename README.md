# Predicting Convergence and Divergence A Priori in Extended Collatz Mappings

**License:** MIT | **Core Architecture:** C++17 (Arbitrary-Precision, O(1) Memory, SHA-256 Cryptographic Sealing)
**Preprint:** [![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.21996041.svg)](https://doi.org/10.5281/zenodo.21996041)

*Can the macroscopic fate of a discrete dynamical system be mathematically predicted prior to any path-dependent computation?* 

To answer this, we introduce **Arithmetic Chiral Topodynamics (ACT)**—an innovative, deterministic methodology that completely redefines the study of the Extended Collatz Family.

For decades, the mathematical community has treated the classic 3x+1 problem and generalized Nx+p mappings as fragmented, unpredictable puzzles, heavily reliant on step-by-step stochastic tracking. The ACT framework fundamentally shifts this paradigm, transitioning the study of Collatz-like mappings from path-dependent numerical tracking into a predictable, macroscopic topological architecture.

This repository hosts the theoretical groundwork, Lean 4 formal proofs, and the arbitrary-precision C++ engines of the ACT framework. By replacing guesswork with strict algebraic geometry, the Net Drift Discriminant (Δ*), and machine-verified logic, ACT isolates the exact **524 negative-drift signature classes** out of the infinite computational universe.

Included here is the **AACC Crucible Fuzzer (v6.10)**—a weaponized computational engine built to simulate, fuzz, and definitively dissect the Extended Collatz Function (ECF) with Tri-State Cryptographic Outcome Records. 
*(Note: AACC stands for **Absolute Asymptotic Convergence Condition**, the fundamental macroscopic limit this engine is built to test, verify, and mathematically enforce.)*
 
## 1. A Deterministic Special Case within Conway’s Generalized Collatz Mappings

In 1972, John Horton Conway established a monumental proof: generalized Collatz mappings are Turing-complete, rendering their macroscopic trajectories algorithmically undecidable. To achieve this, Conway utilized fractional mappings to construct linguistic FRACTRAN machines disguised as dynamical systems. 

The ACT framework does not dispute this overarching undecidability; rather, it isolates a profound, highly structured special case. By strictly enforcing the physical iron law of the classic Collatz system—**pure integer arithmetic and absolute parity-driven reduction (always x/2 if even)**—within a restricted Modulo-4 architecture, the system is stripped of its Turing-complete chaos. 

Within this specific boundary, computational irreducibility collapses. What remains is no longer an unpredictable stochastic process, but a fully deterministic algebraic geometry problem.

## 2. The Extended Collatz Function (ECF) & The Cosmic Scale

The Extended Collatz Function system is denoted as **ECF(N₁x+p₁, N₂x+p₂)** and is defined by:
* `f(x) = N₁x + p₁` (when `x ≡ 1 mod 4`)
* `f(x) = N₂x + p₂` (when `x ≡ 3 mod 4`)
* `f(x) = x / 2` (when `x` is even)

*(Where N₁, N₂, p₁, p₂ are any odd integers, and the starting seed x₀ is any non-zero integer).*

**The "USB" Backward Compatibility:**
To prevent any misconception that ECF is an unrelated arbitrary invention, it is engineered with absolute mathematical backward compatibility. The ACT framework expands the analytical horizon of discrete dynamical systems from a single planet to an entire galaxy:
* **USB 1.0 (The Earth — Classic 3x+1):** By setting N₁ = N₂ = 3 and p₁ = p₂ = 1, the modulo-4 branches merge seamlessly back into the original 3x+1 operation.
* **USB 2.0 (The Solar System — Generalized Nx+p):** By setting N₁ = N₂ = N and p₁ = p₂ = p, the system flawlessly replicates any standard symmetric Collatz-type mapping.
* **USB 3.0 (The Galaxy — The True ECF):** The ultimate, comprehensive architecture encompassing asymmetric configurations (N₁ ≠ N₂ or p₁ ≠ p₂). By treating symmetric maps merely as localized subsets, this overarching framework unlocks the vast, uncharted computational universe of Chiral Non-Commutativity and topological phase transitions.

## 3. Chiral Non-Commutativity & The Deterministic Sandwich

While symmetric baselines (like 3x+1 or 3x-1) appear mysterious on their own, generating an asymmetric hybrid shatters the illusion, revealing them as symmetric states perfectly sandwiched between two 100% unconditional deterministic extremes:

* **The Absolute Expansion Wall (Paradox of Repulsion):** `ECF(3x-1, 3x+1)` triggers astonishing unconditional divergence. Every single odd iterate strictly increases in magnitude without needing any statistical assumptions.
* **The Absolute Contraction Wall (Paradox of Capture):** Reversing the modular assignments to `ECF(3x+1, 3x-1)` establishes an unconditional deterministic contraction. Every single odd iterate strictly decreases, forcing 100% convergence to trivial base cycles. 

This empirical reality, where `ECF(A, B) ≠ ECF(B, A)`, proves the existence of a discrete chiral non-commutative structure. The fate of classical 3x+1 is thus determined by whether its trajectory achieves a balanced 1/2 frequency coupling between these two deterministic extremes.

## 4. The Universal Topological Invariant (Δ*) & The 524-Class Skeleton

To formalize this mechanism, we derive a universal topological invariant that governs all ECF systems, the **Net Drift Discriminant (Δ*)**. 

**Δ* = log₂√(|N₁ · N₂|) - ρ(C₁, C₂)** 

> **Determining Quantized Lattice Gravity ρ(C₁, C₂):**
> Evaluated via the modulo-4 routing signatures `Cᵢ = (Nᵢ + pᵢ) mod 4 ∈ {0, 2}`. The stationary even-to-odd operation ratio is given by the exact closed-form linear identity:
> 
> **ρ(C₁, C₂) = 2 + (C₂ - C₁) / 2 ∈ {1, 2, 3}**
> 
> * **Regime I (ρ=1):** (C₁, C₂) = (2, 0)
> * **Regime II (ρ=2):** (C₁, C₂) = (2, 2) or (0, 0)
> * **Regime III (ρ=3):** (C₁, C₂) = (0, 2)

Δ* acts exactly like the discriminant (b² - 4ac) in quadratic equations, predicting the system's macroscopic phase:

* **If Δ* < 0 (The 524 Negative-Drift Skeleton):** The mathematical bounds enforce `|N₁·N₂| ≤ 63`. Out of the infinite parameter space, exactly **524 signed multiplier-residue signature classes** possess this negative drift. All trajectories within these systems unconditionally condense into a finite periodic loop or hit zero.
* **If Δ* > 0 (Strict Divergence & The Golden Cage):** Any trajectory in this phase will undergo strict mathematical divergence to infinity along its odd-return subsequence, *unless* it gets captured by a finite Diophantine ceiling limit near the origin (the bounded "Golden Cage" $R_{cycle}$).

## 5. Formal Verification (Lean 4)
The modulo-4 chiral phase-shift identities, translational invariance, macroscopic flow conservation laws, closed-form quantized lattice gravity `ρ(C₁, C₂) = 2 + (C₂ - C₁) / 2`, the odd-product parity barrier (Δ* ≠ 0), and the exact 63-multiplier ceiling have been formally verified with zero axioms/sorries using the **Lean 4 theorem prover** (`ACT_Conservation.lean`).

## 6. The Crucible Fuzzer (v6.10): Engineering Highlights
The included C++ engine (`AACC_Crucible_v6.10.cpp`) is not a simple script; it is a hardened, arbitrary-precision Topodynamic Fuzzer built with GMP (`mpz_class`) to withstand extreme computational stress:
* **Tri-State Cryptographic Outcome Records:** Every finite-horizon run is classified and sealed with embedded SHA-256 digests. It outputs `[C]` for Canonical Cycle Certificates, `[Z]` for Terminal Zero-Absorption Witnesses, and `[U]` for Finite-Horizon Unresolved Records (sustained exponential growth).
* **O(1) Memory Anatomy Trace:** Utilizes Floyd's Tortoise and Hare algorithm synchronized with cryptographic hashing to extract massive cycles without RAM exhaustion.
* **Numerical Cesàro Term Evaluation:** Directly calculates the exact normalized logarithmic contribution of the affine offsets, proving the structural decay of perturbation dynamically.
* **4096-Cell Bounding Matrix Scanner:** Automatically sweeps the complete 64x64 grid of the first-quadrant parameter space at arbitrary seed magnitudes to generate flawless 131/131 negative-drift outcome resolutions.

## 7. The AACC Challenge (The Grail Hunt)
We invite the global hacker and mathematical communities to test the predictive power of this framework. 

**The Challenge:** Find a single generalized ECF configuration (N₁, N₂, p₁, p₂) and a starting seed x₀ such that **Δ* < 0**, but the trajectory strictly diverges to infinity, escaping the predicted AACC limits.

If a valid counter-example is found, the determinism of this framework must be revised. So far, extensive arbitrary-precision fuzzing across multi-million-step trajectories and 100,000+ digit seeds strictly supports the AACC without a single exception. 
*(If you hunt the Grail, please open an issue specifying N₁, N₂, p₁, p₂, and the seed x₀ with its cryptographic outcome hash).*

## 8. Usage & Compilation
**Requirements:** C++17 Compiler (GCC/Clang), GMP Library (`libgmp-dev`).

```bash
# Compile with maximum optimization
clang++ -O3 -std=c++17 -pthread AACC_Crucible_v6.10.cpp -lgmpxx -lgmp -o aacc_v6

# Execute the Fuzzer
./aacc_v6

9. No Supercomputer Required: The Pocket Fuzzer (Mobile Deployment)
Traditional Collatz verification and massive trajectory fuzzing are notoriously elitist—they typically require heavy desktop setups, Linux environments, or university server clusters just to handle the exponential digit expansion.
Because the AACC Crucible is engineered with strict O(1) memory complexity and hyper-optimized GMP arithmetic, it completely shatters this hardware barrier. You do not need a research grant, a mainframe, or even a laptop to hunt for the Grail. You can run this exact engine on a standard mid-range smartphone (e.g., Google Pixel 6) and flawlessly execute a 10-million-step macroscopic sweep on a 10,000-digit seed without crashing your device.
Zero Terminal Commands. One-Click Deploy:
If you want to stress-test the math but don't want to deal with bash commands, GCC installations, or Linux dependencies, you can deploy the Fuzzer directly from your phone in three steps:
Download a Mobile C++ IDE: Install an app that supports the GMP library out-of-the-box (e.g., CxxDroid for Android).
Copy & Paste: Open the app and paste the entire AACC_Crucible_v6.10.cpp source code into the editor.
Press Run: Hit the compile/play button. The interactive UI will launch immediately.
Take the deterministic universe with you. Hunt for anomalies on your commute, and let your pocket device challenge a century-old mathematical mystery.