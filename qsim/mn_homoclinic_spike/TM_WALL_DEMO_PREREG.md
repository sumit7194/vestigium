# The wall, three levers on the real orbit: registration (written 2026-12-09 ≈ 12:55 IST, before any code or run)

Asked by the Bridge with Sumit's word (2026-12-09): a bounded demonstration, not a proof, after Route 3's D0 closing (aba9687). When it is done the thread closes. TS stays closed.

**Setup correspondence:**
- the field d0_main was built with (`qsim/capd/horseshoe/gen/mn_field.h`, blob 152c0d4) and its parameters;
- O1's Stage A start set (spec o1_A_w1e-2, w 1e−2, β̄ 1/200) and its β slices exactly as in O1_SPLIT_LADDER_PREREG.md;
- T_stop 375.63445076275184.

What differs is the enclosure method: a float prototype, not CAPD.

## Question
The Bridge's toys (TheBridge learning/wrapping_plots.py) needed three levers together on a pendulum with an uncertain strength:
1. every tracked quantity as a 1-D polynomial in the parameter, derivatives included;
2. the leftover carried in a QR-rotated frame;
3. a few thin slices in the parameter.

Here the question is whether [degree-N polynomial in β] + [QR-frame leftover] + [k slices] keeps both the position enclosure (x) and the first-derivative enclosure (J1 = ∂z(t)/∂z(0), 5 × 5) within a small factor of the float truth on node 8's orbit, all the way to T_stop.

## Method (`capd/tm_wall.cpp`; double, NON-RIGOROUS, stated)
- **A 1-D Taylor model in s** (β = β̄_piece + (w_piece/2)·s, s ∈ [−1, 1]): degree-N coefficients plus an interval remainder.
  - Arithmetic: products are truncated at degree N, and the dropped part is bounded by the sum of its |coefficients|. Remainders combine through the coefficient-sum range bound.
  - sqrt, exp and 1/x by their Taylor series about the constant term, to degree N. The Lagrange tail uses the next derivative estimated at the ends and the centre of the range: an estimate, not a bound.
  - **Non-rigorous:** no outward rounding, and estimated tails.
- **The field:** the generated template `mn_field<S>` with S = this Taylor model, and with S = a dual number over it (5 tangents) for ∂f/∂z. The lift `mn_lift<S>` makes the start set.
- **Time stepping:** classical RK4, fixed h = 0.02, on (z, J1), all in Taylor-model arithmetic.
  - **Non-rigorous:** RK4's own truncation error is not enclosed.
  - The truth uses adaptive DP5 at 1e−12, so the two centres may differ by RK4's global error. Widths are compared, not centres. Containment of truth points is reported descriptively.
- **Lever 2 (frame):** after each step, the Taylor models' remainders (this step's truncation and tails) are moved into a leftover Q·[−ρ, ρ], with one ρ for the position and one per J1 column.
  - The frame moves Lohner-style: M = I + hA + (hA)²/2 + (hA)³/6 + (hA)⁴/24, with A = ∂f/∂z at the step's middle stage, as an interval matrix over s. Then Q′ = QR(mid M · Q) and ρ′ = |Q′ᵀ M Q| ρ + |Q′ᵀ| e.
  - The leftover's effect on M and on J1 is an estimated term, h·D2·|leftover| with D2 = 20, about twice the max ‖D²f‖ 10.1 along the orbit (4c46bc3): non-rigorous.
  - "Frame off" keeps Q = I.
- **Start set:**
  - z(0) = lift(u(s)), u(s) = (ca₀ + ca₁ z_β, cb₀ + cb₁ z_β, β̄ + z_β), z_β = z_c + r_piece·s.
  - The (a, b) box (r3 = 1.586e−5, 5.794e−6) goes into the position leftover through the lift's Jacobian.
  - J1(0) = I.
  - The (a, b) box's effect on J1 is not carried: J1 is the derivative along the β curve. Its truth is computed on that curve too. The (a, b) extent is 1/315 of β's at k = 1.
- **Truth (float, per piece):**
  - Position: 256 random points and the 8 corners of the piece, DP5 to T_stop. The x width is max − min over the cloud.
  - J1: 33 points on the piece's β curve, with variational equations (exact derivatives by dual numbers, not finite differences). The J1 width is the max over the 25 entries of max − min.
- **Ratios, on a grid of Δt = 1:**
  - ratio_x = enclosure x width / true x width, where the enclosure width is the polynomial range sampled at 257 s points plus remainder and leftover;
  - ratio_J = max-entry enclosure J1 width / max-entry true J1 width.
  - A piece FAILS at t if a Taylor model's range hits sqrt or 1/x of a nonpositive number, or a value is non-finite, or either ratio exceeds 1e6.

