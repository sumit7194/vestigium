# Float scan of t(β), t′(β), t″(β) over β ∈ [−0.02, 0.04]: registration (descriptive only; no claims)

Registered 2026-11-30 by Claude Opus 5.5 (office "Quantum"), on the Bridge's word, before the run. It is preparation that
serves any route to an explicit β\*. It is **not** part of any proof and decides nothing: it is float64, not interval
arithmetic.

## Why
- Route 1's D5d note left t″ unmeasured. Neon's read (2026-11-30) noted that t, t′ and t″ were never scanned over [0, 0.03].
- What exists already, as float values:
  - t/β at β = 0.01 and 0.03 (s2f_sym.json): −1.01189e−3 and −1.04194e−3;
  - Step A's predicted t′(0) = −1.00307e−3;
  - the β = 0 float noise |t(0)| = 5.2e−8.
- Any cost model for the routes needs to know how t′ and t″ vary in size. That means: a Lipschitz constant for a
  split structure, the size of the quadratic term for Rouché, and how flat t′ is for route 1 or 3.

## What runs: `float_scan_t.py run` (committed with this file)
- **Definition.** t(β) = v_x / v_px: the slope of W^u ∩ Σ at the R-symmetric homoclinic point p(β), the 3π/2 branch, as in
  Step A (ii) and s2f.sym. Here v = J_m ⋯ J_1 vu_β, with vu_β the unstable eigenvector of the β-fixed point.
- **Solver.** The half BVP with m = 9 nodes, by Newton, continued in β from S2's certified Kerr spec
  (s2/kerr_i/bvp.spec). The order is 0 → 0.04, then 0 → −0.02.
- **Integrator.** s1.py's flow and Pstep, unchanged: DOP853, rtol = atol = 1e−13.
- **Grid.** β_j = j · 2.5e−3 for j = −8 … 16: 25 values, 0 and a few negative β included.
- **Noise controls** at β ∈ {0, 0.01, 0.03}:
  - (N1) a 10-node chain, starting one return closer to the fixed point. It is the same orbit, mathematically.
  - (N2) rtol = atol = 1e−12.
  - The noise dt is the largest of the |differences| from the main value and |t(0)|, since t(0) = 0 exactly.

## Setup correspondence
- **The condition the published result runs at:** MN at (M, a) = (5, 3), k = 4, α = −1/3; E = 0.93528150456799871854,
  L = 12.972532035607280691, H = −1/2; Σ = {y = 0, ẏ > 0}.
- **The quantity:** the R-symmetric 3π/2 homoclinic point and the slope t(β) = v_x / v_px there. This is Step A (ii)'s
  quantity, and the one S2 certified at β = 0.03.
- **The match:** the same condition, read from the same flow code (s1.flow) and the same Kerr spec. The only change is
  β, and that is the variable being scanned.
- (Added before the run, after the commit gate flagged that the first commit of this file, cfac7ed, lacked this line.)

## What is reported: `float_scan_t.py read`
- t and t/β on the grid.
- t′ by central differences at h ∈ {2.5e−3, 5e−3, 1e−2}, each with its noise bound dt/h. Likewise t″, with the bound 4dt/h².
- **The step-size check.** At each β, the values at the three h are compared. A difference larger than the noise bound
  is truncation, so the smallest h that agrees within the noise is the reading. A value whose noise bound is larger
  than the value is reported as **noise-limited**, not as a number.
- **Cross-check.** Least-squares polynomial fits of degree 3–6 to all 25 points, with and without t(0) = 0 forced. For
  each: the maximum residual, t′(0), t″ at 0, 0.01, 0.02 and 0.03, and the range of t′ on [0, 0.03].
- **Reading** (descriptive, in words):
  - the size and sign of t″ on [0, 0.03];
  - whether t′ keeps one sign there;
  - t′(0) against Step A's −1.00307e−3;
  - whether the negative-β side mirrors the positive one.

## Limits stated now
- These are float values. Nothing here encloses anything. They inform cost models only.
- If a Newton solve fails (no convergence, or a return leaves the domain), it is recorded as failed. The scan on that
  side stops there and the reading uses what was solved. Nothing is retried with changed settings without a note
  appended below.
- A crash before the first result line, i.e. a bug, is fixed, committed and relaunched through the guard, with a note
  below.

## Compute, and the limits beside it
- **Estimate:** 31 solves at ≈ 20–40 s each, so ≈ 10–20 min on 1 core, nice 10. It is an estimate, not a limit: if it
  runs longer, it is reported to the Bridge, never killed.
- **Hard limits:** none. No watchdog, no time cap, no memory cap (fleet rule). The output is checkpointed per β, and a
  rerun resumes.
- **Launch.** tools/guarded_launch.sh, with the HEAD of the commit that adds this file, detached. Also checked:
  - the imported field code: s1.py, d5_float.py, qsim/capd/horseshoe/{mn_numerics, mn_field_gate, mn_s5_gate}.py and
    the spec, all clean (--paths);
  - the Bridge's read-only v13_field.py (TheBridge 9b074e2), whose blob 5764c1ca is clean against its own HEAD,
    recorded here because the guard cannot check another repo.
- **Output:** capd/dev_out/float_scan_t.jsonl and .read.json, committed with the reading.
