# REGISTRATION: the certified Melnikov computation at the PRINTED level, 2026-12-03. LOCAL branch personal/mel-printed-level, not pushed (held with the MN erratum).
Plan read by the Bridge (b8c37ef3c271), GO to register and code with six points (below, each marked [B1]–[B6]); no run before the Bridge reads this and the code diff. AI-assisted (Claude).

## 1. Why, and what a pass certifies
The published certificates (RESULT.md) are at the exact level (E*, L*) of R(16) = R'(16) = 0, z_m = 1/2. The paper prints E_p = 0.93528150456799871854, L_p = 12.972532035607280691 and Theorems 1 and 3 use them. E_p − E* = 9.2033e-22, L_p − L* = 3.1342e-19 (mpmath).
A PASS certifies, at (M, a) = (5, 3) and exactly (E_p, L_p): the unstable spherical orbit (r_u, Q) with R = R' = 0, R'' > 0, unique in the Krawczyk box; z_m the polar root; and |L2| > 4|L4| + T3, so Theorem 2's nondegeneracy holds at the printed level. It does not say anything at finite β.

## 2. Code (new files; the originals are not changed)
- **mel_certP.py** = mel_cert.py + `--level` {exact, printed, p1, p2, p2b} and `--out`. exact: the old level() verbatim (renamed level_exact), so K-old has the old numerics. printed: E, L exact rationals read from the TeX; (r_u, Q) by a Krawczyk step on (R, R') (Jacobian determinant Δ R'', start (16, 56.377…), box radius 1e-27); z_m = √u₋, u₋ = 2Q/(S + √(S² − 4cQ)), S = Q + c + L², c = a²(1−E²). Orbit takes r_u and z_m from the level; tail_vmax centres at r_u; deflation remainders are recorded. All else unchanged.
- **t3_certP.py** = t3_cert.py + `--level`, `--checks`, the set "one" = [("0.13", "0.6")]. No rule changed.
- **g5_fullP.py** = g5_full.py at the printed level. **mel_readP.py**: the readings, fixed before any run. **mel_testP.py**: self-test (46 cases; six single-line mutations of the reader are each caught by the self-test). **mel_runP.sh**: the harness.

## 3. Gates
- **G1p** (replaces G1, which compares with the exact level): tex_strings_match; Krawczyk inside; radius < 1e-25; R(r_u), R'(r_u), Z(z_m) contain 0; R''(r_u) > 0; E < 1; Q > 0; |r_u − 16| < 1e-18 and |z_m − 1/2| < 1e-18; r_4 < r_u < r_t; both deflation remainders contain 0. NaN fails every clause.
- [B3] **tex_strings_match** compares the strings the code uses with both numbers parsed from paper/mn_chaos.tex at run time (the display must match exactly once); no copy of the decimals is in the code. The reader of the registered run is mel_certP.py itself.
- G2, G3, G4 (parity L1 contains 0), G5, G5_full, the Kerr ∂M, ∂a controls (contain 0, radius ≤ 1e-6 |L2|), sabotage (excludes 0), |L2 − V23| ≤ 1e-9 |V23|: the criteria of RESULT.md, unchanged. T3: known-value control, the two must-fail points INVALID-POINT, RA gate, n = 2 and n = 4 consistency: unchanged.
- **Comparison (a gate):** |L2_new − L2_old| ≤ 1e-17 and |L4_new − L4_old| ≤ 1e-17 for every pair of values in the printed balls (old balls from CHECKS.json, L2 radius 6.81e-20 as printed); T3(0.13, 0.6) within 1e-6 relative. [B1] The bar is loose: it tests a wrong level or a code slip, not the level's effect, which is not bounded. A violation reads NOT CERTIFIED and goes to the Bridge as a FINDING.
- **[B2] The T3 point.** (0.13, 0.6) is chosen BEFORE the run because it is the one point of the old 16-point grid that closed (T3.json); the registered pass rule (RESULT.md, stage 2) accepts one counted point, and this one alone is run. Old margin |L2|.lower − 4|L4|.upper − T3.upper = +1.5242e-5: in T3's units (T3 = 3.2504e-5) that is 46.8% of T3, so T3 may grow by a factor 1.468 before it stops closing (for the other numbers fixed). Against the enclosure radii: the printed L2 radius is 6.81e-20 and L4's 7.42e-22, so the margin is 2.1e14 times the L2 + 4 L4 radius, i.e. 14 digits; T3 itself is a one-sided upper bound (its own printed ball radius is 2e-43).
- **K-old [B4]**, before the counted run: in exact mode, gates G1, G2, G3, G5 and L2_beta, L4_beta must reproduce CHECKS.json in every field (value, mid, rad, tail, evals, ...), timings aside. If not: STOP. The other fields of CHECKS.json (L1, the Kerr and sabotage controls) are not repeated in exact mode.

## 4. Plants (run before the targets; each must be refused for its named reason)
- **P1:** r_u = 16, z_m = 1/2 hard-wired at the printed decimals. The level gate must FAIL with R'(16) and Z(1/2) not containing 0 (R'(16) = 3.159e-17, Z(1/2) = −8.85e-18 at the self-test), the TeX and Krawczyk clauses passing. Otherwise INVALID, stop.
- **P2:** E_p(1 + 1e-9): L2 only. The comparison must FAIL: |L2_P2 − L2_old| > 1e-17 for every pair of values. Otherwise stop.
- **P2b [B1]:** L_p(1 + 1e-9): L2 only. Reported, not gated. After the run the reader prints the measured slopes S_E = (L2_P2 − L2_new)/(1e-9 E_p), S_L likewise, the predicted shift S_E (E_p − E*) + S_L (L_p − L*), and the observed L2_new − L2_old. A mismatch beyond the enclosure radii is a FINDING (reported to the Bridge, not a gate). The finite-difference error (second order in 1e-9) is not enclosed.

