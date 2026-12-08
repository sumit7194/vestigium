# Route 3, step D0: measuring q(w) at the worst return: registration (a measurement; no claims)

Registered 2026-12-01 by Claude Opus 5.5 (office "Quantum"), on Sumit's word relayed by the Bridge ("Route 3: GO to
write the D0 measurement of q(w) as a registration first"). This is written before any D0 code exists. Its hash goes to
the Bridge before any run.

## Why D0, and what it decides
- **The open question.** Route 3 (ROUTE3_TM_PREREG_DRAFT.md, still a draft) carries every quantity as a Taylor model
  of degree q in s, with β = β̄ + (w/2)s on a piece of width w. Its cost turns on q(w): the least degree whose
  Taylor-model remainder stays below the BVP node ball.
  - The comparison's projection (ROUTES_COMPARISON §2) rested on a guessed radius, now contradicted.
  - The jet check was UNRESOLVED by its rule (JET_CHECK_X_RESULT.md).
  - So q(w) is OPEN, and the Bridge ruled that it is measured here.
- **What D0 measures, rigorously, at ONE return:**
  - (M1) the Taylor-model remainder R(q, w) of that return's map, composed with the β-dependent centre;
  - (M2) the measured cost of the jet passes at that return, as a function of jet order n.
- **What it decides:** a route-3 projection (TAMED / PARTIAL / BLOCKED), which goes back to Sumit. It decides nothing
  about chaos, and nothing is built beyond D0 until Sumit's word.

## The quantity
- **The return: node 8**, the last return into Fix R (F_m = p_x(P(z₈))), whose term (TTERM 8) carried 96% of D5d's
  [t′] width.
  - This follows Neon's point: "D0 must test the worst return with the ball".
  - It is at the Kerr end, on the piece β ∈ [0, w], β̄ = w/2, as in route 1.
