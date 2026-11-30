# The β-jet check of X: registration (descriptive only; FLOAT; no claims)

Registered 2026-11-30 by Claude Opus 5.5 (office "Quantum"), on Sumit's ruling relayed by the Bridge ("Option 0 + the
jet check"), before the run.
- **Purpose:** measure how fast the β-Taylor coefficients of the BVP solution X(β) grow, i.e. the distance to its
  nearest complex singularity. That fixes q(w), the Taylor-model degree that route 3 needs for a piece of width w
  (ROUTES_COMPARISON_2026-11-30.md §2, 4998227).
- It decides nothing about chaos, and is not part of any proof.

## Method, and one stated deviation
- **What is computed.** X(β) = (u, z₁, …, z₈), m = 9: float_scan_t.solve, the same solver and integrator as the t-scan
  (FLOAT_SCAN_T_PREREG.md).
- **Where.** At the N = 24 first-kind Chebyshev points of [−a, a], for a = 0.04 and a = 0.02: 48 solves, continued from
  the nearest solved β.
- **Deviation from the ruling's wording ("a Float64 β-jet").** The jet is read by **Chebyshev interpolation of float
  solves**, not by jet transport through a series integrator.
  - Reason: X is float-accurate to ~1e−13 at the nodes, measured from the t-scan's N1/N2 controls (main vs rtol 1e−12:
    ≤ 9e−14; main vs the 10-node chain: ≤ 3e−14). So the Chebyshev coefficients resolve the decay over ~12 decades
    with no new integrator code.
  - Jet transport would need a new truncated-series ODE integrator with section crossing, i.e. days of code and its
    own bugs.
  - The quantity is the same: the decay of the coefficients, hence the radius and the Taylor coefficients.
- **Read:**
  - (1) The Chebyshev coefficients, as a maximum over the 16 z-components, and the noise plateau, which is the median
    of the last 6.
  - (2) A geometric fit over the coefficients > 100× the plateau. This gives the Bernstein parameter ρ and the bracket
    [B, A] = a(ρ ∓ 1/ρ)/2 for the distance from 0 to the nearest singularity.
  - (3) The low Taylor coefficients c₀ … c₄ at β₀ = 0 and 0.03, from the significant part of the series only.
  - (4) R_s(β₀): the distance from β₀ to the a = 0.04 ellipse (conservative). Then M = max_{k=2..4} |c_k| R_s^k, and
    the least q with M x^{q+1}/(1 − x) < 1e−10, where x = (w/2)/R_s and 1e−10 is the BVP node ball (D5d).
  - (5) The route-3 (3b) projection, as in the comparison's model, now for both signs:
    (0.06/w) × 9 × 28 min × C(q + 7, 5)/21, at each w ∈ {1e−4, 1e−3, 1e−2, 3e−2}, using the larger q of the two β₀.

## Controls
- **c-KA (known answer)** runs first, in the same process and through the same read. The input is a synthetic X with a
  simple pole at β = 0.1, plus 1e−13 noise.
  - PASS iff both brackets contain 0.1 and R_s(0.03) is within 2% of 0.07.
  - It passed in development (brackets [0.0917, 0.1000] and [0.0980, 0.1000]; R_s 0.0700). A FAIL in the run makes
    the reading INVALID.
- **c-X2 (cross-check):** z₁ₓ″(0)/2 from the series must agree within 3% with d5_x2's float −1.461/2
  (d5d_x2_float.out). Otherwise INVALID.
- **c-R (radius consistency):** the a = 0.04 and a = 0.02 brackets must overlap, since the singularity is a property
  of X, not of the interval.
  - If they do not overlap, the decay is not governed by one singularity, and the reading is **UNRESOLVED**: no q(w)
    and no projection are reported.
  - If the fit has fewer than 3 coefficients above 100× the plateau (very fast decay), the radius is reported as
    "≥ the largest resolvable", and q(w) as an upper bound.

## What each outcome means for route 3 (the readings of ROUTE3_TM_PREREG_DRAFT §4, with the comparison's fix)
- **TAMED (best projection ≤ 120 core-h):** route 3 is worth registering. The D0 measurement (node 8 with the ball at
  that q) comes next, on Sumit's word.
- **PARTIAL (120–1200 core-h):** route 3 is feasible only as a multi-week single-core campaign. That is Sumit's call.
  The D0 measurement would price it before any build.
- **BLOCKED (> 1200 core-h at every w):** route 3 is not pursued on this machine. Option 0 stands as the explicit
  result.
- **Caveat on every reading:** this q is a **lower bound** on route 3's needs. It covers only the centre's truncation
  against the ball, not the D_k or D′_k models' widths, and the cost model's linear-in-coefficients scaling is an
  inference from two points (C² 28 min, C³ 65 min). So a TAMED reading is necessary, not sufficient. A BLOCKED reading
  is robust.

## Setup correspondence
- **The condition the published result runs at:** the same MN condition as Step A and S2: (M, a) = (5, 3), k = 4,
  α = −1/3, the registered E and L, Σ = {y = 0, ẏ > 0}.
- **The quantity:** the BVP solution X(β) on the 3π/2 R-symmetric branch, the object route 3 would carry in β.
- **The match:** the same solver and spec as the t-scan. Only β varies.

## Compute and limits
- **Estimate:** 48 solves at ≈ 25 s, so ≈ 20–25 min on 1 core, nice 10. It is an estimate, not a limit; if longer, it
  is reported, never killed.
- **Hard limits:** none (no watchdog, time cap or memory cap). Checkpointed per solve; resumable.
- **Launch:** under the office-hours rule. The 1-min load + 1 ≤ 7.5 is checked first; if it fails, the launch waits.
- **Through the guard:** tools/guarded_launch.sh at the commit adding this file, detached, with --paths for the
  imported field code (as the t-scan).
- **Outputs:** capd/dev_out/jet_check_x.{jsonl,log,read.json} and _ka.*, committed with the result.
