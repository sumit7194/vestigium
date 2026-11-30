# The β-jet check of X: result: UNRESOLVED by the registered rule (c-R failed narrowly); descriptive; FLOAT

- **What ran:** JET_CHECK_X_PREREG.md (registered at 57a8e5a, before the run), launched through tools/load_gate.sh
  (load 5.43 + 1 ≤ 7.5) and tools/guarded_launch.sh at 57a8e5a (LAUNCH_GUARD OK).
- **Cost:** 1081 s on 1 core, nice 10. All 48 solves converged (residual ≤ 1e−12), none failed.
- **Outputs:** capd/dev_out/jet_check_x.{jsonl,log,read.json} and jet_check_x_ka.*.
- Written by Claude Opus 5.5 (office "Quantum").

## Controls
- **c-KA (known answer, run first): PASS.**
  - The synthetic pole at 0.1 is recovered: the brackets are [0.0917, 0.1000] and [0.0980, 0.1000], and R_s(0.03) is
    0.0700.
- **c-X2: PASS.** z₁ₓ″(0)/2 = −0.7303, against d5_x2's −0.7305 (rel 2.4e−4).
- **c-R (the two radius brackets must overlap): FAIL, narrowly.**
  - a = 0.04 gives ρ = 29.0 and [B, A] = [0.579, 0.580].
  - a = 0.02 gives ρ = 62.6 and [B, A] = [0.626, 0.626].
  - The brackets are thin because ρ is large, and they miss each other by ~8%.
  - **By the registered rule the reading is UNRESOLVED. No q(w) and no route-3 projection are reported from this
    run.** The read script printed q(w) and projection lines anyway (they are in the .read.json). They are not the
    reading, and are not used anywhere.

## What the run does show (descriptive; these are the registered quantities (1)–(3), not the reading)
- **The Chebyshev coefficients of X decay fast and cleanly to a noise plateau of ~6e−15:**
  - a = 0.04: 3.1, 4.8e−2, 5.9e−4, 1.5e−5, 4.7e−7, 1.6e−8, 6.0e−10, 2.3e−11, 9.3e−13, 4.1e−14, then the plateau.
  - a = 0.02: the same pattern, faster.
- **The low Taylor coefficients** (maximum over the z-components, from the significant part of the series):

  | β₀ | c₁ | c₂ | c₃ | c₄ |
  |---|---|---|---|---|
  | 0 | 1.21 | 0.73 | 0.95 | 1.47 |
  | 0.03 | 1.17 | 0.65 | 0.79 | 1.14 |

  - Successive ratios are ~1.3–1.5 per order, not ~10.
- **Both fits put the nearest singularity near |β| ≈ 0.6.** That is about 6× farther than the convergence radius ~0.1
  GUESSED in ROUTES_COMPARISON_2026-11-30.md §2.
  - The disagreement between the two intervals (0.58 against 0.63) is what c-R catches.
  - A likely cause (a hypothesis, not tested): pre-asymptotic coefficients in short fit ranges (k = 2–8 and 2–6) with
    an algebraic prefactor, which a pure geometric fit ignores.
- **Consequence for the comparison doc:** its §2 projection rested on the GUESSED radius 0.1, and that guess is now
  contradicted by both intervals. So §2's "~800–1500+ core-h" should not be relied on either way. This run does not
  replace it with a number, because the reading is UNRESOLVED.

## What would resolve it (for the Bridge to rule on; nothing is done post hoc)
- **Candidates:**
  - a third interval (e.g. a = 0.08, the same N);
  - a fit with an algebraic prefactor, c_k ~ C k^γ ρ^−k;
  - or the registered rule kept as it is, with route 3's projection left open until the D0 measurement.
- Any of these would be a new, registered step.
