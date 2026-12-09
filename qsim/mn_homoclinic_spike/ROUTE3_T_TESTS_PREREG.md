# Route 3 cheap tests T1–T5: registration (written 2026-12-09 ≈ 13:55 IST, before any of their code or runs)

Sumit's cheap steps (relayed by the Bridge, 2026-12-09), after the revised plan ROUTE3_PLAN_REVISED_2026-12-09.md (eaebc9e). Float and benchmark measurements, no claims. Local commits. A projection goes to the Bridge before anything over 3 h. Multi-lane runs only through own-PID lanes ≤ 3 with the memory gate (tmw_run.sh pattern, lane-tested).

**Setup correspondence:** the field d0_main and tm_wall use (blob 152c0d4) and the paper's parameters. Two sets of legs:
- **D0's node-8 leg:** O1 Stage A start, β ∈ [0, 1e−2], T_stop 375.634.
- **S2's certified BVP at β = 3/100:** `s2/mn/bvp.spec`, nodes z₁…z₈ and the leg times tstop. S2 leg k runs from node z_k to the next section crossing; the last leg, from z₈, runs 377.82 to Fix R.

## T3: the ball's first-order effect (Neon's 2A and 2B)
- **Ball radius:** r_N = max(degree-N truncation residual, 1e−11). The residual is estimated from the jet check's measured Taylor coefficients of X(β) (about 1–1.5 per order; JET_CHECK_X_RESULT.md): c_{N+1}·(w/2)^{N+1}, with c_{N+1} taken as 1.5^{N−3} × 1.47 (the measured c₄, extended at the measured ratio). At w = 1e−2: N 4 → 6.9e−12, N 6 → 3.5e−16, N 8 → 1.8e−20. So r = 1e−11 at all three, stated as derived from the measured decay.
- **Method (float, `tm_wall` new mode `ballnorm`):** for each leg, at its start point (S2 legs: the node at β = 3/100; D0's node 8: the piece centre), the variational J1 to the leg's end.
  - K_a = ∂J1/∂a and K_b = ∂J1/∂b by central differences, h = 1e−6, in the section coordinates (a, b) = (x, p_x) through the lift.
  - The third derivatives (for D′) by second differences, h = 1e−4.
  - ‖·‖ is the max entry.
- **Readings per leg:**
  - ε₁ = ‖K‖·r, with the relative ε₁/‖J1‖;
  - ε₂ = ‖D³‖·r;
  - **ε_t = Σ over legs of ε₁/‖J1‖**, the ball's first-order relative width carried into t = v_x/v_px (|v|/|v_px| ≈ 1 since t is small);
  - **β₀ := 2·ε_t / 1.003e−3**, rounded up to the next multiple of 1e−3; reported.
- **Control (can fail):** the same differences on the Kerr periodic orbit (β = 0, one period, start (2.75, 0)). The J1 from the variational equations must match the central-difference derivative of the flow, max relative difference ≤ 1e−6; otherwise T3 is INVALID. A planted wrong h (1e−14, rounding-dominated) must disagree by > 1e−4.

## T2: the three-lever ladder on S2's legs at the range end
- **Method:** `tm_wall` new mode `leg`. Start (x, p_x) = S2's node, fixed in s. β ∈ [0.025, 0.035] (w 1e−2) as the polynomial variable. To the leg's time. N 4 and 6, k 1. Truth on the β curve (33 points), as Stage 1.
- **Reading per leg:** KEEPS if it reaches the leg's end with worst rx and rJ ≤ 3. **T2 PASSES if every leg keeps at N 6.** Legs that fail are reported with k = 2, 4 as needed.
- **Controls:** Stage 1's A and B on the last leg: N 8 with ratios ≤ 1.5, and N 1 must fail.

## T1: D′ on the inner piece
- **Method:** D0's node-8 leg (tm_wall's set) on β ∈ [0, 2.5e−3] (k 4, J 0, the piece nearest 0), at N 4, 6 and 8.
  - D′ = ∂J1/∂β, enclosed by (2/w)·∂_s of J1's Taylor model. Polynomial part only, NON-RIGOROUS: a rigorous version carries ∂J1/∂β by its own dual.
  - Truth: central differences in β (h = 1e−6) of the variational J1 at 33 curve points.
- **Reading:** worst max-entry ratio (enclosure / truth width), and the max-entry absolute error at the centre. KEEPS if ≤ 3.
- **Control (can fail):** the same differentiation on a known polynomial in s must reproduce its derivative exactly (relative 1e−12).

## T5: TaylorModels.jl benchmark (v0.13.1, pinned in scratch/tmjl_env; installed 2026-12-09 13:44, ~137 MB under ~/.julia)
- **API, read at source:** validated_integ / validated_integ3 take an interval box X0 and make every state variable a Taylor-model variable (an assertion in cache.jl: the variable count equals the state dimension). So β is a state with zero derivative.
  - A full rigorous J1 would be a 30-variable system (about 46,000 coefficients per component at degree 4). That is impractical.
  - Route 3 needs only v = J1·v_u, one tangent vector, which is a **10-variable system** (state + one tangent; about 1,001 coefficients at degree 4).
