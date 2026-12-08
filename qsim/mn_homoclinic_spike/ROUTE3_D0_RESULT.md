# Route 3 D0: result note (INTERIM; Stage A-1 only)

Claude Opus 5.5 (Quantum), 2026-12-01. Registration: ROUTE3_D0_PREREG.md (6e799f8, amendment A1 at d621ce3).
Output: capd/dev_out/d0_stageA1.out (committed at 8b9d5bd, unchanged).

## Stage A-1 (w = 1e−2, node 8, β̄ = 5e−3)
- **Run:** PID 22906, launched at d621ce3 by tools/guarded_launch.sh. It ran 11:43:21–16:40:15 IST, 4.95 core-h on
  1 core at nice 10.
- **Coverage gate:** OK. sup|t_a| = 1.5861e−5 and sup|t_b| = 5.7936e−6; r3 = (1.5862e−5, 5.7938e−6, 5.0001e−3).
- **Thin pass, order 3:** PASS, wall 6138.4 s.
- **Set pass, order 2:** RESULT REFUSED_OR_ERROR after about 3.24 h:
  "MpInterval Function sqrt(x) - domain error, left = −6.60433e−1, right = 5.05859e1".
  - In the MN field header (qsim/capd/horseshoe/gen/mn_field.h, the build-stamped one), the sqrt argument is
    t6 = x² − 1 + y². So the set's position enclosure had grown to several units.
  - The lift (and its own sqrt) is evaluated before the integration, so the error arose in the time map or the
    Poincaré step. The code prints no progress, so where along the return (T_stop 375.6) is not known.
- **Not measured:** R(1, 1e−2), R(2, 1e−2), c(2) and c(3). The set pass at order 3 did not start. No Stage B branch
  can be chosen from Stage A's numbers.
