# Route-1 pilot: registration (written BEFORE any pilot code computes a target number)

Written 2026-11-28 by Claude Opus 5.5 (office "Quantum").
- GO: Sumit via the Bridge, 2026-11-27 ("the route-1 pilot, as you scoped it").
- Inputs:
  - EXPLICIT_BETA_ROUTES_DRAFT.md (route 1 and "the blocker");
  - ROUTE1_LEMMA_DRAFT.md: read CORRECT after F1. **Its use here is CONDITIONAL on F2**, a read at source of the
    parameter-dependence citation in (0). No certifying claim may rest on it until F2 closes.
- **This file is for the Bridge's read. No run starts before that read.**

**SETUP CORRESPONDENCE.** The pilot runs at the conditions of the S2 claim, at its Kerr end:
- M = 5, a = 3 (k = 4, α = −1/3); S2's E and L; H = −½;
- section y = 0, upward;
- S2's R-symmetric half BVP at the 3π/2 zero, with m = 9;
- the same header gen/mn_field.h (4c1c7b57), whose field Tier 2a re-derived (AGREE);
- β ∈ [0, w], at the Kerr end of the interval an explicit β* would cover.

## Gate paragraph (fleet practice)
- **What it decides.** Whether route 1 (an explicit β* reaching S2's 3/100, giving chaos for every 0 < |β| ≤ 0.03) is
  affordable.
- **Why measure first.** Its cost is unknown over four orders of magnitude (10¹–10⁵ core-h), because the long return
  wraps enclosures by ~1.15e7 × the set size (S2-0).
- **What the pilot measures:** how the width of the enclosure of t′ over a β-interval grows with the interval's width
  w, once the remedies are in (segmented returns, β carried affinely).
- **Cost:** ≤ 12 core-h measured, the cap.
- **Premortem:**
  - (a) Segmentation doesn't remove the wrapping, so the widths stay ~1e7 × set size → BLOCKED.
  - (b) The lemma's hypotheses (K1, K2) fail at w = 1e−4, because the frame box Z drags with c′ ≈ 1.1 → PARTIAL.
  - (c) The C² cost per pass is ≥ 10× C¹ → the projection explodes.
  - (d) Code bugs: caught by the controls below.

## What is computed (one "pass" per w)
- **Engine.** CAPD C² (Taylor order 20, MPFR-128, step tolerance 1e−24), guard-built (trust rule 1), with the NaN rule
  (v4 helpers).
  - β is carried as a 5th state variable (β′ = 0), so ∂_β is part of the C² jet. No codegen change: the header's c[2]
    is fed from the state.
- **The initial sets carry β affinely.** Each node set is the parallelepiped {z̄_i + z_i′ (β − β̄) + ball} × {β}, with
  z_i′ from the float continuation, not a box in (z, β).
- **Segmentation.** Every return, and above all the long excursion (bvp_pt8, ~319 steps), is split into n_seg time
  segments, with segment nodes as extra BVP unknowns (as control (iv)'s bvp2 did).
  - The pilot runs **n_seg ∈ {1, 20}** on the long return (n_seg = 1 is today's S2 form, and is the comparison).
- **The parametric fixed point.** w_β and c′(β), uniformly over [0, w], by a parametric Krawczyk.
- **Lemma hypotheses (K1)–(K4)** over Z = B × [0, w], with B centred at the true w_β and δ as in S2.
  - This gives H_β, H_uu and H_uβ.
- **The parametric half BVP.** Krawczyk uniform over β ∈ [0, w] (the pattern of control (ii)'s x̂-uniform form), and
  s′(β) by the implicit function theorem.
- **[t′] over [0, w].** From v′ (ROUTE1_LEMMA_DRAFT §4), with interval arithmetic throughout.
- **Values of w:** 1e−8, 1e−6 and 1e−4, in that order. If a smaller w already fails, stop going up.

## Registered outcomes (fixed now)
For each w and n_seg, record:
- rel_width(w) = width([t′]) / |mid([t′])|;
- whether 0 ∉ [t′];
- whether (K1)–(K4) hold;
- core-h.

Readings:
- **TAMED.** With n_seg = 20 at w = 1e−4: 0 ∉ [t′] and (K1)–(K4) hold, and the projection to [0, 0.03] is
  ≤ 120 core-h.
  - Projection = (0.03 / w_max_ok) × (core-h per pass) × 1.5, where w_max_ok is the largest w that certifies.
  - Then a full route-1 registration is drafted for the Bridge and Sumit. That is a new budget; nothing more is
    included here.
- **PARTIAL.** It certifies at a smaller w but not at 1e−4, or the projection is 120–1200 core-h.
  - Report it, with the measured scaling of rel_width(w).
  - Route 3 / Taylor models in β (with Julia TaylorModels allowed by Sumit's rule) become the next design question.
- **BLOCKED.** No w ≥ 1e−8 certifies with n_seg = 20, or rel_width grows like the naive ~1.7e7·w.
  - Route 1 by box enclosures is dead. That is written up, and Step A's non-explicit β₀ stands as the small-β result.
- **INVALID.** Any control below fails.

## Controls (each must behave as stated)
- **(c1) Consistency with Step A.** On the smallest interval, [0, 1e−8], [t′] must CONTAIN Step A's analytic constant
  t′(0) = −1.00307e−3 (the float value). Its interval is [−1.0036e−3, −1.0025e−3], a ±0.05% band.
  - The value uses L″ ≈ 8L₂ − 32L₄. The higher harmonics (L₆ ~ 1e−14, from the observed decay) are negligible but
    NOT rigorously bounded tightly: the certified T₃ bound is loose, at 68% of |L₂|.
  - So this is a consistency control, not a proof input.
  - If [t′] excludes that band → INVALID (a bug on one side or the other).
- **(c2) The S2 point check.** The pass's t at β̄ = w/2 must agree with S2's certified slope at β = 0 (Kerr, control
  (i)), with t(0) ∋ 0, to within |t′|·w plus the enclosure widths.
- **(c3) Sabotage.** With the 3β²(P3² − P2²)/R⁶ G term removed (gen_sab), [t′] on [0, 1e−8] must still contain
  t′(0). The β² term cannot affect the first derivative at β = 0.
  - This is a must-NOT-fire. A change in t′(0) beyond the widths would expose a β-ordering bug.
- **(c4) Lemma self-check.** At w = 1e−8, H_β must be consistent with the float drift of the eigen-slope:
  |h_β| ≲ |d(eigen-slope)/dβ| · δ*-scale, checked in float. This is a sanity check only; it is not a decision.

## Conduct, caps and kill criteria
- **Mac mini:** ≤ 4 single-core jobs at nice 10, detached (setsid/launchd), checkpointed per pass.
  - Pause-only guards: nothing kills a job.
  - A slot request goes to the Bridge before any compute over 30 min.
- **Spend cap: 12 core-h measured.** On reaching it, pause my own PIDs and report. Never kill.
- **25% check-in at 3 core-h:** a status line to the Bridge (core-h only, plus whether the controls passed).
- **Kill criteria (state + date):** STOP and write up if, by **2026-12-06 18:00 IST**, the pilot has not produced
  rel_width for w = 1e−8 with n_seg = 20, or if any control is INVALID twice after fixes.
- **Development before any run** (no compute claims):
  - the C² chain with β as a state variable;
  - segmentation;
  - the parametric fixed point and BVP;
  - the lemma hypothesis checks;
  - a Tier-1-style Arb re-check of the pilot's decision arithmetic, which counts only after a read by a separate AI
    session.
  - Estimated ~1 week of development (not compute).
- **Order:** this registration → the Bridge's read → development → a smoke test on one segment (< 30 min, Kerr) → the
  pilot passes.
- Each step's result is reported. Deviations are disclosed as amendments, appended.

## What this pilot does NOT decide or claim
- No chaos claim for any new β. Even TAMED at w = 1e−4 certifies only [0, 1e−4], and only conditional on F2.
- No claim about route 2 or route 3, beyond the scaling measurement that prices them.

## A1. Control fixes from the Bridge's read (2026-11-28; appended before any pilot code computes a target number)
The Bridge's read accepts the registration once these are folded in.

- **(A1.1) No vacuous passes.**
  - c1 counts as PASS only if rel_width([t′] on [0, 1e−8]) ≤ **1%**. If it is wider, c1 is **UNINFORMATIVE**: reported,
    but neither a pass nor a fail.
  - The same rule applies to c3: the sab field's [t′] must have rel_width ≤ 1% to count.
  - If c1 is UNINFORMATIVE at w = 1e−8, that is itself a finding about the widths, recorded in the outcome reading.
- **(A1.2) (c5): a must-FIRE sensitivity control for the β-linear term.**
  - **The mutation:** feed the field β′ = (1 + ε)β in place of β (the header's c[2]).
    - Then t_mut(β) = t((1 + ε)β), so t′_mut(0) = (1 + ε) t′(0) EXACTLY.
    - This scales the O(β) part of the deformation by (1 + ε). The O(β²) part is also scaled, but it does not reach
      the derivative at 0.
  - **Choosing ε (rule fixed now):**
    - Before any certifying pass, estimate in floating point the expected half-width W of [t′] on [0, 1e−8] with
      n_seg = 20, from a float run of the same chain with interval-like perturbations (finite-difference spread).
    - Set ε := max(0.01, 5W/|t′(0)|), so the predicted shift ε|t′(0)| ≥ 5W.
    - Record W, ε and the float method in an appended note BEFORE the first certifying pass.
  - **Must fire:** on [0, 1e−8], [t′_mut] must EXCLUDE Step A's band [−1.0036e−3, −1.0025e−3] and CONTAIN
    (1 + ε)·t′(0) ± 0.05%.
    - If it does not → **INVALID** (the pipeline cannot see the β-linear term).
  - If ε > 1 is needed, the widths are too large for any β-linear test at this w. c5 is then UNINFORMATIVE and the
    pilot reads at best PARTIAL.
- **Order of runs, updated:** the float estimate of W, then ε recorded, then the smoke test (< 30 min), then the passes
  c1, c5 and c3, then the w-ladder.

## A2. Integration settings, cost calibration and drop order (2026-11-28; the Bridge APPROVED; registered before any pass)
- **Disclosure (g): what was known when A2 was fixed.** The settings below were chosen AFTER seeing development runs:
  - per-return widths at one thin point at dev settings: D ≈ 5e−9 and D² ≈ 5e−7 relative (ROUTE1_DEV_LOG D2);
  - the C² cost: ≈ 10× C¹ per step, ≈ 52 min per near-fixed-point return at production settings, ≈ 10 min at dev
    settings.
  - **[t′] itself has not been computed at any w.** No pass has run.
- **(a) Pilot integration settings:** Taylor order 15, step tolerance 1e−14, MPFR-128, with the same guard
  (trust rule 1) and the same NaN rule (every enclosure checked finite).
  - CAPD enclosures are rigorous at any tolerance; the tolerance changes only the widths. So dev settings can only make
    [t′] WIDER than production would. A PASS at dev settings is conservative.
- **(b) The c1 width bar** (rel_width([t′]) ≤ 1%, A1.1) stays the arbiter.
  - If [t′] is UNINFORMATIVE at w = 1e−8 at these settings, I STOP and report.
  - There is no rescue by raising the settings within the pilot. An UNINFORMATIVE result is itself reportable.
- **(c) and (e): cost calibration, MEASURED.**
  - At the w that decides the reading, run one return at dev settings and ONE at production settings (order 20,
    tolerance 1e−24), from the same start point. That is ≈ 1 core-h.
  - Record the core-h ratio ρ_cost and the width ratio.
  - The projection on line 60 becomes: (0.03 / w_max_ok) × (dev core-h per pass) × ρ_cost × 1.5.
  - If (e) cannot be run inside the spend, the projection is stated as "dev-measured × assumed 5×, uncalibrated", and
    the reading is graded **no higher than PARTIAL**.
- **(d) The ladder is unchanged:** w ∈ {1e−8, 1e−6, 1e−4}, with n_seg ∈ {1, 20}. n_seg = 1 runs only at w = 1e−8 and
  at the w that decides.
- **(f) The drop order, fixed now.**
  - The planned passes are, in order:
    1. w = 1e−8, n_seg = 20: the main pass (c1, c2, c4), the c5 mutated-field pass, and the c3 sab pass;
    2. w = 1e−8, n_seg = 1 (the segmentation comparison);
    3. w = 1e−6, n_seg = 20;
    4. w = 1e−4, n_seg = 20;
    5. at the deciding w, n_seg = 1;
    6. the (e) calibration pair.
  - If the projected cumulative spend would exceed 12 core-h, these are dropped, in this order and only these:
    - **(f1)** item 5 (n_seg = 1 at the deciding w);
    - **(f2)** item 3 (w = 1e−6; the ladder goes from 1e−8 straight to 1e−4);
    - **(f3)** item 2 (n_seg = 1 at w = 1e−8).
  - **Never dropped:** the main pass, the controls c1–c5, and the (e) calibration pair. If (e) itself would not fit,
    the rule in (e) applies.
  - **12 core-h stays pause-and-report:** on reaching it, pause my own PIDs and tell the Bridge. Never kill.
  - If the pilot is still short after (f1)–(f3), the Bridge decides on more spend. Nothing is cut silently beyond this
    list (Sumit's rule: ask, don't ration).
- **Unchanged:** the 25% check-in at 3 core-h, and the kill date 2026-12-06 18:00 IST.

## A3. The enclosure method, fixed before any pass, and a dated disclosure addendum to A2(g) (2026-11-29; the Bridge's two points; registered before any pass)
- **(a) Disclosure addendum to A2(g), dated 2026-11-29.** These are added to the list of what was known before the
  passes:
  - **D3 (2026-11-28):** C¹ derivative enclosures over a set came out ≈ 3e4 × the set size, against a genuine
    curvature ratio of ≈ 2–20 (D2). So box wrapping dominated the plain form. A box evaluation of G lost the
    β-correlation, and the parametric centre ẑ(β) fixed that.
  - **D3b (2026-11-29), at the Kerr end only, with β ∈ [0, 1e−8] and dev settings:**
    - the mean-value form was 1000–4500× tighter than the plain one on every derivative entry;
    - the fixed-point Krawczyk improved from Y 2.6e−10, Z 0.026 to Y 2.2e−11, Z 2.2e−5;
    - the cost was 3.3× the plain form;
    - the D² box enclosures had relative widths of 5–14%.
  - **Not known:** [t′] has still not been computed at any w, and no MN-side (β > 0) set run has been done. No pass
    has run.
- **(b) The enclosure method (fixed now).** It covers every derivative of a return map, a section map or a half-BVP
  map over a SET that a pass uses: the fixed-point DG and D_τG, the lemma quantities (K1)–(K4), the parametric
  half-BVP Jacobian, and everything that feeds [t′].
  - Each such derivative is enclosed by BOTH forms, using the D3b `both` method:
    - (i) the plain form, D over the set, from a C² pass over that set;
    - (ii) the mean-value form, D at the thin centre (a C¹ pass) + D²(set)·(set − centre), with D² from that same C²
      pass.
  - **The reading uses the INTERSECTION of the two rigorous enclosures.** Nothing else is used: no choosing between
    the forms per entry, per w or after seeing a pass.
  - An EMPTY intersection is a bug, and that pass is INVALID. It is not resolved by dropping one form.
  - **Second derivatives over a set** (the lemma's Q_uu, Q_uβ and Q_ββ, and any D² in [t′]) have no mean-value form
    in this pilot, because that would need C³. They use the plain C² enclosure from the same pass, and this is
    disclosed with each result.
- **(c) Reporting.** For every pass, both forms' widths are reported separately (the `DFORM` lines, aggregated per
  quantity), together with the intersection actually used. rel_width([t′]) is computed from the intersection.
  - Where a form is the wider one at some w, that is reported as a finding. It is not hidden by the intersection.
- **(d) Cost.** The measured core-h per pass counts BOTH forms in full: the thin centre passes and every C² set pass.
  The same counting applies everywhere that per-pass cost enters:
  - the 3 core-h check-in;
  - the 12 core-h A2(f) pause-and-ask point;
  - the A2(f) drop-order projection;
  - the TAMED/PARTIAL projection (core-h per pass × (0.03 / w_max_ok) × 1.5, × ρ_cost).
  - The A2(e) calibration pair uses the same `both` method at dev AND production settings, so ρ_cost compares like
    with like.
- **Unchanged:** the A2 settings (order 15, tolerance 1e−14, MPFR-128), the c1 1% width bar as the arbiter, the
  w-ladder, the drop order (f1)–(f3), the outcomes, the controls, the 3 core-h check-in, the 12 core-h pause-and-ask point and the
  kill date 2026-12-06 18:00 IST.
  - The code that implements (b) is capd/r1_dev.cpp as committed with this amendment (mode `fpw`, `both`). The later
    pass code (D4–D6) must call the same `ret2` path, and its own guard-built source is committed before any pass.
- **(e) Wording (the Bridge, 2026-11-29, on accepting A3).**
  - Every "12 core-h" in this file, including "the cap" on line 25 and "Spend cap" in Conduct, means the A2(f)
    **pause-and-ask point**. On reaching it, I pause my own PIDs and ask the Bridge. It never stops or kills a job.
  - Development time estimates (for example "each smoke test under 30 min") are **estimates, not limits**. A run that
    goes longer is reported to the Bridge, never killed.
  - Machine: 1 core on the Mac mini for this work until the Bridge says otherwise.

## A4. A third, identity-based enclosure of F_β (2026-11-29; the Bridge's text; registered before any D5 or [t′] pass)
- **Disclosure.** A4 was written AFTER D4's widths were seen (ROUTE1_DEV_LOG D4). At the Kerr end, w = 1e−8, the A3
  enclosure of F_β had width 2.9e−3, against a true size of about 2e−8, because ∂_βP and (I − DP)c′ cancel at z = 0.
  No D5 or [t′] pass has run.
- **(a) The identity and its check.** F_β(z) = T⁻¹(P_β(w_β + Tz) − w_β), so F(0, β) = T⁻¹(P_β(w_β) − w_β) = 0 for every
  β ∈ B, because w_β is the fixed point (certified by the parametric Krawczyk in the same run).
  - Hence ∂_βF(0, β) = 0. Since F is C¹, this gives F_β(z, β) = ∫₀¹ F_zβ(tz, β)·z dt, where tz ∈ B for z ∈ B.
  - **The interval check (it can fail):** the enclosure of F(0, β) over B is
    T⁻¹(G(ẑ(β̄), β̄) + D_τG·(B − β̄) + D_zG·[−r, r]²). It must CONTAIN 0 in both components.
  - If it does not, or the fixed point is not certified, the identity is not supported, and that pass is **INVALID**.
- **(b) The bound.** |F^i_β| ≤ Σ_j ‖F^i_{z_jβ}‖·δ on Z, with F_zβ enclosed as in D4 (plain C², A3(b)).
  - This enclosure is INTERSECTED with BOTH A3 forms of F_β (the plain one and the mean-value one). It is never used
    instead of them.
  - An EMPTY intersection makes the pass **INVALID**.
- **(c) Reporting.** All three widths (plain, mean-value, identity) and the width actually used are reported for each
  component (the `A4 F_beta` lines).
- **(d) Cost.** It is interval arithmetic on enclosures already computed, so its added cost is negligible. Whatever it
  is, it is inside the measured core-h of the `lem` run, which A3(d) already counts in full.
- **Code:** capd/r1_dev.cpp, mode `lem`, as committed with this amendment.