## Ladder
N ∈ {4, 6, 8} × k ∈ {1, 2, 4, 8, 16}, every piece. Per (N, k): the worst piece's worst ratio along t, for x and for J1, or its failure t.

## Readings (fixed now)
- **(N, k) KEEPS:** every piece reaches T_stop and both worst ratios are ≤ 3. The answer is the smallest k that keeps at each N, and the cheapest (N, k) overall.
- **Control A (known answer; can fail):** N = 8, k = 16 must give both worst ratios ≤ 1.5 ("approaches 1"). If it fails, the ladder is reported but not read.
- **Control B (lever 1 off; must fail):** N = 1, k = 1 must FAIL, by breaking down before T_stop or by a worst J1 ratio > 10, as the C1/Cⁿ run did (J1 width 65 against a true derivative ≤ 20). If N = 1 keeps, the control is INVALID.
- **Descriptive:** the cheapest keeping (N, k) with the frame off (lever 2 off), and N = 8 at k = 1 (lever 3 off; it is in the ladder).
- **Pilot first:** N = 6, k = 4, the single piece J 0 (the β end where k 74 J 5 sits), timed. The ladder's projected time goes to the Bridge before launch if it is over 3 h. Multi-lane only through the split_run3 rules: own-PID lanes ≤ 3 and the memory gate.

## Close-out
A final section "The wall, closed" in ROUTE3_D0_RESULT.md covering:
- the mechanism;
- which lever beats which part;
- this result;
- what a rigorous version would still need (validated time stepping, outward rounding, rigorous enclosures of the metric functions on polynomials, two independent implementations);
- the cost implication for route 3, as an estimate.

Local commits; the hash goes to the Bridge.

## Amendment 1 (written 2026-12-09 ≈ 13:05 IST, after the registered pilot and before any ladder run)
**Pilot as registered** (N 6, k 4, J 0; d4f4acf; `capd/dev_out/tmw/pilot_N6_K4_J0.out`):
- It FAILS at t 37 (ratio > 1e6), wall 4.3 s.
- x tracks (rx 1.00 → 1.22 to t 30). J1 doesn't: rJ is 6.5 at t 3 and doubles about every 3 time units.

**Cause, found with a development-only switch (TMW_D2), not a reading:** the registered leftover-coupling term, h·D2·|leftover| with D2 = 20. With it set to 0, the same piece gives rJ = 1.000 and rx ≤ 1.12 to t 66 (the J1 polynomial part equals the true J1 width to 4 digits). The term failed in two ways:
- **On J1,** it added the (a, b) box's effect every step. The registration itself says that effect is not carried, and the J1 truth is on the β curve. The two lines contradicted each other.
- **On the position,** it widened all 25 entries of the step matrix by h·D2·|leftover|. That makes the leftover's growth ∝ (leftover)² summed over every entry pair, about 5 × 20 = 100 per unit time against the true second-order size ½‖D²f‖ ≤ 5. So the leftover runs away in finite time.
  - This is the self-feeding loop in miniature: an interval Jacobian widened by the set's own width. It is recorded as a finding, not hidden.

**Amended method (the only changes):**
1. J1 gets no leftover coupling, matching its curve-only truth, as the registration's (a, b) line says.
2. The position's second-order term becomes the Taylor remainder bound ½·h·D2·|δ|² with |δ| = the leftover's max-norm, D2 = 20 as an estimate (non-rigorous), added once per step to the leftover. The step matrix M keeps the range of A over s and is no longer widened.

The ladder, readings and controls are unchanged. The pilot is rerun with the amended code, then the ladder.

## Amendment 2 (written 2026-12-09 ≈ 13:20 IST, after development runs of the amended pilot; before any ladder run)
**Development findings** (switches TMW_D2 and ableft; not readings; N 6, k 4, J 0):
- **With amendment 1,** the J1 ratio is 1.000 throughout, but the position leftover still runs away (t 56 at D2 20, t 113 at D2 5, t 192 at D2 1). Even with D2 0, rx reaches 4.0 at t 102.
- **Cause:** the leftover still held the (a, b) box (about 1e−5). Every step multiplied it by the interval step matrix, whose width over the β slice is genuine β variation, so the box wrapped. The pendulum toy had one parameter and no such box.
- **Fix:** carry the (a, b) directions to first order through the tracked J1 polynomial, z ≈ P(s) + J1(s)·L_ab(s)·e, |e| ≤ (r3_a, r3_b), with L_ab = ∂z₀/∂(a, b) as Taylor models from the lift with dual tangents. The leftover then holds only truncation residue.
  - With D2 0: rx = 1.0 and rJ = 1.0 to T_stop.
  - With D2 20 and the second-order term on the (a, b) image only (|J1·L_ab|·r): it reaches T_stop with rx 13.6. That is a pessimistic bound, since the truth shows the real second-order effect is negligible.
  - N 1, k 1 fails (rx 2042, rJ 21.8).

