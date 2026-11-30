# Float scan of t(β), t′, t″ on [−0.02, 0.04]: result (descriptive only; FLOAT; no claims)

- **What ran:** FLOAT_SCAN_T_PREREG.md (registered at cfac7ed and da3926c, before the run), launched through
  tools/guarded_launch.sh at da3926c (LAUNCH_GUARD OK).
- **Cost:** 717 s on 1 core, nice 10. All 25 main solves and all 6 noise controls converged (residual 2–9e−13).
- **Outputs:** capd/dev_out/float_scan_t.{jsonl,log,read.json}.
- **Before the launch:** the guard refused the first attempt because 8 untracked development scripts sat beside the
  launched script. Nothing imports them (checked). They were moved, not deleted, to the gitignored
  scratch/mn_spike_untracked_py_2026-11-27/, and the relaunch was OK. No setting changed.
- Written by Claude Opus 5.5 (office "Quantum").

## Reading (as registered: words, float, informs cost models only)
- **The float noise is dt = 3.8e−7.** It is the largest of the control spreads and |t(0)| = 2.7e−8:
  - N2 (rtol 1e−12) at β = 0.01: 3.8e−7;
  - N1 (10-node chain) at β = 0.03: 2.5e−7.
  - That is ~7× the 5.2e−8 quoted from s2f_sym.json. One β = 0 value had understated it.
- **t′ keeps one sign on all of [−0.02, 0.04]** (central differences, h = 1e−2, noise ±4e−5):
  - from −9.6e−4 at β = −0.01 to −1.09e−3 at β = 0.03;
  - the fits give a t′ range on [0, 0.03] of [−1.081e−3, −0.999e−3], so it varies by ~8%.
- **t′(0) against Step A:** the fits of degree 3–6, with and without t(0) = 0 forced, give −0.9990e−3 to −1.0055e−3.
  Step A's prediction is −1.00307e−3, inside that spread (≤ 0.4%).
- **t″ by differences is NOISE-LIMITED at every h and β.**
  - The 4dt/h² bounds are 0.24, 0.06 and 0.015 at the three h.
  - Every difference value (|t″| ≤ 0.15) lies within its bound.
  - So no difference-based number is reported, as registered.
- **t″ from the fits** (all 25 points, maximum residual 3.1–3.5e−7, i.e. at the noise):
  - It is **negative throughout [0, 0.03] in every fit**, between −1.8e−3 and −3.6e−3.
  - The degree-to-degree spread is ~±30%, so t″ ≈ −(2–3.5)e−3.
  - t‴ is not resolved.
- **The two sides of β = 0 are consistent with one smooth t.**
  - t is not odd. For example, t(0.02) + t(−0.02) = −1.35e−6 ≈ t″·β², which gives t″ ≈ −3.4e−3, consistent with
    the fits.
  - The negative-β differences, t′ ≈ −(0.91–0.99)e−3, continue the positive side's trend.
- **Against S2's rigorous t(0.03) ∈ [−3.1494e−5, −3.1338e−5]:**
  - the main float value −3.1100e−5 is 2.4e−7 outside, which is within dt;
  - the controls, −3.1354e−5 (N1) and −3.1322e−5 (N2), are inside or within 2e−8 of it.

## What it informs (inferences, not results)
- **The quadratic term is small.** |t″|/|t′| ≈ 3, so over [0, 0.03] t′ changes by ~8–10%. A Rouché disc's
  quadratic-only reach is R < 2|t′(0)|/|t″| ≈ 0.6–1, if t is holomorphic there. Higher terms are unknown.
- **Float t′ is not near 0 anywhere on [−0.02, 0.04].** The routes' difficulty is enclosure width, not a near-degenerate
  t′.
- **Float differences cannot measure t‴ or X‴ at this noise.** Any route that needs them must get them from jets or
  Taylor models.
