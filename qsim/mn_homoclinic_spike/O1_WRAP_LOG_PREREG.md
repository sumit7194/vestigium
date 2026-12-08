# O1 wrap log: registration (written 2026-12-08, before any run)

Asked by the Bridge with Sumit's word, 2026-12-08, after the stretch diagnostic (O1_STRETCH_DIAG_PREREG.md, 4c46bc3). A learning test with rigorous (MPFR interval) sets. **Not** a proof route: nothing here becomes a claim. TS stays closed.

**Setup correspondence:** O1's own conditions: the field d0_main was built with (`qsim/capd/horseshoe/gen/mn_field.h`, blob 152c0d4), d0_main's parameters, lift and start-set construction (u0, C3, r3 and the lift remainder, copied from `phiJet`), torder 15, tol 1e−14, MPFR 128 bits, T_stop 375.63445076275184, O1's Stage A spec (w 1e−2) and B2 spec (w 1e−3). Only the set type and the logging differ from O1.

## Question
Along O1's node-8 orbit:
1. At which t does the enclosure first become much wider than the true cloud (4c46bc3: max spread about 3w)?
2. Which part grows first: the seed part (C·r0, the image of the initial box), the dirt part (B·r), or, in the Cⁿ run, the jets?
3. How does the step control react?

## Runs (`capd/wrap_main.cpp`, a new program; d0_main is not changed), cheapest first, every step logged until failure or T_stop
1. **C0** `MpC0Pped2Set` (position only), at w 1e−2 (Stage A spec) and w 1e−3 (B2 spec).
2. **C1** `MpC1Pped2Set` (position plus first derivative), at w 1e−2.
3. **Cⁿ** only if runs 1 and 2 do not reproduce the failure: O1's `MpCnPped2Set` at w 1e−2, at order 2 first (the Bridge allows 2 or 3), with a projected time sent to the Bridge before launch if it is over 3 h.

"Reproduces the failure" means the run errors before T_stop, or its WRAP passes 1e6.

## Per-step log (one WRAPLOG line per accepted step, flushed)
- step, t, h;
- the centre mid(x) (x, y, p_x, p_y);
- per coordinate: the hull width of the set; the seed width Σⱼ|mid C|ᵢⱼ·2r0ⱼ; the dirt width wid((B·r)ᵢ); the max |rᵢ| of the r box;
- singular values (max, min) and condition number of mid(C) on the three live columns (r0 is zero in the other two), and of mid(B) (5 × 5), in double from the midpoints (descriptive);
- the step's Taylor remainder: max width of the set's `rem` (CAPD's DoubletonData, the remainder of the one-step map at the centre) and max width of the interval Jacobian `jacPhi`, which is what multiplies the box and feeds wrapping;
- the t6 range: x² − 1 + y² evaluated over the hull (interval);
- C1 also: max width of the derivative part D and of its remainder `jacRem`.
- Cⁿ: CAPD keeps its C0 r and B private, so its lines carry hull, seed (from mid of the first-order jet), exc = hull − seed and the jet widths per order, as A2's diag did. This is said again in the result.

**WRAP** is computed by the reader, not by the run: max over the four coordinates of hull width divided by 2 × the float cloud's max spread at the same t (4c46bc3's cloud_A.tsv for w 1e−2, cloud_B2.tsv for w 1e−3; linear interpolation on its 0.25 grid). It is ≈ 1 when the enclosure is as tight as the true set allows.

## Readings (fixed now; reader `wrap_read.py`)
- **WRAP thresholds:** for each run, the first t with WRAP > 10, > 100 and > 1e6, or "not reached".
- **Which part first:** at the first step where WRAP > 10 (or at the end if never), DIRT-LED if the max-coordinate dirt width exceeds the seed width there; SEED-LED if the seed width alone is > 10 × 2 × spread; otherwise MIXED. The first step where dirt width > seed width is reported too.
- **Remainder or wrapping:** the sum of the per-step `rem` widths up to WRAP > 10, against the dirt width there. REMAINDER-FED if the sum is ≥ 50% of the dirt width; WRAPPING-FED if ≤ 5%; otherwise MIXED.
- **Jets:** JETS MATTER if run 2 (or 3) reaches WRAP > 100 earlier than run 1 at the same w by more than 0.1 × T_stop, or fails while run 1 completes; JETS DO NOT MATTER if the WRAP > 100 times agree within 0.1 × T_stop (or none reaches 100); otherwise UNCLEAR.
- **Step control:** h collapses if h falls below 1e−2 × its median before the end; the t where h first falls below 0.1 × median is reported.
- Plot `wrap.png`: WRAP, the seed and dirt widths (and hull) and h against t, per run.

