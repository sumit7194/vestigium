# vestigium v2026.12.01: chaotic geodesics in the Manko–Novikov spacetime, now at eight explicit β (computer-assisted proofs; AI-assisted)

**DOI:** this version's DOI is shown on its Zenodo record (a release cannot contain its own DOI). Concept DOI, all
versions: [10.5281/zenodo.24602463](https://doi.org/10.5281/zenodo.24602463). The previous version is
v2026.11.28, doi:10.5281/zenodo.24602464; its notes are in RELEASE_NOTES_v2026.11.28.md and still apply.

## New in this version
**(iii) Eight explicit β: chaos at each value, by the same computer-assisted proof.**
- **The statement.** For the same setting (M = 5, a = 3, the same energy level and section), the R-symmetric homoclinic
  orbit to the r ≈ 16 periodic orbit is transversal at each of β = ±1/1000, ±3/1000, ±1/100 and ±3/100. Hence there
  is a horseshoe and positive topological entropy at each of these β.
  - **This is a statement at these eight values only.** It does not imply chaos for other β, or for every β in an
    interval. Away from the values only the small-β theorem (ii) applies, on its non-explicit range 0 < |β| < β₀.
- **The program is the β = 3/100 proof's**, from the identical source, rebuilt. Before any new value was run, it
  reproduced the β = 3/100 enclosures byte for byte.
- **The transversality signal**, relative width of the slope t = v_x/v_px:
  - 12.1% at ±1/1000;
  - 4.1% at ±3/1000;
  - 1.3% at ±1/100;
  - 0.48% at −3/100.
  - The widths were predicted before the runs. Two of seven landed inside their predicted bands and five slightly
    below them (narrower); none was wider.
- **Checks:**
  - every decision made after integration was re-evaluated in Arb from exact dumps, with the same verdicts (the
    integration itself rests on CAPD);
  - four planted errors were rejected;
  - Kerr, run through the new checker, is not certified;
  - the independent field agrees at all eight values (worst 5.4e−46 relative).
- **Files:** qsim/mn_homoclinic_spike/OPTION0_PREREG.md, OPTION0_RESULT.md, o0run.py, o0_run.sh, o0_tier1.py, o0/,
  tier2a/compare_o0.py.
- **Cost:** 13.8 core-h on one core.

**Also recorded (no new claims):**
- **Route 1** for an explicit β₀ (box and parallelepiped enclosures) is not informative at its registered 1% bar:
  measured relative width 295 at w = 1e−8 (ROUTE1_DEV_LOG.md, D5d; ROUTE1_STOP_OR_GO_2026-11-30.md).
- **A paper comparison of routes** (ROUTES_COMPARISON_2026-11-30.md), and a float scan of t, t′, t″
  (FLOAT_SCAN_T_RESULT.md).
- **A β-jet check** of the boundary-value solution: UNRESOLVED by its own fixed rule (JET_CHECK_X_RESULT.md).
- **A registered measurement** for route 3 (ROUTE3_D0_PREREG.md). Its development code (capd/d0_main.cpp) and its
  development-build controls are on record; no stage has run.
- **Launch tooling:** tools/launch_guard.py and tools/guarded_launch.sh. No launch proceeds unless HEAD is the named
  commit and every file run is committed, with compiled programs admitted only by a build stamp. There is also
  tools/load_gate.sh.

## Unchanged limits
- No entropy value. One black hole, one orbit family, one energy level.
- β₀ is not explicit.
- The flow enclosures rest on one validated integrator (CAPD).
- Every check described as independent was done by a separate AI session or system, not by human peer review. No
  external expert has yet read the proofs.

## AI assistance
As in v2026.11.28: Claude (Anthropic) and Gemini (Google), under the repository owner's direction.
