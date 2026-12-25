-- File: ACT_Classic3x1.lean
-- Toolchain: Lean 4 v4.37.1 (Standard Init module, zero external deps; verified on Lean Web Stable Release v4.37.1)
-- Title: Finite Arithmetic Sanity Checks for Modulo-4 Routing & Indicator Flow
-- Author: Ying-Chao Chen (2026) | Verified with zero `sorry` placeholders
-- Archival Record: https://doi.org/10.5281/zenodo.25547928 (Appendix B)
import Init

namespace ClassicTopodynamics

/-- Helper: Even-domain indicator E(x) = 1 - (x % 2). -/
def evenInd (n : Nat) : Int := 1 - Int.ofNat (n % 2)

/-- 1. Odd-to-Even Base Step: For any odd n under full map T, 3n + 1 is even. -/
theorem classic_odd_forces_even (n : Nat) (_h_pos : n > 0) (h_odd : n % 2 = 1) : (3 * n + 1) % 2 = 0 := by omega

/-- 2. Expansive Bound & Immediate Even Parity. -/
theorem classic_expansive_bound (n : Nat) (_h_pos : n > 0) (h_odd : n % 2 = 1) : (3 * n + 1 > 3 * n) ∧ ((3 * n + 1) % 2 = 0) := by omega

/-- 3. Stepwise Parity Sum: n + (3n + 1) is always odd for odd n. -/
theorem classic_parity_conservation (n : Nat) (h_odd : n % 2 = 1) : (n + (3 * n + 1)) % 2 = 1 := by omega

/-- 4. Single-Halving Step Bound: For 3n + 1 = 2m with n > 0 odd, m > n. -/
theorem classic_lattice_shift (n m : Nat) (h_odd : n % 2 = 1) (h_step : 3 * n + 1 = 2 * m) : m > n ∧ m = (3 * n + 1) / 2 := by omega

/-- 5. Modulo-4 Odd-Branch Routing for 3x + 1. -/
theorem classic_mod4_odd_routing (k : Int) : ((3 * (4 * k + 1) + 1) % 4 = 0) ∧ ((3 * (4 * k + 3) + 1) % 4 = 2) := by omega

/-- 6. Extremal Odd-Branch Routing Comparison (R vs. B). -/
theorem extremal_branch_routing_mod4 (k : Int) : ((3 * (4 * k + 1) - 1) % 4 = 2) ∧ ((3 * (4 * k + 3) + 1) % 4 = 2) ∧ ((3 * (4 * k + 1) + 1) % 4 = 0) ∧ ((3 * (4 * k + 3) - 1) % 4 = 0) := by omega

/-- 7. Third-Bit Halving Dispatch on S2 (4n + 2) and S0 (4n). -/
theorem third_bit_halving_dispatch (q : Int) : (((8 * q + 2) / 2) % 4 = 1) ∧ (((8 * q + 6) / 2) % 4 = 3) ∧ (((8 * q) / 2) % 4 = 0) ∧ (((8 * q + 4) / 2) % 4 = 2) := by omega

/-- 8. Indicator Binary Range: E(x) = 1 - (x % 2) takes values in {0, 1}. -/
theorem even_indicator_values (x : Nat) : evenInd x = 0 ∨ evenInd x = 1 := by unfold evenInd; exact Or.elim (show x % 2 = 0 ∨ x % 2 = 1 by omega) (fun h => Or.inr (by rw [h]; decide)) (fun h => Or.inl (by rw [h]; decide))

/-- 9. Stepwise Indicator Law under full map T. -/
theorem even_indicator_step_law (k : Nat) : (evenInd (3 * (4 * k + 1) + 1) - evenInd (4 * k + 1) = 1) ∧ (evenInd (3 * (4 * k + 3) + 1) - evenInd (4 * k + 3) = 1) ∧ (evenInd ((4 * k) / 2) - evenInd (4 * k) = 0) ∧ (evenInd ((4 * k + 2) / 2) - evenInd (4 * k + 2) = -1) := by unfold evenInd; rw [show (3 * (4 * k + 1) + 1) % 2 = 0 by omega, show (4 * k + 1) % 2 = 1 by omega, show (3 * (4 * k + 3) + 1) % 2 = 0 by omega, show (4 * k + 3) % 2 = 1 by omega, show ((4 * k) / 2) % 2 = 0 by omega, show (4 * k) % 2 = 0 by omega, show ((4 * k + 2) / 2) % 2 = 1 by omega, show (4 * k + 2) % 2 = 0 by omega]; decide

/-- 10. Telescoping Boundary Bound (with d2 = n_s2 - m). -/
theorem boundary_discrepancy_bound (e0 eT m n_s2 : Int) (h0 : e0 = 0 ∨ e0 = 1) (hT : eT = 0 ∨ eT = 1) (htel : eT - e0 = m - n_s2) : (n_s2 - m = e0 - eT) ∧ (-1 ≤ n_s2 - m ∧ n_s2 - m ≤ 1) ∧ (e0 = eT → n_s2 - m = 0) := by refine ⟨by omega, ⟨by omega, by omega⟩, by intro _; omega⟩

/-- 11. Algebraic Flow Identity (with m = m1+m3, n_s2 = m+d2, n_s0 = 2*m1+d0). -/
theorem finite_flow_decomposition (m1 m3 d0 d2 : Int) : (((2 * m1 + d0) + (m1 + m3 + d2) = (m1 + m3) + 2 * m1 + d0 + d2) ∧ (m1 = m3 ∧ d0 + d2 = 0 → (2 * m1 + d0) + (m1 + m3 + d2) = 2 * (m1 + m3))) := by refine ⟨by omega, by intro _; omega⟩

/-- 12. Closed-Cycle Sink Lower Bound (with m = m1+m3, n_s2 = m). -/
theorem closed_cycle_sink_lower_bound (m1 m3 n_s0 : Int) (_hm1 : m1 >= 0) (_hm3 : m3 >= 0) (hsink : n_s0 >= m1) : n_s0 + (m1 + m3) >= (m1 + m3) + m1 := by omega

/-- 13. Mersenne Step Preservation (x = 8m - 1) and Parity Obstruction. -/
theorem mersenne_and_parity_barrier (m k j : Int) (_hj : j >= 1) : ((3 * (8 * m - 1) + 1) % 4 = 2 ∧ ((3 * (8 * m - 1) + 1) / 2) % 4 = 3) ∧ ((2 * k + 1) ≠ 2 * j) := by refine ⟨⟨by omega, by omega⟩, by omega⟩

/-- 14. Mersenne-Tail Block Exit Identity (z = 2*a*p3 - 1, p3_next = 3*p3). -/
theorem mersenne_block_exit_identity (a p3 p3_next : Int) (h_pow : p3_next = 3 * p3) : 3 * (2 * a * p3 - 1) + 1 = 2 * (p3_next * a - 1) := by subst h_pow; have : 3 * (2 * a * p3) = 2 * (3 * p3 * a) := (by rw [Int.mul_assoc 2 a p3, (Int.mul_assoc 3 2 (a * p3)).symm, Int.mul_comm 3 2, Int.mul_assoc 2 3 (a * p3), Int.mul_comm a p3, (Int.mul_assoc 3 p3 a).symm]); omega

end ClassicTopodynamics
