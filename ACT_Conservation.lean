-- =====================================================================
-- File: ACT_Conservation.lean
-- Title: Formal Verification of Selected Finite Arithmetic Lemmas for
--        Unified Modulo-4 Chiral Dynamics of Generalized Collatz Maps
-- Author: Ying-Chao Chen (2026) | Lean 4 (Zero Sorries)
-- Archival Record: https://doi.org/10.5281/zenodo.25547928 (Appendix B)
-- =====================================================================

import Mathlib.Tactic.Ring
import Mathlib.Tactic.NormNum

-- Virtual entry point for web playground / executable target checks
def main : IO Unit := pure ()

namespace ACT_Conservation

/-- Lemma 1: Intrinsic +2 (mod 4) Chiral Phase Shift on S3 (4m + 3). -/
theorem chiral_phase_shift_S3 (k m p2 : Int) :
    ((2 * k + 1) * (4 * m + 3) + p2) % 4 = ((2 * k + 1) + p2 + 2) % 4 := by
  rw [show (2 * k + 1) * (4 * m + 3) + p2 = 4 * (2 * k * m + m + k) + 2 * k + p2 + 3 by ring]; omega

/-- Lemma 2: Lattice Translational Invariance under shifts by multiples of 4. -/
theorem lattice_translational_invariance (N p u v : Int) :
    ((N + 4 * u) + (p + 4 * v)) % 4 = (N + p) % 4 := by
  rw [show (N + 4 * u) + (p + 4 * v) = 4 * (u + v) + N + p by ring]; omega

/-- Lemma 3: Symmetric Split Invariance. -/
theorem symmetric_split_invariance (k l m1 m2 : Int) :
    (((2 * k + 1) * (4 * m1 + 1) + (2 * l + 1)) % 4) ≠
    (((2 * k + 1) * (4 * m2 + 3) + (2 * l + 1)) % 4) := by
  rw [show (2 * k + 1) * (4 * m1 + 1) + (2 * l + 1) = 4 * (2 * k * m1 + m1) + 2 * k + 2 * l + 2 by ring]; rw [show (2 * k + 1) * (4 * m2 + 3) + (2 * l + 1) = 4 * (2 * k * m2 + m2 + k) + 2 * k + 2 * l + 4 by ring]; omega

/-- Lemma 4: Closed-Form Quantization of rho(C1, C2). -/
theorem closed_form_rho_quantization (c1 c2 : Int)
    (h1 : c1 = 0 ∨ c1 = 2) (h2 : c2 = 0 ∨ c2 = 2) :
    ((2 : Int) + (0 - 2) / 2 = 1) ∧
    ((2 : Int) + (0 - 0) / 2 = 2) ∧
    ((2 : Int) + (2 - 2) / 2 = 2) ∧
    ((2 : Int) + (2 - 0) / 2 = 3) ∧
    (2 + (c2 - c1) / 2 + (2 + (c1 - c2) / 2) = 4) := by
  rcases h1 with rfl | rfl <;> rcases h2 with rfl | rfl <;> norm_num

/-- Lemma 5: Stationary Regime Arithmetic. -/
theorem stationary_regime_arithmetic (n_half : Int) :
    (0 + (2 * n_half) = 1 * (2 * n_half)) ∧
    (2 * n_half + (2 * n_half) = 2 * (2 * n_half)) ∧
    (2 * (2 * n_half) + (2 * n_half) = 3 * (2 * n_half)) := by
  omega

/-- Lemma 6: Finite Congruence Core of Bit-Twin Gateway Pairing. -/
theorem bit_twin_gateway_congruence_core (m k : Int) :
    ((2 * m + 1) + 2 * (2 * k + 1)) % 2 = 1 ∧
    (2 * (2 * m + 1)) % 4 = 2 ∧
    (2 * (2 * m + 1) + 4 * (2 * k + 1)) % 4 = 2 ∧
    (2 * (2 * m + 1) + 4 * (2 * k + 1)) % 8 = ((2 * (2 * m + 1)) + 4) % 8 ∧
    (( (2 * (2 * m + 1)) % 8 = 2 → (2 * (2 * m + 1) + 4 * (2 * k + 1)) % 8 = 6 ) ∧
     ( (2 * (2 * m + 1)) % 8 = 6 → (2 * (2 * m + 1) + 4 * (2 * k + 1)) % 8 = 2 )) ∧
    ((2 * m + 1) + 2 * (2 * k + 1)) % 4 = ((2 * m + 1) + 2) % 4 ∧
    ((2 * m + 1) + 2 * (2 * k + 1)) % 4 ≠ (2 * m + 1) % 4 ∧
    (( (2 * m + 1) % 4 = 1 → ((2 * m + 1) + 2 * (2 * k + 1)) % 4 = 3 ) ∧
     ( (2 * m + 1) % 4 = 3 → ((2 * m + 1) + 2 * (2 * k + 1)) % 4 = 1 )) := by
  omega

/-- Lemma 7: Odd-Product Parity Barrier (Delta* != 0). -/
theorem odd_product_parity_barrier (k1 k2 : Int) :
    ((2 * k1 + 1) * (2 * k2 + 1)) % 2 ≠ 0 ∧
    ((2 * k1 + 1) * (2 * k2 + 1)) ≠ 4 ∧
    ((2 * k1 + 1) * (2 * k2 + 1)) ≠ -4 ∧
    ((2 * k1 + 1) * (2 * k2 + 1)) ≠ 16 ∧
    ((2 * k1 + 1) * (2 * k2 + 1)) ≠ -16 ∧
    ((2 * k1 + 1) * (2 * k2 + 1)) ≠ 64 ∧
    ((2 * k1 + 1) * (2 * k2 + 1)) ≠ -64 := by
  rw [show (2 * k1 + 1) * (2 * k2 + 1) = 2 * (2 * k1 * k2 + k1 + k2) + 1 by ring]; omega

/-- Lemma 8: Negative-Drift Multiplier Product Ceiling (|P| <= 63).
    For any integer product P and stationary halving ratio rho in {1, 2, 3},
    if P.natAbs < 4^rho, then P.natAbs <= 63. -/
theorem negative_drift_multiplier_ceiling (P : Int) (rho : Nat)
    (hrho : rho = 1 ∨ rho = 2 ∨ rho = 3)
    (h_bound : P.natAbs < 4 ^ rho) : P.natAbs ≤ 63 := by
  rcases hrho with rfl | rfl | rfl <;> norm_num at h_bound ⊢ <;> omega

end ACT_Conservation