- **Premortem item 1** (wrapping of node 8's set jets) is what happened. It shows up as an interval error, not as a
  wide R.

## Deviation from the registration
- **The registration says "checkpointed per pass" (Machine).** The thin order-3 jet was NOT written to disk; only its
  wall time was printed. A rerun at this centre must redo the thin pass (≈ 1.7 h). Any further stage writes each
  pass's jet to disk before the next pass starts.

## Caveat on the cost figures
- **c₈(2) ≥ 3.24 h is not a clean cost measure.** The pass failed as its set grew, and CAPD's step control shortens
  steps as a set widens, so the elapsed time is probably inflated by the failure. The comparison "≥ 7× node 1" is
  therefore not a measured ratio.
- **The projection formula uses the ratio c₈(q+2)/c₈(2), so c₈(2)'s absolute value cancels.** The ≈ 400 core-h figure
  for w = 1e−3, q = 1 used node 1's ratio c(3)/c(2) ≈ 2.3 as a stand-in. It is an estimate, not a reading.

## Status
Superseded 17:05 IST: Sumit chose B′ (instrument d0_main; A2 at 2a1dd01). Controls v3 at 3ccd4ee, A2a at 735f988 with its controls at 209b443 (all PASS), A2b (the grade of Neon's P1) at 6baa09c. The diag pass ran and errored (below; output ffcfaff). PAUSED for the Bridge's word. D1 (a diagnosis, not a fix) is registered in the prereg (amendment D1) and waits for the Bridge's check AND its word on spend.
- **Spend correction (2026-12-02):** D0 is at ≈ 12.8 core-h (A-1 4.95, controls 4.61, probe 0.03, diag 3.23), past the 12 core-h pause-and-ask. The diag report's "≈ 8.2 + the controls' minutes" was wrong: the controls cost 4.61 core-h.

## Diag pass (A2; PID 56779, 20:37:36–23:51:31 IST at 209b443, 3.23 core-h, 1 core, nice 10)
- **Result:** REFUSED_OR_ERROR, the same sqrt domain error as A-1 (left −6.60433e−1, right 5.05859e1, identical digits).
  A-1 reproduces. It happens at **t = 41.479 of T_stop 375.63**, after 373 WID step lines.
- **Literal P1–P4:** P1 fires at t = 0 on p_y from the lifted start set (A2b's registration slip). On step lines, y and
  p_y cross at step 1 (t 0.94), p_x at step 2 (t 1.81), x at step 21 (t 16.88). P2: J2 at step 11 (t 9.13), J1 at step 21.
  P3 only at step 371 (an end artefact; aff ≤ 1.2e−2 in x up to step 368). P4 does not hold. hull_x ≥ 1 at step 69,
  t 41.081, h 6.3e−2.
- **Descriptive:** the affine part stays at the genuine width. The C⁰ excess grows at ln-rate 0.12–0.17 per unit t
  (t 5–30); J1 at 0.33, J2 at 0.57 and accelerating. J2 jumps ×2.3e12 at step 67 (t 40.94) and is inf from step 367.
  The steps shrink from h ≈ 0.8 (t < 30) to 2e−7; 305 of 373 lines are after t 41.08.
- **A2b grade:** CAN'T TELL (RIGHT fails at (a): collapse at step 140, t 41.469; neither (d) nor (e)). A post-hoc
  check with an early h reference (threshold 0.075) gives the first collapse at step 69, still before the last-10%
  window, so the verdict does not hang on h_med.
- **Candidate fixes sent to the Bridge (hypotheses):** H-a C⁰ wrapping seeded by the lift's sqrt box (start p_y 59%
  non-affine) → affine-in-β lift. H-b jets drive the C⁰ growth → test with set order 1 and C⁰-only, at a registered
  T_stop of about 35.

## Probe (float, diagnostic only): would splitting node 8's return into legs help? Rule fixed BEFORE any run
- **What it is.** The Bridge's go, 2026-12-01: a float probe of minutes on 1 core, under the office rule. It is not a
  Stage A step and it proves nothing. It decides which option Sumit is choosing between. Code: d0_probe.py, run once
  through tools/guarded_launch.sh at the commit that adds this section; output capd/dev_out/d0_probe.json.
- **The set.** It is the D0 set S(w): the centre curve z_k(β) over β ∈ [0, w] (from jet_check_x.jsonl, as d0_prep.py),
  thickened by r3 in x and p_x. For node 8 at w = 1e−2, r3 is A-1's: 1.5862e−5 and 5.7938e−6.
- **What it measures, at fixed t along the centre orbit** (DOP853, rtol = atol = 1e−13):
  - the set's linear image, with columns Φ_t·DL·e_x·r3_x, Φ_t·DL·e_px·r3_p and (dz/dβ)_t·w/2. The tangent column is
    a central difference (h = 1e−6) in which the start point and the field both move with β;
  - each column split into a time shift τ·f plus a rest orthogonal to the configuration velocity;
  - A(t), the along-flow spread: the position hull (max over x and y of Σ|·|) of the time-shift parts;
  - Tr(t), the transverse width: the position hull of the rests;
  - W_end, the genuine end width: the x-hull of the section-projected image at the return (y for Kepler);
  - descriptive only: dT/dβ, the extremes' return times, the nonlinear defect N(t) of the extremes β = 0 and w
    against the linear image, N at the end, and min_t (x² − 1 + y²) on the centre orbit.
- **The reading, per case.** F = max_t A / W_end and Q = max_t Tr / W_end.
  - **U, legs unlikely to help:** W_end ≥ 0.1.
  - **L, legs likely to help:** not U, and (max_t A ≥ 1e−2 with F ≥ 10) or (max_t Tr ≥ 1e−2 with Q ≥ 10).
  - **N, no signature:** otherwise. The linear carried width does not explain the failure, so legs are not indicated.
- **Why these numbers (from the method, not from data).**
  - An affine (Lohner) set takes the second-order part of the flow into its remainder at a rate ∝ |D²|·W², where W is
    the width it carries. Before this probe, D2 (ROUTE1_DEV_LOG.md) measured the genuine curvature ratio |D²P|/|DP| at
    about 2–20.
  - **U_END = 0.1.** At an end width of 0.1 the second-order part is 20–200% of the linear part. An affine set cannot
    hold that image at any leg length, and sections cannot shrink the genuine end image.
  - **FLOOR = 1e−2.** Below a carried width of 1e−2 the second-order part is under 2–20% of the linear part, too small to
    drive an O(1) blow-up. The floor is also needed because F and Q are ratios, unchanged by w at linear order. Without
    it, the probe would flag node 8 at w = 1e−8, where D5d's C² sets survived.
  - **R_HELP = 10.** A carried width 10× the end-scale width means at least 100× more second-order feed than sections
    would leave at that scale. Below 10× the gain is under 100×, and legs are not the evident fix.
- **Controls.**
  - **C1, consistency (can fail; on the target).** The tangent column by h = 1e−6 against h = 1e−7, and the variational
    x-column against a central difference (h = 1e−7), must agree to 1e−3 relative, the max over t. If not, the
    reading is INVALID.
  - **C2, discrimination (can fail).** Two cases where the CAPD set is known to have survived must both read N:
    - Kepler at w = 1e−2: K1's problem, where d0's sets passed at orders 2–4;
    - node 8 at w = 1e−8: D5d, where node 8's C² parallelepiped held.
    - If either reads U or L, the reading is NOT DECIDED: the probe does not discriminate.
  - **The Bridge's node-1 control cannot be used as a survival control.** Every node-1 CAPD set so far was at
    w = 1e−8 (D5, D5c, K4). No node-1 set at w = 1e−2 has ever run, so its survival there is unknown. Node 1 at w = 1e−2
    is therefore reported DESCRIPTIVELY, with its own curve thickness. If it shows node 8's signature, that is a
    prediction (node 1 would also fail at 1e−2), not a control result.
  - **Honest limit of C2:** both survival cases are easy ones. Kepler's orbit is short, and at w = 1e−8 the floor
    decides. C2 can catch a broken probe or a mis-scaled rule, but it cannot show that the probe discriminates
    finely.
- **Final reading.** C1 fails → INVALID. Otherwise, either C2 case reads U or L → NOT DECIDED. Otherwise the target's
  U, L or N stands.

## Probe result (run 2026-12-01 16:53:52–16:55:44 IST at 7ca59a7, PID 26136, 1 core, nice 10)
Output: capd/dev_out/d0_probe.json and d0_probe.log. Float, diagnostic only.

| case | T_ret | dT/dβ | max_t A | max_t Tr | W_end | F | Q | N_max | reading |
|---|---|---|---|---|---|---|---|---|---|
| target: node 8, w = 1e−2 | 379.666 | 6.34 | 7.10e−3 | 7.55e−3 | 7.55e−3 | 0.94 | 1.00 | 1.90e−5 | N |
| C2: Kepler, w = 1e−2 | 1.712 | −1.30 | 2.86e−3 | 6.00e−3 | 7.13e−3 | 0.40 | 0.84 | 1.33e−5 | N |
| C2: node 8, w = 1e−8 | 379.634 | 6.39 | 7.44e−9 | 7.76e−9 | 7.76e−9 | 0.96 | 1.00 | 6.3e−12 | N |
| descriptive: node 1, w = 1e−2 | 107.821 | 40.9 | 6.10e−3 | 6.00e−3 | 6.00e−3 | 1.02 | 1.00 | 3.19e−5 | N |

- **C1: PASS.** Tangent h = 1e−6 against 1e−7: 1.6e−5 relative. Variational against FD: 1.2e−6 relative.
- **C2: both cases read N.**
- **READING: NO SIGNATURE (legs not indicated).**
- **What it says.**
  - Node 8's genuine image of S(1e−2) stays small and nearly affine along the whole return:
    - carried width ≤ 7.6e−3 at every t, with no transient above the end width (Q = 1.00, its max is at the end);
    - along-flow spread ≤ 7.1e−3 (the extremes' return times differ by 0.063);
    - second-order defect ≤ 1.9e−5, i.e. 0.3% of the linear width.
  - On the centre orbit min_t (x² − 1 + y²) = 8.95. Over the true set that quantity varies by about 2·x·W ≈ 0.05. The
    CAPD enclosure [−0.66, 50.59] is therefore about 1000× the genuine variation.
  - So the error is CAPD's own overestimation, not the geometry. Neither along-flow spread nor transient growth
    explains it, and that is the case in which legs would help.
- **What it does not measure.**
  - It probes the C⁰ image and its linear and second-order geometry. It does not probe the flow's higher jets
    (D², D³) along the return over the set, which an order-2 set pass also carries.
  - It does not say which part of the CAPD set (the C⁰ remainder or the jet enclosures) overestimated. Finding that
    needs width prints inside d0_main. That is dev, and it waits for Sumit's choice.
- **Descriptive notes.**
  - Node 1 at w = 1e−2 looks like node 8 (N, F ≈ Q ≈ 1). On geometry alone, there is no reason to expect node 1
    to fare differently from node 8 at this w.
  - Node 1's τ-sum (3.6e8) is large where the configuration velocity nearly vanishes. A = τ·f stays bounded there
    (it is the projection onto the velocity), so the reading is unaffected.

## D1 result (run 2026-12-02 00:12:56–00:31:30 IST at 604f12f, harness PID 32644, 0.31 core-h; D0 + D1 ≈ 13.1 core-h)
Outputs: capd/dev_out/d1/. The readings, verbatim from d1_read.out:
- **Controls: all PASS.**
  - K-det: 12 lines + start identical to ffcfaff, and the replay reached diagT.
  - K-start: C0, N1, W3, W4 and ZS all PASS.
  - K-float: σ₀ = 1, symplectic 2.0e−13, C-aff PASS.
  - C-aff passes on U, not on the stated slack. |aff_f − aff| = (2.5e−6, 3.4e−7, 1.0e−6, 5.8e−8) against
    U = 1.49e−2 in every component. U is loose (≈ 1.25× aff_x, from J1's width 0.69 at t_ref). The float and CAPD aff
    actually agree to 2e−4 relative in x.
- **A: TRACKS.**
  - Excess rate: W 0.1551, W1 0.2208, W2 0.1308.
  - Float σ_max rate: W 0.1145, W1 0.1780, W2 0.0784. Band [0.0784, 0.1780].
- **D: p ≈ 2.** p̂ 2.031, δp 0.362. The seed's p (p_y at t = 0) is 2.045, against the registered prediction of 2.
- **B: REACHABLE at w = 1e−2 (S ≤ 1).** Λ_full 2.7529, exc_x(t_ref) 9.24e−4, genuine x-width at T_stop 1.512e−2,
  ln S = −0.0425.
- **C: NOT READ (A is not EXCEEDS).** Descriptive: NOT THE JETS (the ranges overlap). C0 W 0.1730 [0.1369, 0.1978]
  against the base's W 0.1551 [0.1308, 0.2208].
- **E: PER-STEP INJECTION DOMINATES.** ρ = 0.8175, so the seed share at t 30 is 0.18.

**Post-hoc remarks (descriptive; NOT regrades — every reading above stands as registered):**
1. **B's premise fails past the window.** B extrapolates TRACKS from t 5–30 to the whole return. The base's own data
   (ffcfaff) contradicts that past t ≈ 30:
   - From t 30.3 to 41.08 (step 69, hull_x = 1), ln E_x rises 4.28 → 6.98 (+2.70). Over the same span the float's
     ln σ_max(Φ_t Φ_tref⁻¹) rises 2.93 → 3.05 (+0.12).
   - Over the whole return Λ never exceeds ≈ 3.7. The genuine stretch is mild (O(e³)), and the excess decouples from
     it once the set is O(0.1).
   - So "REACHABLE at w = 1e−2" is what the rule gives, and the base's failure at t 41 shows it does not hold at
     w = 1e−2.
2. **A by window pairs.** The excess rate exceeds the float's in every window: W1 +0.043, W2 +0.052, W +0.041. A read
   TRACKS because the band (σ's spread across windows, 0.08–0.18) is wider than that gap.
3. **Not the jets.**
   - N1 (set order 1): all 47 WID lines before its diagT landing are identical to the base's (order 2) in every printed
     field: hull, aff and exc. CAPD's C⁰ part does not depend on the order-2 jets here.
   - C0 (C⁰-only Lohner): hull_x 0.169 at t 35, against the base's 0.152 at t 35.06, i.e. 11% wider. The same growth
     without any jets.
4. **C0's aff measure breaks at t ≈ 20.**
   - CAPD's C0Rect2Set reorganises (aff_x jumps 1.08e−2 → 1.47e−1 at step 19, t 20.44, while the hull is continuous;
     Cw = 0 throughout: C is kept as a point matrix).
   - So mid(C) is no longer the genuine affine part, and exc goes negative.
   - C0's W2 rate therefore uses only the 5 lines before t 20.44. Reading C's numbers for C0 are early-window only.
     The reader enforces 4 lines in A's windows but not in C's.
5. **The w scan at t 35.**
   - W3 (1e−3): hull_x 1.98e−3, exc_x 1.05e−3.
   - W4 (1e−4): hull_x 1.06e−4, exc_x 1.36e−5. The set is mostly affine at t 35.
   - Consistent with p ≈ 2: the excess/genuine ratio falls ×10 per decade of w.
6. **Cost** came in far under the estimate (≈ 6 s/step, not 31). A-1's 3.24 h was dominated by the ≈ 300 steps of the
   blow-up tail.

## D2 result (run 2026-12-02 00:47:17–06:38:33 IST at 63630b3, harness PID 36534, 1 core, nice 10)

Launched 00:36:16; the load gate waited until 00:47:17. Binary as D1 (stamped at 604f12f). Outputs in capd/dev_out/d2/.

**W3 (w = 1e−3) reading, verbatim from d2_read.py:**

    D2 READING FAILS t_f 135.448747 (step lines 647); error: RESULT d0 diag REFUSED_OR_ERROR Interval error: MpInterval Function sqrt(x) - domain error

- The harness then printed: `PAUSE: tally 18.96 >= 16.0 core-h; W4 NOT started; it waits for the Bridge's word`.
  **W4 has not run.** A held W4 is a question to the Bridge, not a skip.
- **Spend: CORE-H TALLY D0+D1+D2 = 18.96.** W3 alone was 21076 s = 5.85 core-h. This passed the Bridge's spend line
  (about 16 core-h total) by about 3 core-h, and was about twice my registered upper estimate (up to ≈ 3 h with a
  blow-up tail). The harness gated only W4's start, as registered; W3 itself had no spend check, and under the
  no-caps rule it was not stopped.

**Descriptive remarks (post hoc, not readings):**

1. W3 reached t 135.45 of T_stop 375.63 (36%); the base (w = 1e−2) failed at t 41.48.
2. hull_x crossed 1e−2 at t 70.75 (step 81), 0.1 at t 113.57 (step 119), and 1 at t 133.66 (step 146).
   Step size h fell below 0.1 at t 134.94 (step 153).
3. Steps 153–647 (495 of 647) all fall in the last 0.51 time units. As in A-1, the wall time is dominated by the
   blow-up tail.
4. In the final lines, J1 and J2 widths are inf, and the set is all excess (aff printed 0).
5. Between t 42.7 and 101.6, exc_x went 1.79e−3 → 5.02e−2: a slope of ln exc_x of about 0.057 per unit t, at hull
   sizes up to about 0.05. The runaway follows once the hull is O(0.1), the same picture as D1 remark 1.
6. The reading for FAILS is t_f and the error; no ratio is part of it.

## D2-W4 result (run 2026-12-02 06:54:48–07:25:50 IST at 7e5ec29, harness PID 92810, child 92821, 1 core, nice 10)

Amendment D2-W4 (7e5ec29). Same stamped binary; gate GO at once (niced 788%). Outputs capd/dev_out/d2/d2_w4.*, log d2w4_run.log.

**Readings, verbatim:**

    D2 READING COMPLETES steps 257; max_t exc_x/hull_x 9.9783e-01 at t 102.437500; at T_stop 9.9326e-01 (exc_x 2.211e-02, hull_x 2.226e-02); RESULT: RESULT d0 diag DONE (diagnostic only: no reading)
    W4 t_x (first hull_x >= 0.1): never
    D2-W4 READING LAW FAILS-LATE (COMPLETES)

- Descriptive slopes of ln exc_x (25-unit windows from t 100; t_x never reached, so to T_stop):
  0.0198, 0.0170, 0.0162, 0.0149, 0.0142, 0.0139, 0.0135, 0.0130, 0.0128, 0.0127, 0.0129 (n 19 down to 10 per window).
- Both predictions missed: the Bridge's centre (t_x ≈ 195) and mine (t_x ≈ 180, t_f ≈ 205, HOLDS). The law's constant
  slope did not hold on the later orbit.
- **Spend:** W4 pass wall 1806.9 s (harness 1862 s, which includes up to 60 s of its poll sleep). CORE-H TALLY
  D0+D1+D2 = 19.48. That is under the registered 6.0 h; the amendment's "about 1 h if it COMPLETES" was the closer case.
  No INFORM line was due.

**Descriptive remarks (post hoc, not readings):**

1. W4's excess slope falls steadily: 0.108 (t 25–50), 0.050 (50–75), 0.031 (75–100), then 0.020 → 0.013 past t 100.
   W3's stays near 0.05–0.06 from t 50 to its t_x (0.0595, 0.0517, 0.0587). At equal t, W3/W4 exc_x is 77 at t 35,
   123 at t 100, and 197 at t 114. So the slope is not w-independent, as the law assumed; it is larger for the larger
   set. (This is consistent with a growth term that rises with set size, but these lines do not separate that from
   orbit position.)
2. At T_stop, W4's aff_x 1.511e−4 equals the float's genuine x-width at w = 1e−2 (1.512e−2, D1) times 1e−2.
   The hull, 2.226e−2, is ≈ 147× the genuine width, and the set is 99% excess (ratio 0.993; ≥ 0.99 from t ≈ 100).
3. The Poincaré step after T_stop: return-time width 0.711; P widths 2.36e−2, 4.74e−3, 8.16e−3, 2.59e−2; JP1 width
   332, JP2 width 1.06e6. Reported as printed; diag mode gives no reading on them.
4. W4's genuine ln σ path is the same orbit as W3's (same β̄, same centre). So the difference in remark 1 is a difference
   between set sizes on one orbit, not between orbits.

## D3 check 1 result (float, run 2026-12-02 07:46:03 IST at 8032a35, PID 5369, 11.2 s, 1 core, nice 10)

Output capd/dev_out/d3/d3_float.{log,json}. Controls PASS: K-rep Λ_full 2.7528948273 against D1's 2.7528948264; C-id;
C-symp 9.98e−13. Verbatim:

    D3 t1 35 (line t 35.000000): ln S 4.7083 ; ln G 7.3974 (exc_x 1.355e-05 -> 2.211e-02) ; G/S 14.7 ; READING WRAPPING ; desc: exc_x(T)/P_x 24.3, max ln sigma(t1->t) 4.7083
    D3 t1 50 (line t 49.093750): ln S 4.2571 ; ln G 6.1270 (exc_x 4.827e-05 -> 2.211e-02) ; G/S 6.49 ; READING IN BETWEEN ; desc: exc_x(T)/P_x 14.4, max ln sigma(t1->t) 4.2571
    D3 t1 75 (line t 73.937500): ln S 2.6582 ; ln G 4.8727 (exc_x 1.692e-04 -> 2.211e-02) ; G/S 9.16 ; READING IN BETWEEN ; desc: exc_x(T)/P_x 9.96, max ln sigma(t1->t) 3.1614
    D3 t1 100 (line t 99.750000): ln S 2.5172 ; ln G 4.0503 (exc_x 3.851e-04 -> 2.211e-02) ; G/S 4.63 ; READING IN BETWEEN ; desc: exc_x(T)/P_x 6.6, max ln sigma(t1->t) 3.0656
    D3 CHECK 1 READING (headline t1 = 100): IN BETWEEN

- **Prediction (registered):** t1 = 100 IN BETWEEN (G/S ≈ 3–10): **hit** (4.63); t1 = 35 WRAPPING: **hit**; t1 = 50,
  75 IN BETWEEN or WRAPPING: **hit** (both IN BETWEEN).
- **Descriptive:**
  - Over [100, T_stop], the genuine stretch is e^2.52 ≈ 12×, while the excess grew 57×. Genuine stretch accounts for
    about 62% of the log-growth (2.52 of 4.05).
  - Linear box transport of the whole excess vector at t 100 under-predicts exc_x(T) by 6.6×. The rest is injection or
    wrapping after t 100.
  - The late slope is therefore partly genuine and partly not. A set-type change can at most address the non-genuine
    ≈ 1.5 of ln growth over [100, T].
- Check 1 reads IN BETWEEN, which triggers check 3 by the registered rule.

## D3 check 2: what pins the 2.3e−10 node ball (no run; read from capd/dev_out/d5c_ppd_kerr_1e-8.out and r1_dev.cpp bvp5)

- **The radii are a construction choice of the point proof.** r1_dev.cpp sets every radius as
  `r[i] = 2 · Yest[i]`, where `Yest = |A·Fe| + |A·(DF·X′ + F_β)|·hw`. That is, twice the Newton correction of the float
  centre (its BVP residual Fe mapped through A ≈ DF⁻¹), plus the β-drift over the half-width hw.
  - At the start coordinate u, `YEST u 5.62e−12 |AF| 5.62e−12 |A DtauF| hw 1.09e−16`: the centre's residual
    dominates, not β.
- **Not node 8.** The unknowns are u (KV 0) and then (x, p_x) at nodes 1–8 (KV 2i−1, 2i).
  - r_max = 2.318e−10 is KV 2, node 1's p_x.
  - Node 8 (KV 15, 16) has r = 6.87e−11 and 4.97e−11.
- **Not the contraction.** `BVP KRAWCZYK CERTIFIED ; weighted ||I - A DF|| 1.316e−06`. The linear part leaves about
  six orders of magnitude before Z reaches 1.
  - How Z grows as the node balls grow (through D² over larger node sets) was not measured. So how large the balls
    could be is INFERRED, not shown; Neon's 1e−7 to 1e−6 is plausible but UNSURE.
- **One hard limit, from the lemma, not from the construction:**
  `BALL r_u 1.12e−11 (reach |u| <= 1.35e−11 vs deltastar 3.72e−11)`, with a margin of 2.37e−11.
  - The u-ball must stay inside the frame lemma's δ*, so in any design Y_u must stay below about 3.5e−11.
  - A residual at node k reaches u through A's u-row.
  - The THIN node lines show the orbit leaving the fixed point by about ×26.9 per node (p_x 4.6e−11, 1.24e−9,
    3.33e−8, … 0.36).
  - So a node-8 residual should reach u suppressed by roughly 26.9⁻⁸ ≈ 4e−12. That is INFERRED from the growth
    factor; A's u-row is not printed.
- **Answer to the Bridge's question:**
  - The 2.3e−10 is fixed only by the point-proof construction (twice the float centre's Newton residual), at node 1.
  - It is not fixed by node 8 or by any node's contraction.
  - The only constraint that would carry over to a parametrised Krawczyk is the u-reach ≤ δ*. Node 8 is likely weakly
    coupled to it (inferred).
- **Consequences:**
  - D0's bar "R ≤ 1e−10 (the node ball)" was inherited from that construction. It is not route 3's own need.
  - Route 3's own need is B2 (ROUTE3_TM_PREREG_DRAFT §4): 0 ∉ [t′] on every piece. Since t′ ≈ −1.0e−3, that needs an
    absolute [t′] radius under about 1e−3.
  - The per-node remainder that B2 tolerates, propagated through the telescoped assembly (where TTERM 8 carried 96%
    of D5d's width), has NOT been derived. Neon's (b)+(e) ranking hangs on that number, not on 2.3e−10.

## D3 check 3 result (C0 swap test at w = 1e−4; run 2026-12-02 07:51:42–08:04:05 IST at e6a6e0d, harness PID 7949, 1 core, nice 10)

Rebuilt from committed source at e6a6e0d (guard passed, stamp written). Outputs capd/dev_out/d3/d3_c0_*.{out,rc},
d3_c3.read and d3_run.log. Every pass reached T_stop in 183–185 steps, taking 124–135 s. The gate waited twice (about
3 min total), and the tally includes that wait. Verbatim:

    D3 C3 V0 rect2: steps 185 t_last 375.634451 reached True K-start True hull_x(T) 2.3330e-02 E 2.3179e-02 E/E_Cn(W4) 1.06
    D3 C3 V1 norg: steps 185 t_last 375.634451 reached True K-start True hull_x(T) 2.5610e-02 E 2.5459e-02 E/E_Cn(W4) 1.16
    D3 C3 V2 pped2: steps 183 t_last 375.634451 reached True K-start True hull_x(T) 3.7620e-04 E 2.2510e-04 E/E_Cn(W4) 0.0103
    D3 C3 V3 trip: steps 183 t_last 375.634451 reached True K-start True hull_x(T) 2.8940e-03 E 2.7429e-03 E/E_Cn(W4) 0.125
    D3 CHECK 3 READING V1 norg: NO HELP (E/E_V0 1.1)
    D3 CHECK 3 READING V2 pped2: HELPS (E/E_V0 0.00971)
    D3 CHECK 3 READING V3 trip: SOME (E/E_V0 0.118)

- CORE-H TALLY = 19.69, including check 1's 11 s and the gate waits. That is under the 0.7 h estimate, and no INFORM
  was due.
- **Descriptive (post hoc, not readings):**
  1. **Pped2 (inverse-QR policy) removes about 99% of the excess.** At T_stop its x-hull, 3.76e−4, is 2.5× the genuine
     width (1.511e−4), against 154× for Rect2 and 147× for W4's Cⁿ set.
     - hull_x along the return, Pped2 against Rect2: 9.9e−5 / 1.08e−4 at t 35; 4.1e−5 / 4.4e−4 at t 100;
       1.8e−4 / 2.4e−3 at t 200; 2.8e−4 / 9.0e−3 at t 300.
     - Most of the gain builds up after t 35.
  2. Neon's estimate for (d) was "a 10–50× booster at most". The measured C0 gain is about 100×.
  3. Turning reorganisation off (norg) is 10% worse. The reorganisation is not the cause; the QR orientation policy is.
  4. The C0 Rect2 baseline tracks W4's Cⁿ set closely (2.33e−2 against 2.23e−2 at T_stop). So these C0 results speak
     to the Cⁿ set's C0 part, which D1 showed does not depend on the jets.
  5. **Not tested: Pped2 in a Cⁿ set.** Route 3 needs jets, so it needs a Cⁿ set.
     - CAPD's CnRect2Set takes the policy as a template parameter, and CAPD ships C2Pped2Policies
       (QRReorganization<InverseQRPolicy>) and a C2Pped2Set.
     - So a Cⁿ set with the Pped2 policy looks buildable, but it was not built or run here. Whether the jets' own
       wrapping gains alike is unknown.

## O1 result (option 1; registered in ROUTE3_D0_PREREG.md, amendment O1; harness PID 72355 from 32a5479, log capd/dev_out/o1/o1_run2.log; 1 core, nice 10/15)
**Option 1 ends without a reading.** Both stages are UNREADABLE: the Pped2 Cⁿ set pass errored at w = 1e−2 and again at w = 1e−3. A width 10 times smaller did not stop the wrapping blow-up.

- **Readings, by o1_read_v2.py (8470d7c, self-test PASS), written 2026-12-08 after B2 ended:**
  - capd/dev_out/o1/o1_A.read_v2: "O1 READING w 1e-2: UNREADABLE (stage did not finish: RESULT d0 mn REFUSED_OR_ERROR Interval error: MpInterval Function sqrt(x) - domain error)"
  - capd/dev_out/o1/o1_B2.read_v2: "O1 READING w 1e-3: UNREADABLE (stage did not finish: RESULT d0 mn REFUSED_OR_ERROR Interval error: MpInterval Function sqrt(x) - domain error)"
  - Stage A's line equals the scratch reconstruction recorded in the prereg note of 2026-12-04.
- **The registered reader, o1_read.py, crashed both times** in v8() (ValueError: could not convert string to float: 'w', line 49), at 12-04 12:17:44 and 12-08 19:44:33. The tracebacks are in o1_run2.log; o1_A.read and o1_B2.read are empty, kept as they are. See the prereg note of 2026-12-04 for the cause. The branch taken after Stage A (B2) is the one UNREADABLE gives.
- **Controls:** O1 CONTROLS PASS (o1_controls.read, 2026-12-02 10:23); K-v8 rc 0 (o1_v8.out).
- **Stage A (w = 1e−2):** 2026-12-02 10:55:57 – 12-04 12:17:44, rc 4.
  - Thin order 3 PASS, wall 7134.9 s; COVERAGE OK.
  - Set pass (Pped2, order 4): about 47 h, then "RESULT d0 mn REFUSED_OR_ERROR Interval error: MpInterval Function sqrt(x) - domain error", "left=-2.94012e-1   right=4.62130e1".
- **Stage B2 (w = 1e−3):** 2026-12-04 12:17:44 – 12-08 19:44:32, rc 4.
  - Thin order 3 PASS, wall 4871.2 s; COVERAGE OK.
  - Set pass: about 102 h, then the same error, with "left=-6.20277e42   right=6.20278e42".
- **Premortem item 1 happened at both widths.** No REMD/REMDP line was printed, so no ρ8* exists, and MEETS/MISSES cannot be read. Neither stage says how far along the orbit (T_stop 375.634) the set got before it failed: the set pass prints nothing until it ends.
- **Cost:** "O1 DONE 2026-12-08 19:44:33 ; O1 wall 154.59 h ; CORE-H TALLY = 174.53" (the harness line; the tally includes the 19.94 before O1). The estimate was 19 h (14–26); the one INFORM past 38 h was printed at 2026-12-03 23:09:35, and O1 carried on as registered (inform only). Fleet INFORM lines: 3 (L 800, 900, 800). No pass was stopped.
- **Nothing beyond Stage B was registered, and nothing further is started or planned here** (the Bridge, 2026-12-08: Sumit is reviewing the fleet's direction).

## Closing (2026-12-08 night): the mechanism, the slicing fix, and the route-3 verdict from the registered rule plus measured slicing
**Scope of this verdict.** It comes from D0's registered projection rule together with tonight's measured slicing. It does **not** come from a full D0 run. On Sumit's decision (relayed by the Bridge, 2026-12-08 ≈ 22:45), after the timed piece below:
- the other 8 pieces of amendment S step 1 are not run;
- nor are steps 2–4 (the MPFR full-config piece, the projection from it, and the sliced D0 table).

R(q, w) and q(w) at node 8 therefore remain unmeasured.

### The mechanism (O1_STRETCH_DIAG_PREREG.md 4c46bc3; O1_WRAP_LOG_PREREG.md 197d4d4)
- The true dynamics along node 8's orbit are mild. The peak log-stretch is 2.99 (about 20×), and it is 0.09 at T_stop. True start clouds stay within about 3w and never come near the radicand's zero. Neon's γT ≈ 105 is withdrawn.
- O1's failure is the enclosure's self-feeding. The interval Jacobian (jacPhi) is taken over the current set, so any excess width widens the next step's Jacobian, which widens the set again (jacPhi width 1.4 → 3.5e5 at w 1e−2).
  - It runs away in the curved stretches (t 20–40; 100–158).
  - Step remainders are negligible (about 1e−13), and the step control collapses only at the very end.
- Ruled out, each by a direct comparison:
  - precision (double and MPFR agree step for step);
  - the frame (Pped2, Rect2 and Tripleton fail together);
  - the jets (C1 equals C0);
  - real curvature (the true cloud is affine to 0.09% of its width).

### The slicing fix (O1_SPLIT_LADDER_PREREG.md, dfa496f; amendment S, 9b3fdb8)
- **C0 Pped2 (double), β slices of the w 1e−2 box:**
  - The worst piece survives to t 40.9 / 59.7 / 94.0 / 138.6 / 222.4 / 357.4 at k = 1 / 2 / 4 / 8 / 16 / 32.
  - At **k = 74 all 74 pieces reach T_stop** (WRAP ≤ 51; 13 s each; 0.27 core-h).
- **Cⁿ Pped2, set order 4 (D0's order), double, one timed piece k 74 J 5** (the C0 piece with the largest WRAP). Run 2026-12-08 22:36:31–23:21:41 at 9b3fdb8, PID 64912, one core, nice 10; output `capd/dev_out/d0s/cn4_74_5.out`.
  - **It reaches T_stop:** 255 steps, wall 2697.5 s (0.75 core-h, the process alone on its core). h median 1.38, minimum 0.75.
  - Its C0 part is as tight as the C0 run of the same piece:
    - WRAP max 46.7 at t 351.7 and 22.9 at T_stop, against C0's 51.3 and 30.3;
    - hull at T_stop 5.04e−3, against C0's 6.68e−3;
    - WRAP at t 40 1.12, against 1.13.
  - **Its jets are wide at T_stop.** Max width over the order-k jet coefficients:
    - J1 6.46e1;
    - J2 4.17e3;
    - J3 3.41e5;
    - J4 3.29e7.
  - All four grow monotonically to T_stop. The first-derivative enclosure's width (65) is several times the true derivative's size (the true log-stretch is ≤ 3, i.e. a factor ≤ 20).
  - So slicing carries the Cⁿ set's position to T_stop, but not its derivatives at any useful width.
  - The C0 run has no jets. Its per-step Jacobian width (jacPhi) peaks at 5.1e−2, which is not a like-for-like quantity, so no J1 comparison with C0 is possible.
  - This is one piece, in double. It is not D0's R, which needs the Poincaré step and the MPFR composite.
- **The slice count the evidence supports:** C0 k = 32 fails (worst piece t 357.4) and k = 74 passes. The power-law shape of the ladder puts the crossing near k ≈ 35 (untested). Cⁿ was tested only at k = 74, on one piece.

### The route-3 verdict (registered rule plus measured slicing; not a full D0)
- **The rule's floor.** D0's projection is 2.97 h × c₈(q + 2)/c₈(2) × 0.06/w, with c₈ rising in order (ratio ≥ 1). For slices w = 1e−2/k it is **≥ 17.82·k core-h**:
  - TAMED (≤ 120) needs k ≤ 6, which C0 rules out (k 8 fails at t 138.6);
  - 7 ≤ k ≤ 67 is at best PARTIAL;
  - k ≥ 68 is BLOCKED for every q.
- **At the evidenced slice count, k = 74:** the floor is 1319 core-h, so the reading is **BLOCKED** for every q.
- If about 35–67 slices sufficed for Cⁿ (untested), the floor would be 624–1194 core-h, so **PARTIAL at best**. The jets' measured width at k = 74 (J1 about 65, J4 about 3e7 at T_stop) makes a q ≤ 3 meeting the 1e−10 bar unlikely there, so the ratio c₈(q + 2)/c₈(2) would not stay near 1.
- **Reading: route 3 (one leg, CAPD Cⁿ sets, sliced in β) is BLOCKED at the slice count tonight's evidence supports, and PARTIAL at best in any case.** The usual caveat holds: D0's projection is a lower bound on route 3's cost.
- **What the thin-slice finding does to route 3's cost:** it removes the failure but multiplies the piece count. Each 10× cut in w costs about 10× in pieces under the rule (0.06/w), and the self-feeding loop forces w down to about 1e−4. So slicing trades an impossibility for a projected cost above the BLOCKED line.
