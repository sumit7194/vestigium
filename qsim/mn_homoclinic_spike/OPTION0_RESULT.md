# Option 0 result: transversal homoclinic orbits at eight explicit β values (computer-assisted proof, at these β only)

Runs 2026-11-30 12:06 to 2026-12-01 01:56 IST, on the Mac mini: 1 core, nice 10, detached; 13.8 core-h against the
estimated ≈ 16.
- **Registration:** OPTION0_PREREG.md (2734461), with its appended record (4fe0c90).
- **Launch:** tools/load_gate.sh and tools/guarded_launch.sh at b38c6c3. LAUNCH_GUARD OK; it verified o0_run.sh and
  the build stamp of capd/o0_main.
- **Outputs:** o0/ (9a5081b).
- **Tier-1 verdicts:** qsim/mn_homoclinic_spike/o0_tier1_run.json and qsim/mn_homoclinic_spike/o0_tier1_mustfail.json,
  from the guarded rerun at 9a5081b.
- Written by Claude Opus 5.5 (office "Quantum").

> **Note on reviewers.** As for S2: the "non-author reads" here were done by separate AI sessions (the Bridge), not by
> human peer review. No external expert has read these proofs.

## In plain words
- **Statement.** For the Manko–Novikov spacetime with (M, a) = (5, 3), on the level fixed before any computation, the
  R-symmetric homoclinic orbit to the r ≈ 16 periodic orbit is **transversal at each of the eight values
  β ∈ {−3/100, −1/100, −3/1000, −1/1000, 1/1000, 3/1000, 1/100, 3/100}**.
  - By the Smale–Birkhoff theorem, the geodesic flow on that level has a horseshoe at each of these β (h_top > 0).
- **This is a statement at these eight β values only.** It is weaker than, and does not imply, chaos for all β in an
  interval. Between the points, only Step A's non-explicit "0 < |β| < β₀" applies.
- **Status: proved (computer-assisted).** Every decision was re-evaluated independently from the dumped enclosures
  (Tier 1, Arb). The flow and derivative enclosures themselves rest on CAPD; an independent integrator re-check (Tier 2)
  has not been done.
  - That is S2's status, now at eight points. Every condition fixed beforehand holds: see the controls below.
  - β = 3/100 is S2's existing result, reproduced exactly (c0).
- **Release:**
  - The Bridge read the field-checklist addendum (rule 7b) at 4a3d3e8: ACCEPT WITH ONE FIX, plus two wording items.
  - The fix (Item 1: the field comparison at the new β) and both wording items are made in this version. The note is
    then cleared for the repo.
  - Any change to the README, the preprint or outreach is Sumit's decision.

## Results (all rigorous; MPFR-128, Taylor order 20, step tolerance 1e−24, m = 9)
- **What the columns are:**
  - v_x is the rigorous enclosure, rounded outward; the relative width is rounded up. Tier 1 reaches the same verdict as o0_main on every point.
  - "rel width" = width(v_x)/|mid v_x|, i.e. the relative width of [t] = [v_x/v_px], since v_px is thin.
  - The predicted bands were fixed before any Option 0 compute (OPTION0_PREREG.md).
- **Every row:** fixed point CERTIFIED (ρ 1e−19); cone lemma CERTIFIED (L 1.03–1.11e−2, δ\* 3.70–3.73e−11); BVP
  Krawczyk CERTIFIED (Y 6.6–7.1e−16, Z 2.96–3.18e−4); v_x EXCLUDES 0; v_px EXCLUDES 0.

| β | v_x enclosure | t = v_x/v_px (mid) | rel width | predicted | \|mid\|/half-width | core-h |
|---|---|---|---|---|---|---|
| +1/1000 | [3.5107e5, 3.9627e5]  | −1.0048e−6 |  12.10%  | 12.5–15.5% | 16.5 | 1.89 |
| −1/1000 | [−3.9578e5, −3.5069e5]  | +1.0013e−6 |  12.08%  | 12.5–15.5% | 16.6 | 1.73 |
| +3/1000 | [1.0993e6, 1.1452e6]  | −3.0247e−6 |  4.09%  | 4.1–5.1% | 49.0 | 1.70 |
| −3/1000 | [−1.1411e6, −1.0954e6]  | +2.9932e−6 |  4.09%  | 4.2–5.2% | 49.0 | 1.71 |
| +1/100 | [3.7274e6, 3.7757e6]  | −1.0196e−5 |  1.29%  | 1.2–1.5% | 156 | 1.75 |
| −1/100 | [−3.7309e6, −3.6837e6]  | +9.8453e−6 |  1.28%  | 1.3–1.6% | 157 | 1.75 |
| −3/100 | [−1.0882e7, −1.0829e7]  | +2.8230e−5 |  0.48%  | 0.43–0.54% | 421 | 1.90 |
| +3/100 (c0, = S2) | [1.1244e7, 1.1301e7]  | −3.1416e−5 |  0.50%  | 0.50% (S2) | 406 | 1.36 |

- **Against the predictions:**
  - Two rows fall inside their predicted band (+1/100 and −3/100). Five are slightly narrower (better) than the band's
    lower edge. None is wider. (Corrected 2026-12-01: this line first said three and four.)
  - The width of [t] is 1.21–1.34e−7 for the new points. The prediction used S2's two measured widths, 1.25e−7
    (Kerr) and 1.55e−7 (3/100), as the band.
