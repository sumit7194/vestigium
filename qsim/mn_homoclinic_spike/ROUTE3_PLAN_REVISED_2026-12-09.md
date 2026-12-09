# Route 3: the proof plan, revised after Neon's review (2026-12-09; a note, no runs)

Sumit's decision (relayed by the Bridge, 2026-12-09): no custom build yet. Cheap steps first, then he decides on the build with measured numbers. The two-implementations rule stays, and TaylorModels.jl may be one of the two. This note is step 1. It revises the design note (ROUTE3_TM_DESIGN_NOTE_2026-12-09.md, 49faa23) in response to Neon's hostile review (TheBridge fleet/reads/neon_route3_design_review_2026-12-09.md). Figures marked ESTIMATE are not measured.

## 1. The claim
For every β with β₀ ≤ |β| ≤ β* (β* = 0.03), the Manko–Novikov reduced flow at the paper's (E, L), H = −1/2, has a transversal homoclinic orbit to the hyperbolic periodic orbit γ_β. Hence it has a horseshoe for the section map (Smale–Birkhoff) and positive topological entropy.

**The inner piece |β| < β₀** is covered either:
- by a certified [t′] on [−β₀, β₀] (route 3's original form, now on one small piece only), or
- by an explicit Step A bound.

β = 0 itself is Kerr: integrable, with no transverse homoclinic orbit. The claim is for 0 < |β| ≤ β*.

## 2. The split (Neon's point 1, adopted)
- **Outer pieces, β₀ ≤ |β| ≤ β*.** On each piece, prove 0 ∉ [t(β)] directly, where t(β) = v_x/v_px is the slope of W^u ∩ Σ at the R-symmetric homoclinic point p(β) (Step A §1).
  - Only first-order variational data (J1) along the BVP chain is needed. **D′ is not computed on these pieces.**
  - Each piece's homoclinic point comes from its own Taylor-model Krawczyk. So there is no branch gluing across piece boundaries: each β needs only its own transverse homoclinic point, not a continuous branch.
- **Inner piece [−β₀, β₀].** Here t(β) → 0, so 0 ∉ [t] fails near β = 0. Use t(β) = β·t′(ξ) with [t′] certified on this one piece (D′ needed only here, so T1 is needed only here). Alternatively, use an explicit β₀ from a quantitative Step A (Melnikov remainder bounds). Step A's present β₀ is not explicit, so making it explicit would be new maths. **Primary: the certified [t′] on one piece.**
- **Choosing β₀.** The outer test needs width([t]) < |t(β)| ≈ |t′(0)|·|β| = 1.003e−3·|β|.
  - At β* = 0.03, |t| ≈ 3.1e−5 (S2's rigorous enclosure at β = 3/100: v_x/v_px ∈ [−3.1494e−5, −3.1338e−5], Step A §4).
  - At β₀ = 0.002, |t| ≈ 2.0e−6, about 15× tighter (Neon's self-attack).
  - **β₀ is set from the measured ball term** (T3, §5): β₀ := the smallest β with 2 × (the ball's first-order width in [t]) < 1.003e−3·β, rounded up to the next piece edge.
  - Until T3 reports, β₀ = 0.002 is a placeholder (ESTIMATE).

## 3. The pieces over the range (Neon's point 4, adopted): what each outer piece must certify, uniformly in β
1. **γ_β, the R-symmetric periodic orbit.**
   - A Taylor-model Krawczyk for the fixed point w_β of the section map, in the R-symmetric (half-return) form, so R-invariance holds by construction.
   - Hyperbolicity: an enclosure of DP at w_β over the piece, with μ(β) > 1 + margin and the stable multiplier 1/μ(β) (area preservation), both uniform. The fixed point's existence and uniqueness radius is uniform over the piece.
   - Today: certified at single β (fp.spec in S2; S1's multiplier at β = 0 matches λ₀ = 26.8687, certified). Uniform in β: not done.
2. **The local unstable manifold, η(β), uniformly in β.**
   - A graph x = η_β(p_x) over |p_x| ≤ ρ with explicit cone bounds, as in Lemma U / route 1's lemma (K1)–(K4) and its bounds H_β, H_uu, H_uβ, now with constants valid over the whole piece.
   - The parametrisation method is an alternative, where Chebyshev-in-β coefficients are natural (cf. van den Berg et al. below).
   - Today: the lemma bounds are certified at β = 0 / small β (D4: H_b 1.5e−3, H_uu 0.50, H_ub 0.71 at Kerr 1e−8). Over a piece of width 1e−2: not done.
3. **The R-symmetric homoclinic BVP X(β)**, m = 9 (u on the local W^u graph, nodes z₁…z₈, last leg to Fix R).
   - A Taylor-model Krawczyk with centre X̄(s) of degree N (float continuation; X's measured Taylor coefficients are about 1–1.5 per order, nearest singularity |β| ≈ 0.6; JET_CHECK_X_RESULT.md).
   - Ball r = max(degree-N truncation residual, 1e−11). At w = 1e−2, ESTIMATE: about 6e−12 at N 4 (so r = 1e−11), 3e−16 at N 6, 2e−20 at N 8.
4. **The slope [t(β)]:** from the J1 chain (v = J₈⋯J₁ v_u, v_u the unstable direction from item 2), as one Taylor model in s, with the ball entering at first order through ‖D²Φ‖·r (Neon's point 2A; measured in T3).
5. **Clean-region bounds over the whole flow-pipe of every leg, uniformly in β:**
   - t6 = x² − 1 + y² > 0 (the field's sqrt and powers);
   - the big denominator t26 > 0;
   - g_φφ > 0 (the azimuthal metric component; no CTC region);
   - Lorentzian signature of the metric along the pipe;
   - ẏ bounded away from 0 at every section crossing;
   - a bounded return time (no plunge, no escape).
   - Today: the float truth keeps t6 ≥ 8.9 on node 8's orbit at w 1e−2 (4c46bc3). Nothing is certified over a range.

## 4. Literature (cite-everything rule: each checked at source by the Bridge, 2026-12-09)
- **J. B. van den Berg, M. Breden, J.-P. Lessard, M. Murray**, "Continuation of homoclinic orbits in the suspension bridge equation: a computer-assisted proof", arXiv:1702.07412 (2017). It proves symmetric homoclinic orbits for all parameters in an interval ([0.5, 1.9]) by radii polynomials with Chebyshev series in the parameter. **The closest precedent for a continuous parameter range,** done by rigorous continuation rather than time stepping.
- **J. D. Mireles James, M. Murray**, "Computer assisted proof of homoclinic chaos in the spatial equilateral restricted four body problem", arXiv:2212.00930 (2022). Transverse homoclinic orbits, hence chaos, at a number of specific parameter values, not a continuous range. **The precedent for the transversality-to-chaos step in celestial mechanics.**
- **TaylorModels.jl** (JuliaIntervals; L. Benet, D. P. Sanders), v0.13.1 (2026-10-15): validated_integ methods, including validated_integ3 with QR preconditioning. It is the benchmark candidate for implementation 1 (§5, T5).
- Not yet checked at source, so not to be cited until checked: van den Berg, Mireles James, Lessard, Mischaikow (2011, SIAM J. Math. Anal. 43(4)); van den Berg, Lessard, Mischaikow (2010, Math. Comp. 79); Berz–Makino (COSY INFINITY) and Bünger (INTLAB Taylor models).

## 5. The cheap measurements before Sumit's build decision (registered separately; each with a control that can fail)
- **T3 (fixed, Neon's 2A and 2B):** the ball's first-order effect on J1, ‖D²Φ‖·r, and on D′, ‖D³Φ‖·r. Measured on node 8's leg and on S2's other legs at r = max(residual_N, 1e−11) for N 4, 6, 8. It sets β₀.
- **T2:** the three-lever ladder on S2's other legs (nodes 1–8 and the last leg) at the range end β ∈ [0.025, 0.035].
- **T1:** D′ representability by the degree-N polynomial, on the inner piece only.
- **T5:** TaylorModels.jl on node 8: does it run on the MN field, how wide is its enclosure against the float truth, and at what cost (Float64 and BigFloat, w 1e−2).
- **T4:** precision. Float64 against BigFloat in T5, plus the t-cancellation size from T3.

## 6. Neon's point 5 (effort and the two-implementations rule)
- **Neon's estimates:** 2–4 months from scratch; its self-attack says 4–8 weeks with existing scaffolding. Compute 100–500+ core-h at N 8 [UNSURE]. Both are recorded beside mine (3.5–6 + 1.5–3 weeks; 40–360 core-h), and **all are ESTIMATES** until T5 measures a real per-piece cost.
- **The rule stays** (Sumit). If TaylorModels.jl runs cleanly (T5), it is implementation 1, and the second is ours or CAPD-based point checks plus an independent Arb re-check of the certificate. The build size is re-estimated in the gate report from T1–T5.
- **Added to the premortem** (Neon):
  - γ_β and η(β) need a higher degree than X;
  - the ball is forced to 1e−8 to 1e−9 (contradicted for X at w 1e−2 by the measured coefficient decay, but unmeasured for γ_β and η);
  - Picard step collapse on the long last leg;
  - branch gluing (removed by the split in §2).

## Addendum (2026-12-09 ≈ 14:10 IST): Gemini's second review (TheBridge fleet/reads/gemini_main_interval_feedback_2026-12-09.md), points 3(a)–(d)
- **(a) t′ near β = 0** cannot come from differentiating a Taylor model: a function bounded by the remainder can have any derivative.
  - On the inner piece, the rigorous version propagates ∂/∂β explicitly: a dual in β alongside the Taylor model in s, i.e. the variational equation in β. Complex Cauchy bounds on a β-disk are the alternative.
  - T1 measured only that the *polynomial* carries D′ (ratio 1.00 at N 4/6/8). That is representability, not a rigorous derivative, and is stated so.
- **(b) The remainder needs rigorous control (QR or shrink-wrapping).**
  - Stage 1's float demo had no outward-rounded remainder.
  - G1 (amendment G) shows what this means in practice: TaylorModels.jl's rigorous remainder, with QR preconditioning, did not survive the pendulum toy's shear (it stopped at t 14.9 of 50, widths 84–490× the truth).
  - The rigorous remainder treatment is the open risk, not the polynomial degree.
- **(c) The (a, b) radius.** D0's 1e−5 was the fit residual of its linear centre (sup|t_a| = 1.59e−5): truncation of the initial curve, not the periodic-orbit or manifold certificate.
  - In the Taylor-model Krawczyk the centre is a degree-N polynomial, the residual is ~1e−12 at N 4 (and smaller at higher N), and the ball is set by the certificate. S2's δ* = 3.7e−11 and its node radii are ~1e−11.
  - G0 (T3's numbers): at r = 1e−11, ε_t = 2.1e−9 against |t(β₀)| = 1.0e−6 at β₀ = 1e−3: CLOSABLE (ratio 0.002). At r = 1e−5 it is NOT CLOSABLE (ratio 2000 at β₀ = 1e−3, 68 even at β* = 0.03).
  - So raising the β degree (to remove the fit residual) is the first remedy. The anisotropic Taylor model (degree N in β, 1 in a and b; 15–21 coefficients) is kept for the case where the certificate radius itself is large, which S2's numbers do not show.
- **(d) Propagate only what t uses:** one tangent per leg, v = J₈⋯J₁·v_u, not the full J1 matrix. In TaylorModels.jl's API this is still a 10-variable system, because every state gets its own variable (G1b).