## 5. Reading
CERTIFIED-NONDEGENERATE iff every gate passes, the T3 margin recomputed by the reader from the printed balls is > 0 (and the code's own flag agrees), K-old and P1, P2 are as registered. Anything else: NOT CERTIFIED with the failed gate named; nothing is claimed at the printed level and option (a) (Theorem 2 at (E*, L*)) is the fallback.
Prior (INFERRED): CERTIFIED; L2 moves by much less than 1e-17.

## 6. Cost and operations
Planned, 1 core, nice 10 (harness with no_bg_nice): P1 seconds; K-old 1954 + 2248 s; P2, P2b 2 × 1954 s; counted run: L2 + parity L1 5399 s, controls 3720 s, L4 2248 s, G5_full seconds, T3 one point 6830 s. Total 7.3 core-h (the plan said about 6.5, range 5–9; the extra is K-old's L4 and P2b). Memory about 80 MB.
- [B5] Start gate before each pass: niced sum + 100 ≤ scratch/fleet_core_limit (800 under the office rule; missing = WAIT). printed/PAUSE holds before the next pass. INFORM once at 2 × 7.3 h wall, never a stop; no cap, no watchdog, no timeout. tools/guarded_launch.sh only.
- A pass whose rc is 0 is skipped on a relaunch; an interrupted pass reruns whole. Outputs in printed/.
- Stop and tell the Bridge: self-test, P1, K-old or P2 not as registered, a level gate false in the counted run, or a pass rc ≠ 0.

## 7. Setup correspondence (appended with the code, before any run)
The claim is Theorem 2 at "the same M, a, E, L" as Theorems 1 and 3: (M, a) = (5, 3), the decimals of the paper's display read from paper/mn_chaos.tex at run time, the unstable spherical orbit of that level and its homoclinic loop, α = −1/3 (MEL_SIGN −1, G2), first order in β. The run is at exactly these values (G1p), with the published pipeline's integrands (mel_gen.py unchanged, sha256 f0dd82282329577a… in launch.log), precision (128 bits) and integrator tolerances. The quantity is the same as in RESULT.md stages 1 and 2 (L2, L4, T3 of the MN quadrupole); only the level differs. The one T3 point (0.13, 0.6) is the point of the claim's old certificate.