## Launch, cost and safety
- C0 is expected to take minutes per run (D3 check 3's C0 Pped2 pass at w 1e−4 took minutes). C1 is unknown; it is timed on run 1's pace before launch. Any run expected over 1 h is launched detached through tools/guarded_launch.sh (HEAD = launch hash, committed code, the binary by its build stamp), at nice ≥ 10, with per-step log writes. Over 3 h, the projection goes to the Bridge first.
- Pause only, no caps, no timeouts. Built with guard_build.sh (MPFR only).
- Outputs: `capd/dev_out/o1_wrap/`. Committed locally with a result section appended here; not pushed unless the Bridge says so.

## Amendment 1 (written 2026-12-08 ~22:00 IST, from the Bridge's addendum relaying Neon's reply, which Sumit liked)
State at the time of writing: the two MPFR C0 Pped2 runs of run 1 (w 1e−2 and 1e−3) were launched at 21:51:45 from 50cd7ff (PIDs 54971, 54997) before the addendum arrived; the w 1e−2 log was looked at while running (box widths in the tens and the step size falling below 0.02 near t ≈ 40.7). They are kept as the MPFR reference. Nothing below has run.

- **A. Double intervals first.** A second program, `capd/wrap_dbl.cpp`, is wrap_main with CAPD's double-interval types (IMap, IOdeSolver, ITimeMap, the double set types), the same orbit, spec, torder 15, tol 1e−14 and step control, and the same WRAPLOG line. Spec decimals are read as doubles (a ~1e−16 start offset; diagnostic only). It is built without the MPFR guard because it is not proof code. MPFR is used beyond the two runs already going only if the double dirt part shows flat rounding noise rather than growth. The double and MPFR C0 Pped2 logs are compared step by step as a check (same widths to a few digits until the end, or the difference is reported).
- **B. Set swap, everything else equal** (double, w 1e−2): C0 Pped2 vs C0 Rect2 vs C0 Tripleton; the same three at w 1e−3 too (seconds each). The Tripleton's B and r are not exposed as for the doubletons, so its dirt column is hull − seed. If the Cⁿ run (3) is needed: O1's Pped2 CnRect2Set vs CnRect2Set with the Rect2 policy. **Reading:** FRAME if Rect2 or Tripleton reaches T_stop (or stays below WRAP 100 to the end) where Pped2 fails or passes WRAP 1e6; NOT THE FRAME if all three fail or pass WRAP 1e6 within 0.1 × T_stop of each other; otherwise MIXED. The frame condition number (cond of mid B) is in every doubleton line.
- **C. Curvature of the true cloud (float, `o1_stretch.cpp`'s new mode `snap`).** The 621-point clouds of 4c46bc3 again, with every point's state saved at t = 40, 185 and t* (t* = the first t with WRAP > 100 in the double C0 Pped2 w 1e−2 run). At each t, a least-squares affine fit x ≈ c + A·z of the 4-D state on the initial offset z (the box coordinates t of u = u0 + C3·t). Reported: the max residual (max norm) against the cloud's max width, and the bending direction (the top eigenvector of the symmetric 3 × 3 quadratic coefficient matrix, from a quadratic fit of the residual's main component). **Reading:** FLAT if max residual ≤ 1% of the width (flat sets suffice; the problem is the frame or the step control); BENT if ≥ 10%; otherwise SOME.
- **D. Only if C reads BENT at t*:** 16 thin slices along the bending direction, each a C0 Pped2 double run of 1/16 of the box in that direction, against the unsliced run: the first t with WRAP > 100 of the worst slice (WRAP of a slice against the full cloud's spread / 16 along that direction is not defined, so the slice's hull is compared with 2 × the spread of the cloud points inside that slice).
- No abort at any width threshold; each run ends at its natural failure or at T_stop.

## Result (runs 2026-12-08 21:51–22:02 IST; code at 50cd7ff (wrap_main) and 225b38d (wrap_dbl, o1_stretch snap); one core each, nice 10; under 11 min of wall in all)
Correction to amendment 1's header: it was written at 21:53, not "~22:00". Outputs in `capd/dev_out/o1_wrap/`: the logs (`c0_{A,B2}.out` MPFR; `dbl_<set>_{A,B2}.out` double), `readings_dbl.out`, `readings_mpfr.out`, `curv.out`, `snap_{A,B2}.tsv`, `wrap.png` (double runs) and `wrap_mpfr.png`. The reader's width-tag detection was fixed before the final readings (the C1 file's suffix "_lane2" had been read as B2). The C1 run was run twice: once as an extra lane and once by the queued chain, with identical output.

| run (w) | WRAP > 10 | WRAP > 100 | WRAP > 1e6 | fails at (step) |
|---|---|---|---|---|
| C0 Pped2, double (1e−2) | 28.81 | 39.54 | 40.868 | 40.868 (387) |
| C0 Pped2, MPFR (1e−2) | 28.81 | 39.54 | 40.868 | 40.868 (387) |
| C0 Rect2 (1e−2) | 28.81 | 39.49 | 40.793 | 40.793 (387) |
| C0 Tripleton (1e−2) | 28.81 | 39.55 | 40.886 | 40.886 (387) |
| C1 Pped2 (1e−2) | 28.81 | 39.54 | 40.868 | 40.868 (387) |
| C0 Pped2, double (1e−3) | 55.44 | 139.19 | 158.207 | 158.207 (866) |
| C0 Pped2, MPFR (1e−3) | 55.44 | 139.19 | 158.207 | 158.207 (866) |
| C0 Rect2 (1e−3) | 51.69 | 67.31 | 133.708 | 133.708 (908) |
| C0 Tripleton (1e−3) | 55.44 | 135.50 | 154.073 | 154.073 (871) |

Every run ends with the same sqrt domain error as O1. Starting WRAP is 2.4 at w 1e−2 and 1.1 at w 1e−3.

- **Precision: not the cause.** Double and MPFR agree step for step: the same step count, the failure t to 1e−6, and widths to 3–4 digits. So only double runs were added (amendment A).
- **Frame: NOT THE FRAME** (amendment B, registered rule).
  - At w 1e−2 all three representations fail within 0.1 time units of each other.
  - At w 1e−3 they fail between t 133.7 and 158.2, within the 0.1 × T_stop bar. Pped2 does hold WRAP below 100 until 139, against Rect2's 67, but it does not save the run.
- **Jets: DO NOT MATTER.** C1 matches C0 Pped2 exactly. The Cⁿ run (3) was therefore not needed and not run.
- **Remainder or wrapping: WRAPPING-FED.** The step Taylor remainders sum to about 4e−13 by WRAP 10, about 1e−13 of the dirt.
  - What grows is the width of the interval Jacobian jacPhi over the current set: 1.44 at WRAP 10, 3.5e5 at the end (w 1e−2).
  - That width multiplies both C·r0 and B·r: a wider set gives a wider Jacobian, which gives a wider set.
- **Which part first (registered rule): mixed by set type.** C0 Pped2 (1e−2) reads SEED-LED; Rect2 and C1 (1e−2) and Pped2 (1e−3) read DIRT-LED; the Tripleton reads SEED-LED.
  - In every run the dirt exceeds the seed from the first steps (w 1e−2) or from t ≈ 33–37 (w 1e−3).
  - The seed means different things in different set types. In C1 the seed tracks the true width (4.97e−2 against 2 × spread 4.96e−2 at t 28.8) and the dirt carries all the excess. In the C0 sets the seed itself inflates, because C is a product of interval-Jacobian midpoints over a box that is too wide.
  - So the honest reading is one mechanism: the interval Jacobian over an over-wide set. It is not "seed first" or "dirt first".
- **Step control: reacts only at the end.**
  - h stays between about 0.5 and 1.5 until about the last 0.5 time units, then falls to 2.3e−7 within a few hundred steps.
  - That collapse is a symptom of the runaway, not its cause. The registered median of h is dominated by those end steps (5e−5); the "collapses" reading is YES at w 1e−2 and NO at w 1e−3 for the same reason.
- **Radicand:** the set's own hull keeps t6 ≥ 3.27 to the end. The sqrt error comes from the solver's one-step enclosure for the next step, which is wider than the set.
- **Curvature (amendment C): FLAT.**
  - The affine fit of the true cloud on its initial offset leaves 0.085% of the width at t* = 39.539 (w 1e−2), 0.090% at t 40 and 0.27% at t 185. At w 1e−3 the figures are ten times smaller.
  - The bending that exists is along β only, and is tiny.
  - So the slicing test (D) was not triggered.
- **Where:**
  - At w 1e−2, WRAP grows smoothly from about t 10 (2.4 → 10 at 28.8 → 100 at 39.5), then runs away over the last 1.3 time units. That is the first true-stretch hump, where ‖D²f‖ peaks (10.1 at t 34.75, 4c46bc3).
  - At w 1e−3, WRAP grows to about 80–150 by t ≈ 65–73, then falls back to about 25 by t ≈ 90 as the true set widens. It regrows from about t 100 and runs away at t 134–158, inside the second hump (true stretch rising to t 185).
  - A box 10× smaller survives about 4× longer, not to T_stop.
- **Plain words.** The true set is flat and modest, and precision, the frame and the jets each change nothing. The enclosure fails by self-feeding: the interval Jacobian is taken over the whole current set, so any excess width widens the next step's Jacobian, which widens the set again. This runs away in the curved stretches of the field (t 20–40, then t 100–158). The step control only notices at the end.