- **The composite.** Let Φ(z, β) = P∘L(z, β), node 8's return map with the lift, as in r1_dev (MN field
  gen/mn_field.h; T_stop from S2's Kerr spec). The centre is X̄₈(s) = Σ_{k≤q} ξ_k s^k: the float Taylor polynomial of
  node 8's z(β) about β̄.
  - The ξ_k come from the jet check's descriptive Chebyshev series (jet_check_x.jsonl, a = 0.04, significant part
    only). They are approximate by design: the centre's quality affects R, not rigour.
  - With y(s) = (X̄₈(s) − X̄₈(0), (w/2)s), which has no constant term, and the ball B(r), r = 2.3e−10 (D5d's node r_max):

        Φ(X̄₈(0) + y(s) + b, β̄ + (w/2)s) = T_q(s) + R,   s ∈ [−1, 1], b ∈ B(r).

  - **T_q:** the degree-q part of Σ_{|α|≤q} c_α y(s)^α. The c_α = ∂^αΦ/α! come from a THIN order-q jet at
    (X̄₈(0), β̄).
  - **R** (interval, componentwise for x and p_x) is the sum of three parts:
    1. the s-degree > q part of Σ_{|α|≤q} c_α y^α, bounded over s ∈ [−1, 1];
    2. Σ_{|α|=q+1} |∂^αΦ|_S/α! · |y|^α, where |∂^αΦ|_S comes from an order-(q + 1) jet over the set
       S = {X̄₈(0) + y(s)} hull;
    3. the ball term (DΦ over S + B(r))·B(r). It is reported separately, because in the Krawczyk it enters Z, not Y.
- **Engine: (3b) CAPD C^n jets**, generalising r1_dev's ret3p (MpICnTimeMap, MpCnRect2Set, MpICnPoincareMap; β as the
  5th variable; the lift's jets composed by the chain rule).
  - It is guard-built (trust rule 1, MPFR-128) and build-stamped.
  - The settings are those of route-1 A2: Taylor order 15, step tolerance 1e−14.
- **q(w) := the least q with |R_x|, |R_px| (parts 1 + 2) ≤ 1e−10.** That is the node ball scale.
  - It is also reported against 1e−11, the u-ball scale.

## Ladder (fixed now, with its stop rules)
- **Stage A** (w = 1e−2):
  - a THIN pass at order 3, and SET passes at orders 2, 3 and 4 over S(w = 1e−2);
  - these give R(q, 1e−2) for q = 1, 2, 3, and the cost c(n) for n = 2, 3, 4.
- **Stage B** (exactly one branch, chosen by Stage A's numbers):
  - **B1.** If R(3, 1e−2) ≤ 1e−10: q(1e−2) ≤ 3 is found. Run w = 3e−2 with thin order 3 and set order 4, giving
    R(q ≤ 3, 3e−2).
  - **B2.** Otherwise, fit log R(q, 1e−2) linearly in q over q = 1–3 and predict q\*. If q\* ≤ 5: run thin order q\*
    and set order q\* + 1 at w = 1e−2, which confirms or refutes q\*.
  - **B3.** Otherwise (q\* > 5): BLOCKED at 1e−2. Run w = 1e−3 with thin order 3 and set order 4, giving q(1e−3).
- Nothing beyond Stage B without a new registration.

## Readings
- **q(w)** for each measured w, or "> q_max measured".
- **Projection** (core-h, both signs):
  - The formula is 2.97 h (D5d's measured full C² pass) × c₈(q + 2)/c₈(2) × (0.06/w).
  - c₈(n) is node 8's measured set-pass time at order n. For n beyond the measured orders, a log-linear fit of c₈ in
    C(n + 5, 5) is used, labelled EXTRAPOLATED.
- **The reading** is the best over the measured w:
  - TAMED: ≤ 120 core-h;
  - PARTIAL: 120–1200;
  - BLOCKED: > 1200 (ROUTE3 draft §4 with the comparison's fix);
  - UNRESOLVED if no w reaches q(w).
- **Caveat on every reading:** it is a LOWER bound on route 3's cost. D0 covers one return and the centre's remainder.
  It does not cover the D_k and D′_k models, the Taylor-model Krawczyk or the other 8 returns. So TAMED is necessary,
  not sufficient, and BLOCKED is robust.

## Controls (each can fail; the gate-control rule of 2026-12-01 applies)
- **K1, known answer (Kepler, μ = 1 + β).**
  - Planar Kepler, starting at periapsis (1, 0) with velocity (0, 1.2), β′ = 0, to the first crossing of x = 0.
  - Exact: y = h²/μ, v_x = −μ/h, v_y = μe/h, with h = 1.2 and e = 1.44/μ − 1. This is analytic and non-trivial in β.
  - It runs through THE SAME d0 code: composite, remainder, coverage and finiteness gates, at the same (q, w) as each
    MN stage.
  - PASS iff T_q + R contains the exact map's Taylor model, i.e. its Taylor coefficients to degree q plus its own
    truncation, at every s.
  - Its bar R ≤ 1e−10 is evaluated and reported with the same code and the same threshold (gate-control rule).
  - **K1p (must FIRE):** the exact answer shifted by 10 × max(|R|, coefficient radius) must be EXCLUDED.
- **K2, coverage must FIRE.** The MN set at Stage A with its β-range shrunk to 1/8 must be REFUSED by the coverage
  check. The check uses exact rationals: S must contain X̄₈(0) + y(s) for all s ∈ [−1, 1], plus the ball.
- **K3, finiteness (fail closed).** Every jet entry must be finite (require_finite_all), as in v4.
  - A NaN-planted copy (K3p) must be REFUSED. It runs on Kepler.
- **Descriptive only (not a gate):** the p_x component of T_q should have near-zero coefficients for k ≥ 1, because
  the BVP's last equation holds for all β. Reported, with no threshold.
- **Gate-control table:**

  | gate | MN target | K1 Kepler |
  |---|---|---|
  | coverage | yes | yes |
  | finiteness | yes | yes |
  | R ≤ 1e−10 | yes | yes (reported) |
  | containment of the exact answer | n/a: MN has no closed form (target-only by nature) | yes |

## Value gate (the compute may exceed 12 h)
- **Why.** Sumit has opened route 3 conditionally. D0 is the cheapest measurement that turns its unknown cost into a
  number, before any 1–2 months of building. A BLOCKED reading saves that work. A TAMED one makes the build a priced
  decision.
- **Outside view.**
  - Cost per set pass at node 1 is measured: order 2, 28 min; order 3, 65 min (D5c). Isotropic orders 4–7 are
    extrapolated at roughly linear in C(n + 5, 5): about 2.8, 5.6, 10 and 18 h.
  - Node 8's cost is unknown; it is part of (M2).
  - Stage A ≈ 4–9 h. Stage B ≤ ≈ 16 h. Worst case ≈ 25 core-h.
  - Development, before any run: ≈ 3–5 days (GUESS) to generalise ret3p to order n with the lift's chain rule and add
    the s-composition, the remainder and Kepler.
- **Premortem.**
  1. The node-8 set jets are too wide (wrapping), so R is dominated by part 2 at every q. This is reported as
     BLOCKED or UNRESOLVED, which is itself the finding (route 3 via isotropic CAPD jets fails).
  2. A chain-rule bug in the lift's jets → K1 fails (Kepler uses no lift, so K1 does not catch a lift bug). Mitigation:
     the order-2 and order-3 jets of Φ must agree with r1_dev's measured C² and C³ (D1, D5c), within their enclosures,
     at the same point. That is a must-agree consistency check (K4). A disagreement makes D0 INVALID.
  3. A jet order beyond what CAPD's Cn handles in reasonable memory → reported, with no rescue.
  4. Over-reading → every reading carries the lower-bound caveat above.
- **Spend.**
  - A 12 core-h pause-and-ask point: pause my PIDs and ask the Bridge. Never kill.
  - A 25% check-in after Stage A's first set pass.
  - Stop date (pause-only): 2026-12-12 18:00 IST.
- **Machine.**
  - Mac mini, 1 core, nice 10, detached, through tools/guarded_launch.sh with the binary named (build-stamp check).
  - Load checked at launch (uptime + ps). While the Bridge says Sumit's office rule is ON, a launch leaves 2 cores
    free. Otherwise all cores are available.
  - No watchdog and no caps; checkpointed per pass.

## Setup correspondence
- **The condition the published result runs at:** route 3's object, the BVP at the Kerr end on [0, w], in the same MN
  condition as Step A, S2 and Option 0.
- **The setting:** the same field header (Tier-2a-checked), the same Kerr spec (T_stop, nodes) and route 1's A2
  settings. Only the jet order and w vary.

## Order
1. This registration → its hash to the Bridge.
2. Development: d0_main.cpp, with K4 against r1_dev first.
3. The build (stamped) → the hash of the code commit to the Bridge.
4. Stage A → check-in.
5. Stage B → the result note → Sumit, via the Bridge.

## Amendment A1 (2026-12-01): the coverage gate's fix, the Stage A split, and a cost correction (committed after the
## controls' rerun and BEFORE any Stage A run)
On the Bridge's rulings of 2026-12-01; this file's text above is unchanged.
- **The coverage gate changed (the Bridge's approval and conditions, 2026-12-01).**
  - **What K4 found.** K4b's set was REFUSED by coverage although its centre is exactly linear (t ≡ 0), with
    sup|t_a| 2.9e−9 against r 1.93e−10 (capd/dev_out/d0_k4b_d0.out, e5b2a7b).
  - **The cause was dependency wrapping.** The gate evaluated y_j(s) and the slope term over each s-subinterval
    separately and then subtracted them.
  - **The fix (8438fb0).** t_j(s) is built coefficientwise: the slope is subtracted from the linear coefficient in
    interval arithmetic before any evaluation, and the slope is the outward-rounded MPFR enclosure of the spec's exact
    decimal, which also defines the set. Then t_j is bounded over [−1, 1] by the same interval-Horner subdivision.
  - **The old gate was conservative.** It could only refuse, never pass falsely.
  - **Two controls added:** K5 (K4b's linear set) must be ACCEPTED, and K6 (a planted quadratic centre term, about
    13× the ball) must be REFUSED.
  - **All controls reran on the rebuilt, stamped binary** (capd/dev_out/d0v2/; results under "Controls on the fixed
    build" below).
  - **The old Stage A coverage figure was mostly this artefact.** It was sup|t_a| 6.29e−5 and sup|t_b| 1.35e−5. On the
    fixed gate, the Stage A-1 set needs sup|t_a| 1.586e−5 and sup|t_b| 5.79e−6, so about 3/4 of the x-figure was
    wrapping. The set S is now correspondingly smaller.
- **Controls on the fixed build** (d0_controls_v2.sh at 8438fb0 through the guard, stamped d0_main and r1_dev;
  outputs capd/dev_out/d0v2/, finished 2026-12-01 11:41). **All behaved as registered:**
  - **K1 (Kepler):** at q = 1, 2, 3, both rows, every coefficient meets and R ≥ the exact truncation.
  - **K1p:** EXCLUDED.
  - **K3p:** REFUSED, fail closed.
  - **K2:** coverage REFUSED, so it fired.
  - **K5 (linear centre):** ACCEPTED, sup|t_a| 6.6e−47.
  - **K6 (planted quadratic):** REFUSED, 2.5e−9 > 1.93e−10.
  - **K4: PASS.**
    - K4a: 18/18 entries of D and D² at the D1 point meet r1_dev ret.
    - K4b: 12/12 entries of D³ over D5c node 1's set meet c3cmp. The enclosures agree to every printed digit, although
      the two programs compose the lift independently (CAPD's substitutionPowerSeries against r1_dev's hand
      Faà di Bruno).
    - Measured at node 1: thin order 2, 840 s; set order 3, 3491 s.
  - **The first build's K4 failure** (e5b2a7b) stays on record. K4a passed there too.
- **The cost correction.**
  - The 4–9 h Stage A estimate above came from node-1 costs, and it is wrong for node 8.
  - Node 8 is the long return: T_stop 375.6, against node 1's 105.6 (s2/kerr_i/bvp.spec). So a pass costs about 3.5×
    as much.
- **The measured scaling it now rests on:**
  - MN node 1, set passes: order 2, 28 min; order 3, 65 min (×2.3; D5c).
  - Kepler control K1 on the stamped d0_main (capd/dev_out/d0_k1.out, 69d5e78): thin order 3, 22 s; set order 2, 5 s;
    order 3, 22.5 s; order 4, 89 s (×4.5, then ×4).
  - The revised Stage A estimate is: thin order 3 ≈ 3.8 h, set 2 ≈ 1.6 h, set 3 ≈ 3.8 h, set 4 ≈ 9.5–15 h, so
    ≈ 19–24 core-h in all. That crosses the 12 core-h pause-and-ask.
  - It remains an estimate. Node 8's measured c(2) and c(3) replace it after A-1.
- **The split:**
  - **A-1:** one guarded run of d0_main on capd/d0_specs/stageA1_w1e-2.spec (thin order 3, set orders 2 and 3, w = 1e−2;
    ≈ 9 h estimated). It gives R(1, 1e−2), R(2, 1e−2) and node 8's measured c(2), c(3).
  - **Then pause-and-ask:** those four numbers go to the Bridge.
  - **A-2:** set order 4 (capd/d0_specs/stageA2_w1e-2.spec; the thin pass is recomputed; ≈ 13–19 h estimated), only on
    the Bridge's word.
- **What does NOT change:**
  - every measured quantity (R(q, w), c(n));
  - every gate (coverage, finiteness, the bar R ≤ 1e−10);
  - every control and its gate-control table;
  - every reading (q(w), the projection formula, TAMED / PARTIAL / BLOCKED / UNRESOLVED and the lower-bound caveat);
  - Stage B's branches;
  - the 12 core-h pause-and-ask and the stop date (2026-12-12, pause-only).
  - **Only the execution order and the pause point move.**
- **The 25% check-in** (after Stage A's first set pass) is unchanged: it falls inside A-1.
- **Launch:**
  - tools/guarded_launch.sh with the stamped capd/d0_main named, detached, 1 core, nice 10;
  - load checked at launch (uptime + ps). The office rule is ON (since 10:17), so A-1 launches only if the fleet stays at
    ≤ 8 of 10 busy cores with it; otherwise it is held and the Bridge told. Once running, it continues if the rule
    changes.

## Amendment A2 (2026-12-01, before any further run): instrument d0_main (option B′, Sumit's word via the Bridge, 17:05)
- **Why.** A-1's order-2 set pass at node 8 stopped on "sqrt(x) – domain error" for x² − 1 + y² ∈ [−0.66, 50.59]
  (ROUTE3_D0_RESULT.md, 8b9d5bd). The float probe (933d4bf) found the genuine image of S(1e−2) ≤ 7.6e−3 wide all
  along the return: no transient, and nearly affine. So CAPD's enclosure is about 1000× the genuine variation. A2
  finds which enclosure balloons, and when. It is DIAGNOSTIC ONLY.
- **What is added to d0_main (no change to any computed quantity in the existing modes):**
  1. **Mode `diag`:** one set pass at order nset[0] over the registered set S, the same as A-1's set pass, through
     the same phiJet. The time map runs in CAPD's dense-output mode (stopAfterStep), which returns after each
     accepted step and resumes with the SAME step sequence. After every step it prints a WID line:
     - t and the step h;
     - **hull:** the C⁰ hull width per component (x, y, p_x, p_y);
     - **aff:** the width of the affine image of the initial parallelepiped, Σ_j |mid(D)·B₅|_ij · 2r0_j, where D is
       the set's first-order jet;
     - **exc = hull − aff:** the non-affine part, i.e. the C⁰ remainder plus wrapping. CAPD's own r and B are
       private, so this is the accessible measure of the C⁰ remainder;
     - **J1 … Jn:** for each jet order k, the max width over its coefficients (rows 0–3) and that order's max |mid|.
     - After the time map: the Poincaré step's return-time width, P's widths and the Poincaré jet widths per order
       (WIDPOINCARE).
     - No R, no T_q and no cost reading is taken from a diag pass.
  2. **Checkpoints (the fix of A-1's deviation):**
     - With `dump PREFIX`, every pass's jet (thin and each set order) is written EXACTLY (MPFR %Ra hex bounds of
       every coefficient) to PREFIX_thin<n>.jet / PREFIX_set<n>.jet.
     - With `load thin<n> FILE set<n> FILE …`, a pass is read back instead of computed. Every coefficient is
       checked: the shape, every index, and the count.
- **Controls before the diagnostic pass.** Each can fail, and all must behave as registered.
  - K1–K6 and K4a/K4b are rerun on the rebuilt, new-stamped binary (capd/dev_out/d0v3/), with the same gates and
    expectations as in A1.
  - **K7 (round-trip, must be IDENTICAL):** K1 is run with `dump`, then with `load` of all four passes. Every output
    line except RUN, PASS, LOADED and DUMPED must be byte-identical.
  - **K7p (must DIFFER):** the same load, with one coefficient of the thin dump planted (K1's row-1 order-1 coefficient
    set to 1). The outputs must differ. This shows the loaded jet is the one used.
  - **K8 (dense output changes nothing, must be IDENTICAL):** `diag` on K4b's spec (MN node 1, order-3 set, multi-step).
    Its SETDER n 3 lines must be byte-identical to K4b's from the normal k4 mode.
- **The diagnostic pass.** One guarded run: `d0_main diag d0_specs/stageA1_w1e-2.spec`, which is A-1's spec (node 8,
  w = 1e−2, order 2), on 1 core at nice 10, detached. It runs while the office rule's margin holds (≤ 8 of 10 busy
  with it); otherwise it is held and the Bridge told. Estimate: ≈ 3–4 h, which is not a limit.
- **Pre-stated conclusions.** "First to balloon" is the first quantity, in step order, to cross its threshold.
  - **P1, C⁰ remainder:** exc_i ≥ aff_i for some i.
    - Meaning: the non-affine part of the C⁰ set exceeds the genuine linear image. This is the Lohner representation
      wrapping: the remainder box carried and re-wrapped step by step.
    - Candidate-fix class (a hypothesis only): the set's policy or reorganisation, a doubleton representation, or
      handling β as an interval parameter instead of a state.
  - **P2, a jet order k:** w(J_k) ≥ mag(J_k), i.e. that order's enclosure is as wide as its largest value.
    - Meaning: the C^n jet enclosure wraps first. CnRect2Set feeds the jet into the C⁰ part (A = φ + rem), so the C⁰
      set may follow.
    - Candidate-fix class: the jet's set representation or the Taylor order.
  - **P3, affine growth:** aff ≥ 7.6e−2 in x or y, i.e. 10× the probe's max genuine width.
    - Meaning: the derivative midpoints disagree with the float probe, a model mismatch.
    - That is reported as such, and nothing is concluded about wrapping.
  - **P4, nothing balloons before the error:** hull, exc and the jets stay under their thresholds up to the last
    printed step, and then the error occurs.
    - Meaning: the failure is inside a step (the a priori enclosure, or the field evaluated over [t, t + h]), not in
      the carried set.
    - Candidate-fix class: step control or the enclosure method.
  - **"When":** the t of the first crossing, and of the WID line where hull first reaches 1 in x.
  - **If the pass COMPLETES:** that contradicts A-1's error under the same step sequence. It is reported as a
    reproducibility discrepancy, and nothing else is concluded until it is understood.
- **Stop rule.** If the diag pass errors again, the WID print up to the error IS the deliverable; there is no rerun.
- **After the pass.** Report to the Bridge which enclosure balloons and where, plus a candidate fix as a hypothesis.
  Then pause-and-ask: no fix is coded and no Stage A run starts without the Bridge's word.
- **What does NOT change:** every measured quantity, gate, control expectation, reading, Stage B branch, the 12 core-h
  pause-and-ask and the stop date (2026-12-12, pause-only). The diag pass's core-hours count toward D0's spend.

## Amendment A2a (2026-12-01, the Bridge's ruling, ≈ 21:00 IST): the K7 compare fault, corrected K7p plants, a compare self-test
Committed BEFORE any of the runs below. Append-only; A2's other text, every gate and every expectation stand.
- **What happened (controls v3, outputs at 3ccd4ee).** Everything behaved as registered except K7 and K7p, both through
  the harness written for A2, not through d0_main:
  - the compare kept the harness's own timestamped header line ("== K7a <time>"), so K7 could never pass and K7p could
    never fail. K7 printed FAIL; K7p printed PASS on the header alone;
  - K7p's plant (the first "C 1 0 1" line) sat on the x-direction of jet row 1, a column with zero weight in K1's
    reading (Kepler's lift has no x-deviation: ca's and cb's order ≥ 1 coefficients are 0). After the strip below,
    d0_k7b.out and d0_k7p.out are identical: the plant changed nothing.
  - Not caught before the run because the compare was never run on a known pair.
- **Dump format (dumpJet in d0_main.cpp).** "JET dim 5 degree n", then one line per coefficient,
  `C k idx row lo hi`: k = the order; idx = the derivative's directions, one digit per direction in the jet's
  variables (u-coordinates; 2 = β, so "2" = ∂/∂β, "22" = ∂²/∂β²; order 0 has "-"); row = the output component, 0–4;
  lo, hi = the exact MPFR bounds in %Ra hex. For Kepler, K1's rows 0 and 1 are jet rows 1 and 3 (pb.rows = {1, 3}).
- **Why C 1 2 3 is K1's row-1 order-1 β coefficient (from the d0v3 dump).** k7a_thin3.jet line 20:
  `C 1 2 3 -0xd.55555558d79051ddda1f27508910d97p-4 -0xd.55555551d31dabb69d620ad3acab28fp-4`, midpoint −0.8333333.
  K1's Taylor reading is T(β) = Σ c_α y^α over u-directions; only y₂ = h·s (h = w/2 = 5e−3) is nonzero for Kepler. So
  T₁ = c₍₂₎·h = −4.1666667e−3, which is d0_k7a.out's `TCOEF q 1 row 1 k 1 -4.16666666666666851179e-03`.
- **Why C 2 22 3 is a set-pass coefficient K1's reading uses.** k7a_set2.jet line 80:
  `C 2 22 3 -0xa.402d762cd0e831eb3060e3a52c6c452p-4 0xa.6d2a45f2fd495692a1ae9f684fc2643p-4`, mag 0.65165.
  The q = 1 remainder is part2 = Σ mag(JS(α)) Π ymax; only α = (2, 2) has nonzero weight, so R = 0.65165·h² =
  1.6291e−5 (rounded up), which is d0_k7a.out's `REM q 1 row 1 R 1.6292e-05`.
- **The harness, d0_controls_v3a.sh (committed with this amendment).**
  1. **Compare self-test, run first, every time (the mechanism).** On known pairs: d0_k7b.out against itself must be
     IDENTICAL; against a copy with ONE d0_main line altered by one character (the first K1COEF line, "meets" →
     "meetS") it must DIFFER. The reading-line check is self-tested the same way. Any wrong answer stops the harness
     before any compare or run (exit 9). Every future compare in this line copies these functions and runs the
     self-test first.
  2. **The strip.** It removes the harness's own lines ("== <name> <time>", "rc <n>", written by its run() wrapper)
     and A2's registered d0_main progress lines (RUN, PASS, LOADED, DUMPED). It is mechanical: d0_main prints no line
     starting with "== " or "rc " (checked in d0_main.cpp), so no d0_main line is removed beyond A2's list.
  3. **K7, re-read.** The stripped compare of the existing d0v3 d0_k7a.out and d0_k7b.out, plus 4 LOADED lines in
     K7b. **This is a reading made AFTER the outputs were seen** (the Bridge and I had both diffed them). It reruns
     nothing; must be IDENTICAL.
  4. **K7p-thin (must change the reading).** The thin dump with C 1 2 3 set to [1, 1] (one line changed, checked),
     loaded with K7a's set dumps. Against K7b (same load path, unplanted): the stripped outputs must differ AND these
     reading lines must differ: `TCOEF q 1 row 1 k 1` and `K1COEF q 1 row 1 k 1`.
  5. **K7p-set (must change the reading).** K7a's thin dump with the set order-2 dump's C 2 22 3 set to [1024, 1024]
     (one line changed, checked), set3 and set4 unplanted. Against K7b: the stripped outputs must differ AND these
     lines must differ: `REM q 1 row 1` and `K1 q 1 row 1`.
  - Outputs: capd/dev_out/d0v3a/. Seconds of compute, 1 core, through tools/guarded_launch.sh.
- **Then.** If K7 (stripped), K7p-thin and K7p-set all behave, the diag pass launches as A2 registered (node 8,
  w = 1e−2, order 2), within Sumit's B′ go, with the Bridge told at launch. The office rule at launch is summed niced
  fleet CPU plus the new job's 1 core ≤ 8 (not the load average), computed and logged. If it does not fit, the pass is
  held and the Bridge told. If any of the three misbehaves: stop and report.
- **The hand commit 3ccd4ee (controls v3 outputs), checked after the fact for what tools/commit_report.sh checks.**
  - only the intended paths: `git show --stat 3ccd4ee` lists 23 files, all under capd/dev_out/d0v3/ plus
    d0_controls_v3.log;
  - the commit gate ran: "gate green (75 assertions)";
  - pushed, and HEAD = origin/main after a fetch: both 3ccd4ee (read from git);
  - 3ccd4ee is an ancestor of origin/main (git merge-base --is-ancestor, re-checked at this amendment);
  - the Co-Authored-By trailer is present.
  - The slip itself: the report line was not produced by the tool. From here on, every commit goes through it.

## Amendment A2b (2026-12-01, ≈ 20:55 IST, the Bridge's ruling): the grade of Neon's P1 hypothesis, fixed while the diag pass runs
- **A registration slip, reported in those words.** A2's literal P1 test (exc_i ≥ aff_i for some i) fires at step 0 of
  the diag pass, on p_y: hull 4.664e−2, aff 1.931e−2, exc 2.734e−2. That is the lifted START set: p_y comes from the
  lift's energy sqrt, which is nonlinear over the set. So, as written, the test cannot fail. The Bridge approved A2
  and missed it too. The literal P1–P4 reading is still reported first, as registered.
- **What had been seen when this was written.** Of d0_stageA1_diag.out (PID 56779, launched 20:37:36 at 209b443), ONE read
  (`head -c 1500`, ≈ 20:38 IST): the RUN and COVERAGE lines, `WID start step 0` and `WID step` lines 1, 2 and 3
  (t ≤ 2.625). Nothing else has been read, and nothing more is read until this amendment is committed and pushed.
- **The grade (code: d0_grade_p1.py; self-test d0_grade_p1_test.py; both committed with this amendment).** Inputs are
  the `WID step` lines only (not `WID start`, not WIDPOINCARE). Components 0–3 = x, y, p_x, p_y; natural logs.
  - **Reference.** t_ref = the first WID step with t ≥ 5 (the Bridge's number: past the start-set effect).
    E(t) = max over components of exc_i(t) / exc_i(t_ref). A component with exc_i(t_ref) printed as 0.000e+00
    (below the %.3e print) is dropped, and the drop is printed.
  - **Collapse.** h_med = the median h over the first half (by count) of ALL WID step lines. Collapse = the first
    step with h < 0.1·h_med. A final step that lands exactly on T_stop (375.6344…, shortened by construction of
    tm(T)) is not a collapse.
  - **Windows** (by count, over the WID step lines from t_ref on, n of them): the middle 50% = lines ⌊n/4⌋ …
    ⌊3n/4⌋ − 1; slope = the least-squares slope of ln E against t there. The last 10% = the last max(2, ⌈0.1n⌉) lines;
    their mean ln-growth rate = (ln E_end − ln E_start)/(t_end − t_start).
  - **RIGHT** needs all of: (a) no collapse before the first line of the last-10% window; (b) slope > 0 and the
    last-10% rate ≥ 2 × slope; (c) at the last WID step line, exc_x ≥ 0.5·hull_x or exc_y ≥ 0.5·hull_y.
  - **WRONG** if either: (d) a collapse at whose step exc_x < aff_x and exc_y < aff_y (the jet / inside-a-step
    signature, Neon's own alternative); (e) E at the last WID step line < 10 while some J_k width grew ≥ 10× from
    t_ref (a J_k with width 0 at t_ref counts as grown).
  - **CAN'T TELL:** anything else, with the reason printed. Also: if RIGHT and WRONG both hold (precedence fixed here,
    not in the Bridge's text); fewer than 8 WID step lines; or no step with t ≥ 5.
  - "The last WID line": the last printed WID step line, whether the pass completes or errors.
  - **Where the numbers come from.** 5, 0.1, 2×, 0.5, 10, the middle-50% and last-10% windows: the Bridge's ruling
    (typed). Least squares, the median over the first half, ⌊·⌋/⌈·⌉, min 2 lines, the T_stop exemption and the
    precedence: my implementation choices, made here before the data, none from the output.
  - Neon's p = 2 scaling is not graded from this pass; it needs the smaller-w passes.
- **Grader checks (before the data).** d0_grade_p1_test.py on synthetic series with known answers: RIGHT, WRONG (d),
  WRONG (e) and CAN'T TELL all come out as built (GRADER SELFTEST PASS). As a smoke test on a committed real output, the
  grader on K8's diag output (dev_out/d0v3/d0_k8_diag.out, MN node 1, w = 1e−8, order 3, which completed) reads
  CAN'T TELL (b, c fail): 148 lines, no collapse, E_last 3.0e4, exc ≪ hull. This is a smoke test, not a control with
  an expectation.
- **The report** gives: first the literal P1–P4 reading (P1 at t = 0 on p_y, from the start set); then the full
  per-component time series, with t and h at each crossing, J2's full series included, all DESCRIPTIVE; then this
  grade. Then pause-and-ask, as A2.

## Amendment D1 (2026-12-02, ≈ 00:05 IST, the Bridge's ruling on the diag pass): a DIAGNOSIS, not a fix. Registered before any D1 run
- **Why.** The A2 diag pass (ffcfaff) errored at t = 41.479 of 375.63. Its affine part stayed at the genuine width,
  and its non-affine excess grew from step 1 at a ln-rate of 0.12–0.17 per unit t. In a Lohner set the remainder is
  carried by the flow's Jacobian. So even with no wrapping at all, a C⁰ remainder grows like σ_max(DΦ) along the orbit.
  If the true stretching TRACKS the excess, no seed fix (H-a) and no jet fix (H-b) can reach T_stop. The fix class would
  then be segmenting (multiple shooting with a Krawczyk closure, or phase-space subdivision), which is a different design
  branch. D1 settles which branch applies. No fix is coded and no Stage A run starts without the Bridge's word.
- **SPEND — a correction, and a pause-and-ask.** In my diag report I gave D0's spend as "≈ 8.2 core-h + the controls'
  minutes". That was wrong. The controls' own wall lines (dev_out/d0_k1*.out, d0_k4a_d0.out, d0v2/, d0v3/) add up to
  16 578 s = 4.61 core-h. K4b alone is 1.2 + 1.4 h and K8 is 1.1 h.
  - D0's spend is therefore A-1 4.95 + controls 4.61 + probe 0.03 + diag 3.23 ≈ **12.8 core-h**, past the 12 core-h
    pause-and-ask. The point was crossed during the diag pass.
  - D1's ≈ 1.3–1.9 core-h would take D0 to ≈ 14–15 core-h. D1 therefore runs only on the Bridge's explicit word on spend,
    in addition to its check of this registration.
- **What has been seen.** The whole of ffcfaff's output has been read: the report quoted its series and ln-rates, and the
  Bridge quoted J1's magnitude rate of ≈ 0.19 over t 0.94–5.06. So the BASE side of reading A is known data. The float
  side (σ_max) has NOT been computed. No D1 pass has run.
- **Code (diagnostic only; one rebuild of capd/d0_main at this commit, new build stamp).** d0_main.cpp gains:
  - spec key `diagT T`, diag modes only: the time map stops at T, prints WIDEND, WIDWALL and
    `RESULT d0 diag TIMEMAP_DONE`, and exits. No Poincaré step and no reading. The registered stop is what ends a pass;
    nothing kills it.
  - mode `diag0`: the SAME start set (c, B5, r0, rem; the lift built at degree nset[0] = 2, as the base) moved as a
    C⁰-only Lohner set, MpC0Rect2Set with the C¹ Taylor solver (same torder 15 and tol 1e−14). Its WID line has
    aff = Σ_j |mid(C)_ij| 2 r0_j (C = CAPD's matrix on r0; at t = 0, C = B5, so its start line must equal the base's),
    exc = hull − aff, Cw = the max width of C, and Br = the widths of CAPD's own remainder B r.
  - spec key `zeroseed 1`: the lift remainder rem is dropped from the start set. This is **NON-RIGOROUS**: the set no
    longer encloses the lifted set. It is for pass (v) only.
  - The base diag path is otherwise unchanged. The determinism control below re-checks it on the new binary.
- **Passes** (specs capd/d0_specs/d1_*.spec; each differs from A-1's spec only in the lines shown by `diff`). They run
  SEQUENTIALLY on 1 core at nice 10, in one detached harness (d1_run.sh), launched through tools/guarded_launch.sh. Before
  each pass the harness WAITS (it never kills) until summed niced CPU + 100 ≤ 900%.
  1. **DET:** the base spec, diag, diagT 10 (a control).
  2. **(i) C0:** diag0, diagT 35.
  3. **(ii) N1:** set order 1, diag, diagT 35.
  4. **(iii) W3:** w = 1/1000 about the SAME β̄ = 1/200 and the same centre polynomial (ca, cb are Taylor coefficients in
     β − β̄, valid for any w ≤ 1e−2 about β̄). The coverage gate recomputes r3. diag, diagT 35. "Everything else fixed"
     is read as holding the reference orbit fixed. D0's own w convention (β ∈ [0, w]) would move β̄ and the orbit.
  5. **(v) ZS (optional; my addition, only on the Bridge's word):** the base with zeroseed 1, diag, diagT 35.
  6. **(iii) W4 (optional, last, only on the Bridge's word):** w = 1/10000, as W3.
  7. **(iv) float:** d1_float.py (sims/.venv python), then the reader d1_read.py.
  - **Estimates** (not limits; no watchdog, no time, memory or disk cap; a pass ends only at its diagT or its own error).
    A-1's set pass cost ≈ 31 s per step (3.24 h / 373 steps), and t = 35 is ≈ 48 steps:
    - DET ≈ 7 min; C0 ≈ 2–5 min; N1 ≈ 8–15 min; W3 ≈ 25 min; ZS ≈ 25 min; W4 ≈ 25 min; float ≈ 2–5 min.
    - In all: ≈ 1.3 core-h without the optional passes, ≈ 1.9 core-h with both.
- **My derivation, which differs from the ruling's p mapping (field terms; for the Bridge's check).**
  - The lift seed is CAPD's mean-value remainder rem = (DL(U) − DL(ū))·C5·r0. DL(U)'s width is O(|U|) = O(w), and
    r0 = O(w), so **the seed is O(w²), not O(w)**.
  - A per-step injection driven by the set's size is also O(w²): the width of the Jacobian enclosure over the set, times
    the carried affine part.
  - An O(w) excess needs a w-INDEPENDENT width in the step's Jacobian enclosure (e.g. its Taylor-remainder part) times the
    O(w) affine part. Such an excess is a fixed fraction of the genuine image, so shrinking w cannot help.
  - So (iii)'s exponent separates "set-size-driven" (p ≈ 2: the seed or a nonlinear/dependency injection) from
    "w-independent" (p ≈ 1). It does NOT separate H-a from injection. Pass (v) does that directly.
- **Predicted ratios per decade of w (written before running).**
  - aff: ÷10 (p = 1; the β column dominates).
  - The start excess in p_y (the lift seed, t = 0): ÷100 (p = 2). A failure of this prediction would show my
    derivation wrong.
  - exc at t = 5 and t = 30: ÷100 if set-size-driven (H-a or a nonlinear injection); ÷10 if w-independent; in between
    for mixtures.
  - Under the ruling's own mapping, H-a would give ÷10 and Neon's injection ÷100. Both mappings are recorded. The reader
    reports p̂ and leaves the mapping to the Bridge and Neon.
- **Controls (each can fail).**
  - **K-det:** every DET `WID step` line before its last (which lands on diagT 10 by construction), and its `WID start`
    line, must be byte-identical to ffcfaff's line of the same step. At least 5 lines, and DET must reach diagT.
    A failure makes D1 INVALID; nothing else is read.
  - **K-start:** C0's and N1's start hull, aff and exc fields must equal the base's to every printed digit. ZS's start
    aff must equal the base's. A failure makes that pass UNREADABLE.
  - **K-float:**
    - |σ_max(Φ_0) − 1| ≤ 1e−12.
    - Symplecticity over the whole return: max_t ‖Φᵀ J Φ − J‖_max / σ_max(t)² ≤ 1e−6. This one can fail: a broken
      variational matrix breaks it.
    - The float aff at the base t_ref (2 Σ |Φ DL e_x| r3x + |Φ DL e_px| r3p + |dz/dβ| w/2, the float twin of d0_main's
      aff, β column included) must satisfy |aff_f,i − aff_i| ≤ U_i + 1e−3 aff_f,i for every component. Here
      U_i = (w(J1)/2) Σ_j 2 r0_j Σ_k |B5_kj| is d0_main aff's own uncertainty from the set Jacobian's width. This checks
      that the float orbit is CAPD's orbit.
    - A K-float failure makes readings A and B UNREADABLE.
- **Readings (code: d1_read.py; self-test d1_read_test.py on synthetic series: TRACKS, EXCEEDS+JETS, EXCEEDS+NOT JETS,
  DET FAIL all come out as built, "D1 READER SELFTEST PASS").** E(t) is as A2b (t_ref = the first WID step with t ≥ 5).
  The windows are W = [t_ref, 30], W1 = [t_ref, 15] and W2 = (15, 30]. A rate is the least-squares slope of ln E (or of
  ln σ_max(Φ_t Φ_tref⁻¹)) against t over a window's lines (at least 4, else UNREADABLE).
  - **A, TRACKS / EXCEEDS (base).** The band is [min, max] of the float rate over W, W1 and W2: its own spread, no picked
    number.
    - TRACKS if the base excess rate over W is inside the band.
    - EXCEEDS if min(excess rate over W1, over W2) > the band's max, i.e. the excess's slowest sub-window beats the
      float's fastest.
    - Both, or neither (below the band, or above it with a sub-window not above), reads UNREADABLE, with the case named.
  - **B, the full return (read only under TRACKS; the numbers are always printed).**
    - Λ_full = ln σ_max(Φ_{T_stop ← t_ref}), float.
    - S = exc_x(t_ref)·e^{Λ_full} / (the float genuine x-width at T_stop). S is the predicted end excess over the
      genuine width at w = 1e−2.
    - With p_hi = p̂ + δp from D, the w-shrink needed is k = S^{1/(p_hi − 1)} (∞ if p_hi ≤ 1).
    - SEGMENT if k > 10, i.e. no w ≥ 1e−3 (D0's smallest registered w) reaches T_stop with the excess under the
      genuine width. Otherwise REACHABLE, with k named. If S ≤ 1, it is REACHABLE at w = 1e−2.
    - The criterion "excess under the genuine width" is the set staying meaningful. D0's bar R ≤ 1e−10 is stricter and
      separate.
  - **C, jets against C⁰ (read under EXCEEDS; descriptive otherwise).** Compare the range of each pass's W1 and W2 rates
    with the base's.
    - JETS DRIVE (H-b) if C0's fastest sub-window is below the base's slowest.
    - NOT THE JETS if the ranges overlap.
    - UNREADABLE if C0 grows clearly faster.
    - N1 is reported the same way, descriptively.
  - **D, the exponent p ((iii)).** ln exc_i is interpolated linearly in t at t = 5 and at t = 30, for each component
    and each width (base, W3, W4 if run). p_{i,t} = the least-squares slope against ln w, with pairwise slopes alongside.
    - p̂ = the median of the p_{i,t}. δp = the largest deviation of any p_{i,t} or pairwise slope from p̂: the fit's own
      spread.
    - "p ≈ 1" if |p̂ − 1| ≤ δp < |p̂ − 2|. "p ≈ 2" if |p̂ − 2| ≤ δp < |p̂ − 1|.
    - UNRESOLVED otherwise, or if δp ≥ 0.5.
    - The p of the start excess in p_y (the seed) is printed against its prediction of 2.
  - **E, the seed against injection ((v), if run).** ρ = max_i exc_i(ZS, t 30) / exc_i(base, t 30).
    - SEED DOMINATES (H-a) if ρ < 0.5 (the seed is more than half of the excess at t = 30).
    - PER-STEP INJECTION DOMINATES if ρ ≥ 0.5. 0.5 is the majority split, not a tuned number.
- **Gates in the controls:** K-det is target-only by nature. The K-start gates run on every pass that has a start line;
  the K-float gates run once.
- **After D1:** the readings and the per-run series go to the Bridge, then to Neon for the fix choice (a design fork).
  Pause: no fix is coded and no Stage A run starts without the Bridge's word.

## Amendment D2 (2026-12-02, ≈ 00:35 IST, the Bridge's ruling on D1): the w = 1e−3 pass to the full T_stop. Registered before any D2 run
- **Why.** D1 found the excess to be a set-size-squared per-step injection (p = 2.03, 82% injection) in CAPD's C⁰
  Lohner part, with orders 0/1/2 alike. It self-feeds once the carried set is O(0.1). The Bridge retired D1's reading B:
  the base's own data past t ≈ 30 refute its TRACKS extrapolation. D2 decides between β-subdivision (Neon's fix 1, at a
  cost of about the number of pieces) and segmenting (fix 3). A full return at 1e−3 means 10 pieces per current
  interval would work.
- **Passes.** Harness d2_run.sh, 1 core, nice 10, launched through tools/guarded_launch.sh with the same binary as D1
  (d0_main, stamped at 604f12f; the code is unchanged).
  - **W3:** capd/d0_specs/d2_w1e-3.spec. It is D1's W3 spec without diagT: w = 1/1000 about the same β̄ = 1/200 and
    centre polynomial, diag mode, set order 2, run to the spec's T_stop 375.6345…
  - **W4:** d2_w1e-4.spec, the same with w = 1/10000. It runs next, automatically, ONLY if W3 reads FAILS. It does not
    start if the running tally is ≥ 16.0 core-h; then it waits for the Bridge's word.
  - Before each pass the load gate WAITS (summed niced + 100 ≤ 900%) and never kills. No watchdog, no caps: a pass ends
    only at T_stop or by its own error.
- **Readings (code d2_read.py, fixed now; self-test d2_read_test.py, "D2 READER SELFTEST PASS").**
  - **COMPLETES:** a WID step line at T_stop (|t − T_stop| < 1e−5) and a WIDEND line. Reported: max over t of
    exc_x/hull_x (with its t), and exc_x/hull_x at T_stop.
  - **FAILS at t_f:** no T_stop line, and a RESULT … REFUSED_OR_ERROR line. Reported: t_f = the last WID step t, and the
    error text.
  - **UNREADABLE:** anything else.
  - Diag mode's Poincaré step after T_stop, and its RESULT line, are reported descriptively. A failed section check after
    T_stop does not change COMPLETES.
- **Spend.** D0 + D1 = 13.11 core-h before D2. The harness prints a running tally at each pass end, from the pass's own
  timestamps (the Bridge's mechanism).
  - Estimates (not limits): W3 to T_stop ≈ 0.6–1.2 h if the set stays small. D1's W3 took ≈ 6.7 s per step, and a
    full return is ≈ 500 steps. If it fails with a blow-up tail like the base's, up to ≈ 3 h.
  - W4: the same.
  - The Bridge's spend line is "about 16 core-h total".
- **After D2:** the reading(s) go to the Bridge, which takes D1 + D2 to Neon as one consult on the fix. No fix is coded
  and no Stage A run starts until the Neon consult and the Bridge's word.

## Amendment D2-W4 (written ≈ 06:55 IST 2026-12-02, after D2-W3 at 67204c4, before any W4 run): the W4 pass and the LAW reading

The Bridge's ruling on D2-W3 (FAILS at t_f 135.45): W4 runs, as its own guarded launch at a clean HEAD, with the same
binary (stamped at 604f12f) and the same load gate. This amendment is append-only and is committed before the launch.

- **Why (the Bridge's).** With a seed of O(w²), a decade of w is a factor 100 in the seed. At W3's measured slope of
  ln exc_x (≈ 0.057 per unit t), that is ln 100 / 0.057 ≈ 81 time units of extra reach. Base: the set is O(0.1) near
  t 30–41. W3: hull_x crosses 0.1 at t 113.6, about 75–80 units later. W4 tests this law at a third point, and measures
  the growth slope over t ≈ 100–200, a stretch no run has seen; segment design for fix 3 needs that slope. It also tests
  Neon's claim 4 (w 1e−4 to 1e−3 should succeed); W3 already refutes it at 1e−3.
- **Pass.** `d0_main diag d0_specs/d2_w1e-4.spec` (committed at 63630b3; w = 1/10000, same β̄ 1/200, centre polynomial
  and nsub as W3), to the full T_stop. Harness `d2w4_run.sh`, outputs capd/dev_out/d2/d2_w4.{out,rc,read}, log d2w4_run.log.
- **Reading (`d2w4_read.py`, synthetic self-test d2w4_read_test.py PASS).** t_x = t of the first WID step line with
  hull_x ≥ 0.1; t_f as in D2's FAILS.
  - **LAW HOLDS:** t_x ∈ [170, 220] AND t_f ∈ [185, 250].
  - **LAW FAILS-LATE:** t_f > 250, or COMPLETES. The slope fell on the later orbit; subdivision is more viable than the
    law says.
  - **LAW FAILS-EARLY:** t_f < 185. The slope rose; segments must be shorter there.
  - Mine, to close gaps in the rule: **LAW SPLIT** if t_f ∈ [185, 250] but t_x is outside [170, 220] or never reached;
    **LAW UNREADABLE** if D2's reading is UNREADABLE. Bounds are inclusive.
  - Descriptive (not a reading): the least-squares slope of ln exc_x over each 25-unit window from t 100 to t_x.
- **My prediction (differs from the Bridge's centre; written before the run).**
  - t_x ≈ 180 (range 165–195); t_f ≈ 205 (range 185–230); reading LAW HOLDS, with FAILS-EARLY the likelier miss.
  - Basis:
    - D1's W4 at t 35 had exc_x 1.36e−5, a factor 77 below W3's 1.05e−3 (not 100), so W4 needs
      ln(0.1/1.36e−5) = 8.90 of growth from t 35, against W3's 4.56 (W3 averaged 0.058 per unit t from t 35 to t_x).
      At 0.058 throughout, t_x ≈ 188.
    - Early on, the smaller set grew faster: the 25–50 window slope was 0.126 for W4 (to t 35) against 0.075 for W3. And
      the float's genuine ln σ_max rises over t 100–150 (window slopes 0.044, 0.027) where it fell over 42–101 (−0.033).
      Both point earlier than 188, hence ≈ 180.
    - t_f − t_x was 8.7 for the base (t_x 32.74, t_f 41.48) and 21.9 for W3. I take ≈ 25 (range 20–35).
- **Spend.** The tally is 18.96 core-h before W4.
  - **Registered estimate for W4: 6.0 h** (1 core; range 4–9 h). W3 took 5.85 h, nearly all in its blow-up tail
    (495 of its 647 step lines in the last 0.51 time units), and the pre-tail steps cost ≈ 7 s each. If W4 COMPLETES
    instead, about 1 h.
  - Inform only, never a stop (the Bridge's mechanism): the harness prints a TALLY line every 30 min, and when W4's
    wall passes 2 × 6.0 = 12.0 h, one INFORM line, then it carries on. The harness cannot message the Bridge itself, so
    a line watcher (tools/watch_new.sh on d2w4_run.log) in my session relays the INFORM line to the Bridge. If my
    session is closed, the line is still in the log.
  - The harness was dry-run on a copy (fake binary, short timers): TALLY, one INFORM, rc capture and the reading all
    behaved as written.
- **After W4:** the reading goes to the Bridge, which takes D1 + D2 (W3 and W4) to Neon as one consult on the fix
  (β-subdivision vs segmenting with Krawczyk vs a higher-order Taylor model in β). No fix is coded and no Stage A
  starts until then.

## Amendment D3 (written ≈ 07:45 IST 2026-12-02, after D2-W4 at 42b7e68 and the Bridge's grading of Neon's fix-choice read; before any D3 run)

The Bridge's ruling: route 3 as registered looks BLOCKED (D2 and Neon agree). D0's projection goes to Sumit, and nothing is
built beyond D0 without his word. First, three in-scope checks, with readings fixed here; then a one-page projection
memo for Sumit, relayed by the Bridge.

### Check 1: FLOAT, genuine sub-interval stretch against W4's excess growth (`d3_float.py`; self-test d3_float_test.py PASS)
- The reference orbit and integrator are D1's (d1_float.py). For t1 ∈ {35, 50, 75, 100}:
  - t1a is the last W4 WID step line with t ≤ t1, and tT is W4's T_stop line;
  - S = σ_max(Φ_tT Φ_t1a⁻¹), the genuine stretch over [t1a, T_stop], maximised over directions;
  - G = exc_x(tT)/exc_x(t1a), the CAPD W4 excess growth.
- **Reading (the Bridge's), per t1:**
  - **GENUINE** if S/2 ≤ G ≤ 2S;
  - **WRAPPING** if G ≥ 10S;
  - **IN BETWEEN** otherwise.
  - The headline is t1 = 100.
  - My sub-label, not a separate reading: "IN BETWEEN (BELOW)" when G < S/2. Excess growing less than the top stretch is
    consistent with genuine stretch.
- **Descriptive:**
  - exc_x(T)/P_x, where P_x = (|M| exc(t1a))_x: linear box transport of the whole excess vector, with no injection and
    no wrapping;
  - the max over [t1a, T] of ln σ_max(Φ_t Φ_t1a⁻¹).
- **Controls:**
  - K-rep: Λ_full (t_ref 5.0625 → T_stop) equals D1's committed value to rel 1e−9;
  - C-id: the identity transition at t1a has σ = 1 within 1e−12;
  - C-symp: ≤ 1e−6 over the grid.
  - Any control failing makes check 1 INVALID.
- **My prediction (written before the run, from already-committed data only).**
  - For a symplectic flow, ln S ≤ ln σ_max(Φ_t1) + ln σ_max(Φ_T). From D1's float grid, that bound is 5.19, 4.91, 3.51
    and 3.73 for t1 = 35, 50, 75, 100.
  - W4's measured ln G is 7.40, 6.13, 4.87 and 4.05.
  - So G/S ≥ 9.1, 3.4, 3.9 and 1.38 already, before the run. Even at t1 = 100, the excess outgrows the largest genuine
    stretch the bound allows.
  - GENUINE at t1 = 100 needs ln S ≥ 3.36, within 0.37 of its bound. I expect S to fall well short of the bound.
  - Prediction: **t1 = 100 IN BETWEEN** (G/S ≈ 3–10); t1 = 35 WRAPPING; t1 = 50 and 75 IN BETWEEN or WRAPPING.
- **Run:** float only, minutes, 1 core, nice 10, via tools/guarded_launch.sh. Output in capd/dev_out/d3/.

### Check 2: what pins the 2.3e−10 node ball (no run; a reading of D5d's committed output, capd/dev_out/d5c_ppd_kerr_1e-8.out, and r1_dev.cpp's bvp5)
- The answer goes in the memo and is reported to the Bridge.
- It must say which of the following pins the ball: this node, another node's contraction, a lemma constraint, or only
  the point-proof construction. It must quote the KV lines and the code that set the radii.

### Check 3 (optional): the swap test at w = 1e−4, C0 only. Runs ONLY if check 1's headline reads WRAPPING or IN BETWEEN
- **Variants**, all built with CAPD's public API (`d0_main diag0` with a spec key `set0`, and `diagT` = T_stop so the
  C0 pass runs the full return):
  - V0: MpC0Rect2Set as in D1 (the default reorganisation factor 20). This is the baseline. W4 has no C0-only figure:
    W4 ran the Cⁿ set, so the baseline must be run.
  - V1: MpC0Rect2Set with setFactor(1e300). Reorganisation then never fires (CAPD's FactorPolicy, since r0 ≠ 0), so it
    acts as NoReorganization.
  - V2: MpC0Pped2Set.
  - V3: MpC0TripletonSet.
  - A variant the public API cannot build is reported NOT AVAILABLE. There is no rescue.
- **Measure:** E_v = hull_x(T_stop) − g_x, with g_x = 1.511e−4 (W4's Cⁿ aff_x at T_stop, which matches the float to
  0.1%). C0's own aff measure breaks at a reorganisation (D1 remark 4), so it is not used.
- **Reading per V1–V3:**
  - **HELPS** if E_v ≤ E_V0/10;
  - **SOME** if E_V0/10 < E_v ≤ E_V0/2;
  - **NO HELP** if E_v > E_V0/2;
  - **FAILS** if the variant does not reach T_stop.
- **Descriptive:** each E_v against W4's Cⁿ E (2.211e−2 − 1.511e−4).
- **Control K-start:** each variant's start-line hull equals W4's to every printed digit (the same start set).
- **Build:** the d0_main change (a templated widprint0 and the set0 key) is guard-built and stamped. It is committed
  before any run, and only if check 1 triggers check 3.
- **Estimate:** ≈ 5–10 min per variant, ≈ 0.7 h for all four. The Bridge's inform mechanism applies: one INFORM line at
  2 × 0.7 = 1.4 h, inform only, never a stop.

### Projection memo
- One page, plain words, for Sumit via the Bridge. It covers:
  - what D0 measured;
  - the BLOCKED / PARTIAL / TAMED call for route 3 as registered;
  - the restructured option(s), with a rough build cost;
  - my recommendation.
- No fix is built until Sumit's word.
- **Check 3 implementation note (≈ 07:52 IST, after check 1 read IN BETWEEN at 5f496d6, before any check-3 run):**
  - d0_main.cpp: widprint0 is templated on the set type, with a `set0` key for diag0 only. For the tripleton, Br
    (= B·r) is not available through CAPD's public accessors, so it prints 0; it is descriptive only and not used by the
    reading.
  - Specs: capd/d0_specs/d3_c0_{rect2,norg,pped2,trip}.spec. Reader: d3_read.py (self-test d3_read_test.py PASS). My
    added outcomes are NO BASELINE, INVALID (K-start) and NOT AVAILABLE. Harness: d3_run.sh.
  - A dev smoke of the build from the uncommitted source ran all four variants to t = 2 (under 1 s each, scratch specs,
    not a reading). All start lines equal W4's.
  - A dry run of a harness copy (fake binary, short timers in the copy, no timeout) gave TALLY lines, one INFORM, FAILS
    detection and graded readings as written.
  - The harness tally counts wall time from harness start, including any gate wait. It can overstate core-h, never
    understate.

## Amendment O1 (written ≈ 09:00 IST 2026-12-02, on Sumit's word relayed by the Bridge: "route 3 option 1 is GO"; before any O1 run): Pped2 Cⁿ sets in D0's one-leg ladder at node 8, read against B2's bars

**Disclosure.**
- Written after D3 (ef0dacd), the projection memo (de67e0b) and the B2 note (d0a0a8a).
- d0_main.cpp already carries this amendment's code (below). A dev build (uncommitted, guard passed) ran the Kepler control
  only, as a smoke: the new D/D′ readings on both set types, about 15 min in total. All exact Taylor models were CONTAINED
  and all shifted ones EXCLUDED. That is not a reading. No MN pass with the new code has run.

### What O1 measures
- **At node 8:** Taylor models in s (β = β̄ + (w/2)s) of the derivatives along the centre curve u(s) = u0 + y(s).
  - **D[r][j] = ∂Φ_r/∂u_j**, with r ∈ {x, p_x} and j ∈ {a, b}. This is D_8.
  - **D′[r][j] = d/dβ D[r][j] = Σ_c ∂_c∂_jΦ_r · u′_c**, with u′ = (a′(β), b′(β), 1). This is D′_8.
- **The Taylor models.**
  - Coefficients come from the THIN jet at u0.
  - The remainder R = part1 + part2 (+ trunc for D′):
    - part1: the s-degree > q part of the thin sum;
    - part2: Lagrange, Σ_{|α|=q+1} |∂^α g|_S/α! |y|^α, from the SET jet over S;
    - trunc: the bounded tail of the products with the exact polynomials u′_c.
  - Degrees and jet orders:
    - D at degree q needs thin order q+1 and set order q+2;
    - D′ at degree q needs thin order q+2 and set order q+3;
    - with thin order 3 and set order 4: D at q = 1, 2 and D′ at q = 1.
- **The set:** MpCnPped2Set = CAPD's CnRect2Set with FactorReorganization<InverseQRPolicy>. That is the same policy as D3
  check 3's MpC0Pped2Set, in the Cⁿ set, selected by the spec key `setcn pped2`.
  - It is declared before proof_guard.h, which poisons the bare template name. Its scalar is MPFR, and
    check_proof_object.sh still checks the object.
  - CnRect2Set.hpp is included for the template bodies, because the library ships only its own policy instances.
- **Ball terms (BALLD), descriptive:** Σ_{j′} |∂_{j′}D|_S·rball and Σ_{j′,c} |∂_{j′}∂_c∂_jΦ|_S·sup|u′_c|·rball.
- **Values** (D0's REM lines at q = 3 from set order 4): descriptive, against the B2 note's value range 1e−9 (GUESS,
  pessimistic) to 7e−5.

### The bar (fixed now, as numbers)
- **Node 8's share of B2:** rad(TTERM 8) ≤ **5.0e−4**. That is half of |t′| = 1.0021e−3, the B2 note's split.
- **ρ8**, the first-order radius of TTERM 8 that node 8's Taylor-model remainders imply (CHECKED form; the note's §6 check
  reproduced D5d's TTERM 8 radius to 0.4%):

      ρ8 = [radDP_x·|v_px| + radDP_p·|v_x| + |a_x|·radV_p + |a_p|·radV_x] / v_px²
      radDP_r = Σ_j R_{D′}[r][j]·|v_8,j|,   radV_r = Σ_j R_D[r][j]·|v_8,j|

  - The constants are D5d mids (CHECKED): v_x = 1.868157064028108, v_px = −3.723157579608754e11,
    a = VTERM 8 = (3.841036799480788e10, 1.044571581292076e11).
  - v_8 is measured by K-v8 below.
  - ρ8* = the minimum over the D degree (q = 1, 2), with D′ at q = 1.
- **For orientation only (INFERRED, d0a0a8a):** R_{D′} ≲ 5e−4 to 1.3e−2 and R_D ≲ 1.7e−3 to 4.5e−2 per entry. Once
  K-v8 has measured v_8, ρ8 replaces both.

### Readings (per measured w)
- **MEETS:** ρ8* ≤ 5.0e−4.
  - At this w, node 8's degree-1 derivative Taylor models fit node 8's share of B2. Route 3's one leg is NOT blocked at
    node 8 for this w.
  - The projection P(w) = 2.97 h × c₈(4)/c₈(2) × (0.06/w) is then read in D0's bands: TAMED ≤ 120, PARTIAL 120–1200,
    BLOCKED > 1200 core-h.
    - c₈(4) is the stage's measured Pped2 set-order-4 wall.
    - c₈(2) is K-R's measured Rect2 order-2 wall. That is an INFERRED proxy: a different w and set type.
  - D0's lower-bound caveat stands: node 7's share, the other returns, the Krawczyk and the ball are not measured, so
    MEETS is necessary, not sufficient.
- **MISSES:** the passes complete but ρ8* > 5.0e−4. Degree-1 D′ models are too wide at this w; route 3 needs a higher
  degree (set order ≥ 5) or a smaller w. ρ8*/5e−4 is reported.
- **UNREADABLE:** the stage's set pass errors, or REMD/REMDP lines are missing. The Pped2 Cⁿ set cannot carry node 8
  at this w.
- **INVALID:** any control below fails. Nothing is read, and the harness starts no further pass (a pause, not a kill).

### Controls (each can fail)
- **K-P:** the Pped2 C0 rerun of d3_c0_pped2.spec (diag0) with the new binary. Every WID and WIDEND line must equal the
  committed capd/dev_out/d3/d3_c0_pped2.out.
- **K-R:** the Rect2 Cⁿ rerun of d2_w1e-4.spec (diag) with the new binary. Every WID, WIDEND and WIDPOINCARE line must
  equal the committed capd/dev_out/d2/d2_w4.out. (The new SETCN line is not compared.)
- **K1 (Kepler, w = 1e−2, setcn pped2, dread 1, nset 2 3 4):** every K1 line and every K1D line CONTAINED.
- **K1p (shifted, nset 4):** every K1 line and every K1D line EXCLUDED.
- **K2:** coverplant FIRED.
- **K3p:** nanplant on Kepler with setcn pped2 must be REFUSED with the finiteness message ("non-finite").
- **K-v8 (thin order 2 at D5d's node-8 centre, β̄ = 5e−9, setcn rect2, T_stop = D5d's node-8 tstop 377.63445076275184):**
  - v_8 = D_8⁻¹ v_9, with v_9 = D5d's V line (mid ± width/2).
  - **PASS** iff mid(D′_8 v_8) lies inside D5d's VTERM 8 enclosure (mid ± width/2) in both components, with D5d's
    certified z′_8 (ZPRIME 8 mids).
  - It can fail: a different map, coordinates, or second-derivative convention from r1_dev would put it outside.
  - It gives ‖v_8‖₁ for ρ8. A FAIL is INVALID: ρ8 rests on v_8.
- **Gate-control table:**
  - The D/D′ Taylor-model construction runs in K1 and K1p (Kepler, exact).
  - ρ8 and K-v8 are target-only by nature (they need D5d's chain).
  - The coverage and finiteness gates run as in D0.

### The ladder (fixed now)
- **Stage 0 (controls):** K-P, K1, K1p, K2, K3p, K-R. Then **Stage 1:** K-v8. If any control FAILS, PAUSE: no Stage A,
  and the Bridge is asked.
- **Stage A (w = 1e−2):** stageA2_w1e-2.spec with setcn pped2, dread 1, qthin 3, nset 4, and jets dumped (checkpoints).
- **Stage B (exactly one branch):**
  - **B1** if A MEETS: w = 3e−2.
  - **B2** if A MISSES or is UNREADABLE: w = 1e−3.
  - The centre cubic is re-expanded exactly about the new β̄ (1.5e−2 or 5e−4). Its coefficients are in the specs.
- **Nothing beyond Stage B without a new registration.**

### Cost, spend and value gate (estimates, not limits; no caps, no kills)
- **Estimates:** K-P 0.04 h; the Kepler controls ≈ 0.3 h; K-R ≈ 0.52 h; K-v8 ≈ 0.64 h (thin order 2 scaled from A-1's
  thin order 3, 6138 s).
- **Stage A:**
  - thin order 3 ≈ 1.7 h (A-1 measured);
  - set order 4 ≈ 6.8 h, taking the Kepler smoke's set-4/thin-3 ratio of about 4;
  - plus up to ≈ 3 h if it blows up like Rect2.
  - So ≈ 8.5 h (6–12).
- **Stage B:** ≈ 8.5 h (6–12).
- **Total ≈ 19 h (14–26).**
- **Tally:** the running core-h tally starts at 19.69, plus the Kepler dev smoke (≈ 0.25 h), so 19.94.
  - It prints every 30 min and at each pass end.
  - **ONE INFORM line past 2 × 19 h = 38 h** of O1 wall, then it carries on (the Bridge's mechanism: inform only, never
    a stop).
  - A watcher in Quantum's session relays INFORM lines to the Bridge.
- **Value gate (the projection passes 12 h).**
  - **Why:** Sumit's GO. Option 1 is the cheapest test of whether a one-leg route 3 survives with the set type that cut
    the C0 wrapping about 100× (D3 check 3). A MISS or UNREADABLE saves the 2–4 weeks of building multiple shooting
    blind.
  - **Premortem:**
    1. The Pped2 Cⁿ set still blows up at 1e−2. Stage A is then UNREADABLE, which leads to B2.
    2. The jets' own wrapping is wide even when the C0 part is tight. That gives MISSES.
    3. K-v8 fails on a convention mismatch with r1_dev. That is a pause.
    4. Set order 4 costs more than ×4 thin. That is informed at 38 h.
- **Pause date:** D0's 2026-12-12 18:00 IST (pause only).
- **Check-ins to the Bridge:** at Stage A's thin-pass end (≈ 20%) and at Stage A's end (≈ 55%).
- **Machine:** Mac mini, 1 core, nice 10, sequential, via tools/guarded_launch.sh with the stamped binary.
- **Load gate** (a start gate before each pass; it waits and never kills):
  - summed niced CPU % + 100 ≤ L, with L = 900 before 2026-12-02 12:00 IST and **L = 800 from then on** (Sumit's
    office day: an 8-core fleet limit) until the Bridge changes it;
  - a FLEET line every 30 min;
  - ONE INFORM if, after 12:00, the fleet's niced total exceeds 800 while an O1 pass runs. That is inform only: the
    running pass is never stopped.
- **O1 implementation note (≈ 09:06 IST, before any O1 run).**
  - **Code (d0_main.cpp):**
    - phiJet's Cⁿ pass becomes a generic lambda over the set type (rect2 | pped2; a SETCN line names it);
    - the D/D′ Taylor-model helpers (tmOf, tmD, tmDP) and the Kepler exact series (kepExact);
    - mode v8;
    - REMD / REMDP / K1D / BALLD lines;
    - set jets are kept for the readings.
  - **Specs:** capd/d0_specs/o1_{k1,k1p,k3p,v8,A_w1e-2,B1_w3e-2,B2_w1e-3}.spec.
  - **Reader:** o1_read.py, with self-test o1_read_test.py PASS on every reading, the projection, and a K-R/K1 failure
    case. **Harness:** o1_run.sh.
  - **Dev smokes (not readings):**
    - Kepler, both set types, shifted and unshifted: all exact Taylor models CONTAINED, all shifted EXCLUDED. The
      coefficients match the closed forms (e.g. 2·x0·v0²/μ0 = 2.8657).
    - A dry run of a harness copy (fake binary, short timers, gate skipped in the copy, no timeout) went through
      controls → K-v8 → A → branch B1 with the TALLY and INFORM lines as written.
  - **Risk not in the premortem:** B1/B2 keep D0's T_stop 375.634. If node 8's return at some β in [0, 3e−2] came
    before T_stop, the pass would stop with "section coordinate at Tstop not certified". That would read UNREADABLE for
    a T_stop reason, not a set-type reason, and would be reported as such.
- **O1 load-gate change (≈ 09:10 IST, the Bridge's ruling; before any O1 pass ran).**
  - The clock rule (L = 900 before 12:00, 800 after) is replaced: L is read at every gate check from the untracked
    file `scratch/fleet_core_limit` (one integer, CPU %; gitignored). A missing or non-integer file means WAIT.
  - Quantum writes the values the Bridge relays: 900 now, 800 at 12:00 today (today only). The Bridge relays the
    evening value by hand.
  - The fleet INFORM is now one per value of L (niced total > L while an O1 pass runs; inform only).
  - The first harness (PID 35280, launched 09:06 at 9b25db5) was stopped by its exact PID while it WAITED at its first
    gate, before any pass started (logged in scratch/own_process_stops.log). It is relaunched from this commit.
- **O1 start-gate change (10:25 IST, the Bridge's ruling; after the controls, before K-v8).**
  - O1 is Sumit's first priority today. The gate is now "summed niced CPU % (the fleet without O1) ≤ L", replacing
    "niced + 100 ≤ L". O1 may put the fleet about 100 over L for a while. Cuspis's office controller pauses its newest
    Mac lane after 10 minutes over 800, so the fleet comes back under L with O1 running. The FLEET INFORM line is kept.
  - L until 12:00 today: 1000 (written 10:24). The 12:00 writer still puts 800.
  - The harness from eac84f8 (PID 36605) was stopped by its exact PID at 10:24:47 while it WAITED at the gate before
    K-v8: no pass was running, and Stage 0 had ended with O1 CONTROLS PASS (logged in scratch/own_process_stops.log).
    Its log, dev_out/o1/o1_run.log, is kept as it is.
  - It is relaunched from this commit with `--resume-v8 1.28`. That skips Stage 0 only if dev_out/o1/o1_controls.read
    holds "O1 CONTROLS PASS", and it adds the earlier wall (09:08:15 to 10:24:47 = 1.28 h) to O1's wall, so the tally
    and the 2× INFORM count all of O1. The new log is dev_out/o1/o1_run2.log. No reading, spec or pass changes.
- **2026-12-04 (the Bridge's ruling (b)): reader fix, before B2 ends.** Stage A ended at 12:17:44 with rc 4 ("RESULT d0 mn REFUSED_OR_ERROR Interval error: MpInterval Function sqrt(x) - domain error"). o1_read.py then crashed in v8(): it read the second component of v_8 from token 3 of the "KV8 v8" line, which d0_main prints as "KV8 v8 V0 w W0 V1 w W1 …", so token 3 is the width marker "w". The registered self-test used a made-up line without the widths and did not catch it. No reading line was written; the harness went to BRANCH B2, which is also what UNREADABLE gives (B1 only on MEETS).
  - The fix is a NEW file, o1_read_v2.py: the one change is that V1 is read from token 5 when token 3 is "w". o1_read_v2_test.py runs the old cases plus the real KV8 v8 line copied from o1_run2.log line 12; o1_read_v2 must parse it and o1_read must fail on it. Output o1_read_v2_test.out: "O1 READER V2 SELFTEST PASS".
  - o1_read.py, o1_run.sh and the running harness (PID 72355; B2 since 12:17:44) are not changed. The harness will call o1_read.py again when B2 ends and will crash the same way. Both stages are then read by o1_read_v2.py and reported as such.
  - Stage A's reading by the registered rule with this fix, reconstructed in a scratch copy before this commit: "O1 READING w 1e-2: UNREADABLE (stage did not finish: RESULT d0 mn REFUSED_OR_ERROR Interval error: MpInterval Function sqrt(x) - domain error)". It is re-read by o1_read_v2.py at B2's end, for the record.
  - Where the error came: the log shows only that it came in the set pass (order 4, pped2, after SETCN pped2), which ran from about 2026-12-02 12:54 (after the thin order-3 pass of 7134.9 s) to 12:17:44 on 12-04, about 47.4 h. The mn mode prints no per-step lines, so no box, step or time is in the log; the sqrt argument interval was [−0.294, 46.2].

## Amendment S (written 2026-12-08 ≈ 22:40 IST, on Sumit's word relayed by the Bridge: "use tonight's learning to close the open Route 3 D0 loop"): D0 on thin β slices. Step 1 registered here, before any of its code or runs; steps 2–4 get their own amendments.
**Context.**
- O1 ended UNREADABLE at both widths (ff1ac22).
- The stretch diagnostic (O1_STRETCH_DIAG_PREREG.md, 4c46bc3): the true dynamics are mild, and Neon's γT ≈ 105 is withdrawn.
- The wrap log (O1_WRAP_LOG_PREREG.md, 197d4d4): the failure is the interval Jacobian over the set feeding the set's own width back into itself. Precision, the frame, the jets and real curvature are ruled out.
- The split ladder (O1_SPLIT_LADDER_PREREG.md, dfa496f): in C0, 74 β slices of the w 1e−2 box all reach T_stop; k ≤ 32 does not.

The aim is to finish D0's measurement, R(q, w) and q(w) at node 8 as defined above, on such slices, and to give the route-3 projection by the registered rule. Nothing is built beyond D0. TS stays closed.

**A floor in the registered projection, from arithmetic alone (no run).**
- The projection is 2.97 h × c₈(q + 2)/c₈(2) × (0.06/w), and c₈ rises with order, so the ratio is ≥ 1.
- A slice of the w 1e−2 box has w = 1e−2/k, so 0.06/w = 6k and the projection is ≥ 17.82·k core-h.
- So by the registered thresholds:
  - TAMED (≤ 120) needs k ≤ 6;
  - k ≥ 68 reads BLOCKED (> 1200) for every q;
  - 7 ≤ k ≤ 67 is at best PARTIAL.
- In C0, every k ≤ 32 failed and k = 74 passed. So unless Cⁿ sets need far fewer slices than C0, the registered reading of a sliced D0 is PARTIAL at best and likely BLOCKED.
- The registered rule prices each piece at 2.97 h (D5d's full C² pass). Step 2 measures a piece's true cost. Step 3 reports both: the registered reading, and the measured-cost projection, pieces × per-piece cost.

### Step 1: Cⁿ slicing check, double (mechanism check; minutes to about an hour)
- **Jet order D0 needs:** set order 4. Stage A has set orders 2, 3, 4 for q = 1, 2, 3 (set order q + 1), and O1 used nset 4. The thin order is 3.
- **Program:** `capd/wrap_dbl` (63f5f9a's source), mode `cnpped2` (O1's set: CnRect2Set with the inverse-QR policy and factor reorganisation), order 4, `split K J`. Same spec (o1_A_w1e-2), torder 15, tol 1e−14, double intervals. Per step it logs hull, seed (mid D·B5·2r0), exc = hull − seed, and the jet widths J1–J4 (CAPD keeps the Cⁿ set's r and B private).
  - The jacPhi width is not exposed by the Cⁿ set, so it is not logged; J1's width stands in for it. This is said again in the result.
- **Pieces (9):** the C0 ladder's worst pieces and the same β places on each grid.
  - k = 32: J 18 (C0's worst at k 32), J 2, J 31;
  - k = 74: J 42, J 5 (max WRAP along t), J 73 (max WRAP at T_stop);
  - k = 128: J 73, J 9, J 127.
- **Runner:** split_run3.sh's pattern (own-PID lanes, memory gate, MEMFLOOR 25%), at ≤ 3 lanes. Only one piece (k 74 J 5) is run first, logged, to time it. The other 8 follow only if that piece's wall projects the 9 under 3 h on 3 lanes; otherwise the projection goes to the Bridge first.
- **WRAP** against each piece's own float cloud (the cl_K_J.tsv of the C0 ladder, which has the same pieces; for k 128 the clouds are made by o1_stretch cloudp, float, seconds).
- **Readings:**
  - Per piece: reaches T_stop or the failure t; WRAP at t 40 and at the last step; J1–J4 widths at the last step.
  - **CARRIES OVER:** every piece at some k reaches T_stop.
  - **PARTLY:** Cⁿ pieces fail later than C0's k = 1 (40.87) but not all reach T_stop at k 128.
  - **DOES NOT CARRY OVER:** some piece at k 128 fails before t 100.
  - The smallest k at which all its pieces reach T_stop goes to step 2.
- Outputs: `capd/dev_out/d0s/`. Local commits. The RESULT section goes in ROUTE3_D0_RESULT.md, and is reported to the Bridge.