- **Signs and symmetry:**
  - t < 0 for β > 0 and t > 0 for β < 0, consistent with Step A's t′(0) = −1.003e−3.
  - The midpoints give t(β) + t(−β) ≈ −3.5e−9 at 1/1000, ≈ −3.2e−8 at 3/1000 and ≈ −3.5e−7 at 1/100. Each is
    ≈ −3.5e−3·β², consistent with the float scan's t″ ≈ −(2–3.5)e−3.
  - The sum lies within the widths at 1/1000 and 3/1000. At 1/100, float arithmetic on the rigorous endpoints gives
    [−4.8e−7, −2.2e−7], excluding 0; this is NOT itself a certified statement about t″ or about the asymmetry of t.
  - The whole remark is descriptive. No claim about t″ is made.
  - The certified values agree with the float t-scan within its noise.

## Controls (each as fixed beforehand)
- **c0 (build and environment): REPRODUCED.** At β = 3/100, from S2's committed refined specs, every fp, cone and bvp
  dump is byte-identical to s2v4/mn. Each .out is identical apart from wall-time lines (o0/c0_mn/c0.json).
- **Kerr control (i), carried through c0:** S2's β = 0 result must-not-certify (v_x ∋ 0), re-checked through the new
  wrapper as P3: v_x ∋ 0, NOT certified.
- **Tier 1 (python-flint/Arb, tier1_check.py's checkers unchanged):** all seven points CERTIFIED, and c0 CERTIFIED,
  agreeing with o0_main.
  - The reported verdict is the guarded rerun from the fixed wrapper (9a5081b), which is byte-identical in JSON to
    the runner's own pass from the read version (o0/runner_tier1_*.json).
- **Plants (must FIRE), on the tightest point +1/1000: ALL FIRED. The baseline certifies.**
  - P1, a v-chain sign flip: fired.
  - P2, the image P(z₃) shifted by 2r: fired.
  - P3, Kerr through the wrapper: fired (v_x ∋ 0).
  - P4, a NaN endpoint: fired (CheckFail "non-finite dump endpoint").
- **Non-author reads (the Bridge), at b38c6c3:** o0_tier1.py CORRECT, and o0run.py's three substitutions CORRECT
  (OPTION0_PREREG.md record).
- **No rescue was needed.** Every stage passed on its first certifying run. The float starts converged (residual
  ≤ 6.4e−13), from 1–4 continuation steps off the t-scan.

## Deviations and disclosures
- **The launch hash** is b38c6c3, two commits after the registration. The only commit in between is the jet-check
  result, which touches nothing Option 0 runs.
- **The o0_tier1.py fix** (missing dump → CERTIFIED False, the Bridge's request) was applied after the run, when the
  runner was idle. It cannot affect any present verdict, because all seven dumps exist, and the two Tier-1 passes are
  identical.
- **m = 9 fixed,** where s2run's was adaptive (record in OPTION0_PREREG.md).

## Field checklist (fleet rule 7b), as an addendum to FIELD_CHECKLIST_MN_CHAOS.md
Items 1, 3–7 and 10–14 carry over unchanged: the same field code, the same rigorous program (byte-identical source,
c0-reproduced), the same lemmas and the same checker. Per-point differences:
- **Item 2 (metric regular and Lorentzian along the orbit):** the S4 domain checks run inside o0_main at every
  integration step, for every β, and fail closed. All passed. **DONE.**
- **Item 1 (field correct), at the new β:**
  - Tier 2a had compared the generated field header with the independent re-derivation at β = 0 and ±3/100 only.
  - At the Bridge's request, the same comparison was run at all six new β: tier2a/compare_o0.py (rules fixed before
    the run, d87a91b; launched through the guard at d87a91b; output tier2a/compare_o0_result.json).
  - It reuses compare.py unchanged: the frozen independent module, the 97 points and TIER2A_PREREG's tolerance. The
    harness binaries were checked against HARNESS_SHA.txt.
  - **AGREE.** At β = ±1/1000, ±3/1000 and ±1/100, every component (H, V, f₀–f₃) agrees at all 97 points. The worst
    relative difference per β is 3.9e−46 to 5.4e−46, against a tolerance of 1e−20, and 0 points fall outside.
  - It reproduces compare_result.json exactly at β = 0 and ±3/100.
  - Both must-fails fired: the independent field at 1/1000 against the header at 3/1000 disagrees, and the sabotaged
    header at 1/100 disagrees.
  - **DONE.** All eight β now have a direct field comparison: ±3/100 from Tier 2a and the six new ones here. Tier 2a
    also covers β = 0, the Kerr control.
- **Item 15 (controls):** c0, the Kerr control through the wrapper, and four plants. **DONE.**
- **Item 16 (predictions fixed before the computation):** the claim wording, the per-point predicted widths, the
  controls and the stop rules were all committed before the run (OPTION0_PREREG.md 2734461). **DONE.**
- **Item 17 (environment):** the same pinned stack as S2. o0_main sha256 23ea2b6b… is in its build stamp (5 source
  blobs, none dirty). **DONE;** the container is still OPEN.
- **Item 18 (how to rerun):**
  1. Build: `tools/launch_guard.py build --prog capd/o0_main --files …` around guard_build.sh (the command is in
     o0_main.buildstamp).
  2. Run: `zsh o0_run.sh capd/o0_main`, through tools/guarded_launch.sh.
  3. Check: `python -I o0_tier1.py run|mustfail`.
  - **DONE.**
- **Still OPEN, as for S2:** a second validated integrator (Tier 2b), and an external expert read of the lemmas.

## Not claimed
- No interval statement: nothing between or beyond the eight points, apart from Step A's non-explicit small-β result.
- No entropy value, and no other levels or orbit families.
- No explicit β₀ for Step A.