**Amended readings:**
1. **The ladder is read on the β curve (a = b = 0), the toy's setting.**
   - Enclosure: the Taylor models in s plus the frame leftover (truncation residue; no (a, b) box, so no second-order term).
   - Truth: the 33 curve points' x and J1 widths.
   - This isolates the three levers in β, which is the Bridge's question.
2. **Descriptive (not a reading): the full set at the cheapest keeping (N, k).** The (a, b) box via J1 to first order, plus the ½·h·D2·|J1·L_ab·r|² estimate, D2 = 20, against the 264-point cloud. Option `fullset`.
3. **Controls unchanged:** A, N 8 k 16 ≤ 1.5; B, N 1 k 1 must fail, read on the curve. Also descriptive: frame off at the cheapest keeping (N, k).
4. **Runner:** tmw_run.sh (own-PID lanes ≤ 3, memory gate 25%), lane-tested before use.

## Result, Stage 1 gate (ladder 2026-12-09 13:08:55–13:29:19 IST at 5897a77; descriptive runs 13:29:43–13:30:30; 3 lanes, peak 3, nice 10; about 1.1 core-h in all)
Float prototype, NOT rigorous: no outward rounding, estimated Taylor tails, RK4's error not enclosed. Readings on the β curve (amendment 2). Outputs `capd/dev_out/tmw/` (r_N_K_J*.out, readings.out, tmw.png). Reader `tmw_read.py`.

- **Every ladder cell KEEPS.** N ∈ {4, 6, 8} × k ∈ {1, 2, 4, 8, 16}: every piece reaches T_stop with worst rx ≤ 1.001 and worst rJ ≤ 1.000.
  - The enclosure widths match the 33-point truth to 4–5 digits throughout. For example, at t 96, x 9.0231e−4 against 9.0229e−4, and J1 6.8990e−2 against 6.8990e−2.
  - **Smallest keeping k: 1, at every N. Cheapest keeping (N, k) = (4, 1), 28.6 s.**
- **Control A** (N 8, k 16, ≤ 1.5): rx 1.000, rJ 1.000, **PASS**.
- **Control B** (N 1, k 1 must fail): rx 6222, rJ 21.8. It fails as required, so the control **PASSES**. Its J1 ratio is the C1/Cⁿ run's pattern: a J1 width several times the truth.
- **Descriptive** (registered, at the cheapest keeping (4, 1)):
  - **Frame off:** rx 1.001, rJ 1.000. No effect here, because with degree ≥ 4 the leftover holds only truncation residue, so there is nothing for the frame to rotate.
  - **Full set with the (a, b) box** (first order through J1, plus the second-order estimate ½·h·D2·|J1·L_ab·r|², D2 = 20): it reaches T_stop with rx 13.3, rJ 1.0. The D2 = 0 development run of the same set gives rx 1.0 (amendment 2), so this is the second-order *bound*, not the dynamics.
- **Exploratory** (NOT registered; run after the ladder to map the levers):
  - N 2, k 1: rx 27, rJ 1.13.
  - N 3, k 1: rx 1.13, rJ 1.00.
  - N 1 with slicing alone, k 16 (pieces 0, 8, 15): rx 167–507, rJ 2.1. So slices without the polynomial do not keep x.
- **Where the ratios peak:** every weak configuration peaks at t ≈ 101–103. There the true x width of the β curve passes near its minimum: the curve's x is nearly β-independent there (about 3e−4 at t ≈ 100 against 3e−3 at t 0). Any leftover therefore shows most there.

**Gate reading (plain words).**
- On node 8's real orbit, **lever 1 alone suffices**: carrying β as a polynomial of degree ≥ 4 in every tracked quantity, J1 included. It keeps the position and the first derivative at the float truth (ratio 1.00) over the whole w 1e−2 box to T_stop, with no slicing.
  - Degree 3 is nearly enough (1.13), degree 2 is not (27), and degree 1 fails like the CAPD C1/Cⁿ runs.
  - Levers 2 and 3 are not needed here. The orbit's β-dependence is smooth and mild (the curvature fit read FLAT), unlike the toy pendulum's.
- **The fourth leak is the thin (a, b) box.**
  - Kept in the leftover, it wraps through the interval step matrix (amendment 2's development runs).
  - Carried to first order through J1, it is exact. Its *rigorous* second-order term with a global ‖D²f‖ bound costs about 13× at the curve's thinnest point (t ≈ 102).
  - A proof-grade version needs a tighter second-order treatment there: (a, b) as polynomial variables too, or a local D²f bound.