- **Field:** a Julia transcription of mn_field.h, generated mechanically by text transform from the same file (blob 152c0d4). It is checked against the C++ field at 3 points to 1e−13 relative before use; otherwise T5 is INVALID.
- **Run:** D0's node-8 leg.
  - Start: (x, p_x) = the piece centre's start point with radius 1e−11, β ∈ [0, 1e−2], p_y from the shell as an interval (its β-dependence hulled: stated), and v₀ = the leg's start tangent (the β-column of the lift, i.e. ∂z₀/∂β).
  - orderQ 4, orderT 20, abstol 1e−20 (BigFloat) / 1e−12 (Float64). validated_integ3. A pilot to t = 40 first, timed; the full leg only if the projection is under 3 h (otherwise to the Bridge).
- **Readings:**
  - (a) does it reach T_stop (and where, if not);
  - (b) the enclosure width of x and of v's components against the float truth (rx, rv);
  - (c) wall time and memory;
  - (d) **T4:** Float64 against BigFloat (precision 128). Do their enclosures intersect, and does Float64 lose the width?
- **TaylorModels.jl becomes implementation 1** if (a) yes and rx, rv ≤ 10 at BigFloat, within a projected cost per piece ≤ 30 core-h.
- **Control (can fail):** the harmonic oscillator x″ = −(1 + β)x with β ∈ [0, 1e−2] as a state, to t = 2π. The enclosure must contain the exact solution at 5 β values, and a planted shift of 10 × the enclosure's radius must be excluded.

## Outputs
`capd/dev_out/rt/` (T1–T3) and `scratch/tmjl_env/` plus `qsim/mn_homoclinic_spike/tmjl/` (T5 code committed; environment files gitignored). A gate report to the Bridge after all five.

## Amendment G (written 2026-12-09 ≈ 14:05 IST, from the Bridge's relay of a second Gemini review, TheBridge fleet/reads/gemini_main_interval_feedback_2026-12-09.md; before any run named here)
**State at writing.**
- Already run, from this file: T3 (ball term), T2 (S2 legs), T1 (D′ inner piece), the T5 field check and the T5 oscillator control.
- T5 MN smoke to t 2 (Float64, orderQ 4): it reaches t 2 in one validated step, x width 0.01195, wall 46 s including about 15 s of compilation.
- That smoke needed two fixes to my T5 script, both programming errors, not method changes:
  - a TaylorModel1 has no muladd, so the polynomial is now evaluated by plain Horner;
  - validated_integ3 reduces a Taylor-model initial condition to a box (cache.jl), so the start's β-dependence is now carried by a change of variables, as written in t5_mn.jl's header.

**G0, the float error budget at the stitch point (no code; from T3's numbers).**
- Compare ε_t = Σ_legs |∂J1/∂(a, b)|·r/|J1| against |t(β₀)| = 1.003e−3·β₀, at r = 1e−11 (the certificate-scale ball) and at r = 1e−5 (D0's coverage box).
- Reading: CLOSABLE if ε_t ≤ |t(β₀)|/10 at the chosen β₀; otherwise NOT CLOSABLE at that r.
- Also stated:
  - what sets the 1e−5 (it was D0's linear-centre fit residual, sup|t_a| = 1.59e−5, plus the node ball; that is, truncation of the initial curve, not the periodic-orbit or manifold certificate);
  - how many J1 columns t(β) uses (one direction per leg: v = J₈⋯J₁ v_u).

**G1, TaylorModels.jl on the pendulum + J1 toy, before node 8's full leg.**
- The system: q′ = v, v′ = −(1 + p) sin q, V1′ = V2, V2′ = −(1 + p) cos q · V1, p′ = 0. Start q₀ = 1, v₀ = 0, V1 = 1, V2 = 0, p ∈ [−0.01, 0.01]. To T = 50.
- validated_integ3, orderQ 4 and 6, orderT 20, Float64.
- Truth: the ODE by RK4 (h 1e−3) at 41 p values.
- **Reading:**
  - SURVIVES SHEAR if it reaches T = 50 with the enclosure widths of q and V1 within 10× the truth's at every step end;
  - FAILS otherwise, with where and how.
- **Control:** the oscillator control (already PASS).

**G1b, one parameter variable for a 16-D system (answered at source, no run).** validated_integ3 asserts that the number of Taylor-model variables equals the state dimension (cache.jl: `@assert N == length(x0) == get_numvars(localsp)`), and initialises every state as mid + variable × radius. So TaylorN cannot carry one parameter variable for a 16-D system: each state gets its own variable, and a zero-width state still costs its share of the dense coefficient arrays. Reported as NO, with the source line.

**T5's full node-8 leg** gets a timed pilot to t 40 (Float64, orderQ 4) after G1. Its projection for the full leg and for BigFloat goes to the Bridge before any run over 3 h.
