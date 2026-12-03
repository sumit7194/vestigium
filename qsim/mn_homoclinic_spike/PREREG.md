# MN transversal-homoclinic spike: pre-registration (S1 and S2)

Status: REGISTERED before any spike code or number exists. Sumit said yes to the small tests, relayed by the Bridge on
2026-11-27. The chaos thread is reopened ONLY for this spike, under its own stop rules. Written by Claude Opus 5.5
(office "Quantum"). Sources: the Neon T61 review (qsim/capd/horseshoe/NEON_T61_REVIEW_2026-11-27.md) and the Melnikov
record (qsim/mn_melnikov/RESULT.md; fable_work/mn_melnikov/{SETUP,MELNIKOV,THEOREM_DRAFT}.md).

## Value (why this is worth ≤ 20 core-h)
- **What it could prove.** A computer-assisted proof of a transversal homoclinic orbit for the MN geodesic flow at one
  fixed β gives positive topological entropy (chaos) by Smale–Birkhoff, with no box covering.
- **Why here.** Our certified Melnikov result (L2 ≠ 0) already says that small β breaks Kerr's homoclinic loop
  transversally, and it fixes where to look.
- **Why a spike.** The risk is conditioning: the splitting is ~β·|M| with |M| ≈ 2.9e-3. S1 measures that risk in
  floating point for ~1–3 core-h. S2 makes one rigorous attempt only if S1 says GO.
- **On STOP.** The thread closes again with a write-up.

## Setting (fixed)
- **Base point.** The Melnikov point (M, a, r_u, z_m) = (5, 3, 16, 1/2): MN `mine(5, 3, β, E, L)` (qsim/capd/horseshoe/
  mn_s5_gate.py), chart (x, y) with r = M + kx and k = 4.
- **Level.** E = 0.93528150456799871854, L = 12.972532035607280691 (RESULT.md G1), mass shell H = −1/2, the same (E, L)
  for every β.
- **Constants.** Υ_θ = 15.0122754941206972, L2 = −4.77482114974644e-5 (certified), L4 = −5.31e-10.
- **K_r** = ½[Δ p_r² − P(r)²/Δ + r²], with p_r = p_x/k, Δ = r² − 2Mr + a², P = E(r² + a²) − aL (SETUP.md §1).
- **Mino time:** dλ = dτ/Σ, Σ = r² + a²y².
- **Prediction** (MELNIKOV.md §0.2–3, §7): ΔK_r(ψ0) := K_r(W^u) − K_r(W^s) at the outer turning point with θ-phase ψ0,
  = β·(−4Υ_θ Σ m L_2m sin 2mψ0) + O(β²) ≈ β·2.8672e-3·sin 2ψ0. The overall sign is UNSURE in the source.

## S1: float only (budget ≤ 3 core-h; time box: 2026-11-27)
- **Method** (`s1.py`, DOP853 at rtol = atol = 1e-13, float64).
  1. The periodic orbit γ_β is a fixed point of the y = 0, ẏ > 0 return map P on the shell. Newton from (x, p_x) =
     (2.75, 0); eigenvalues λ_u and 1/λ_u.
  2. W^u: 64 points across one fundamental domain, fp + s·v_u with s ∈ [s0, λ_u s0) and s0 = 1e-7 on the outward
     branch. Each is integrated forward to the first outer turning point (p_x: + → −, with x well above x_u). There I
     record K_r and ψ0, the Mino θ-phase measured from the last z = +z_m turning point (ψ = 0 there).
  3. W^s: the same by backward integration from fp + s·v_s. As a cross-check only (not a criterion), the reversor
     (x, y, p_x, p_y) ↦ (x, −y, −p_x, p_y).
  4. ΔK_r(ψ0) on a common ψ0 grid by periodic interpolation, then a least-squares fit c0 + Σ_{n≤4}(a_n sin nψ0 +
     b_n cos nψ0). The measured amplitude A(β) is the sin 2ψ0 coefficient after aligning phase to the turning-point
     definition.
  5. **cond(DF).** At a transverse zero of ΔK_r, take the section-map multiple-shooting operator (the CKMJ Lemma-19
     structure on the energy-eliminated section). Unknowns: (s_u, z_1, …, z_{n−1}, s_s). Equations: z_1 = P(w_u(s_u)),
     z_{i+1} = P(z_i), w_s(s_s) = P(z_{n−1}), with w_{u,s}(s) = fp + s·v_{u,s} (unit vectors) and n the number of section
     returns. DF is its 2n × 2n Jacobian, and cond(DF) is the 2-norm condition number.
- **β values:** 1e-4, 3e-4, 1e-3, 3e-3, 1e-2 and 3e-2, plus the β = 0 control.
- **Gates** (any failure = INVALID, no reading):
  - **G-norm:** at 8 on-shell points, mine's H at β = 0 equals mel_gen.H0, and its central β-difference (h = 1e-6)
    equals mel_gen.Hb, both to 1e-6 relative. This confirms that our β is the Melnikov β.
  - **G-Kerr:** at β = 0, |ΔK_r| ≤ 1e-9 at every sample, and K_r is conserved along a W^u orbit to 1e-9.
  - **G-fp:** |P(fp) − fp| ≤ 1e-11 at every β.
- **S1 reading (fixed now):**
  - **GO** iff BOTH of these hold:
    - (a) |A(β_min)/β_min| is within 10% of 2.8672e-3 at the smallest β (1e-4), with |A/β| varying by ≤ 20% from 1e-4
      to 1e-3, so the β-scaling is linear. The sign is reported, not a criterion.
    - (b) cond(DF) ≤ 1e8 at some β ≥ 1e-2.
  - **Otherwise STOP:** write it up and close the thread.
  - "Splitting/β within 10% of L2" (the Bridge's wording) is (a), with the Melnikov amplitude 4Υ_θ|L2| = 2.8672e-3 as
    the operational target.

## S2: one rigorous attempt (budget ≤ 15 core-h; time box ≤ 2 days after the Bridge's go; only after S1 = GO)
- **Method.** At the best β from S1 (smallest cond(DF) with β ≥ 1e-2), CAPD C¹ with MPFR:
  - a rigorous hyperbolic periodic orbit (Krawczyk on P);
  - rigorous local manifolds (cone conditions or a parameterisation-method bound);
  - then Capiński–Kepley–Mireles James (arXiv:2205.03922) Thm 16 + Lemma 19 + §7.1 Newton–Krawczyk.
  - The design is detailed in an S2 amendment before any S2 code runs.
- **S2 GO (a certificate)** iff the Krawczyk contraction is certified AND the Kerr control items (i) and (ii) pass.
  Otherwise STOP.
- **Kerr control (symmetric; the same code and settings, only β = 0):**
  - **(i) Must-not-certify.** A transversality certificate at β = 0 STOPS the MN claim (an F7 analogue).
  - **(ii) Positive non-isolation.** Free the homoclinic's section coordinate as a parameter and validate two distinct
    zeros. That rigorously exhibits a 1-parameter family of connections (W^u ∩ W^s not isolated), so the control reads
    "supported", not "undecided".
  - **(iii) Sabotage must-fire.** Drop one β term from the field: the certificate must change or fail.
  - **(iv) Positive control of the validator.** Reproduce one published transverse homoclinic (CKMJ Thm 3, the PCRTBP
    L4 homoclinic) with our code.
- **What a GO would give.** A qualitative chaos proof (h_top > 0) for MN at that one β and orbit family. No entropy
  bound is claimed.

## Budget and conduct
- **Budget.** ≤ 20 core-h total (S1 ≤ 3, S2 ≤ 15, controls included). Overruns are reported, never silently extended.
- **Conduct.**
  - Mac mini, 1 core, nice 10, detached. No caps (Sumit's rule). Anything over ~10 min checkpoints its per-β results.
  - Memory is declared as footprint (S1: ≤ 300 MB).
  - Neon's cost numbers carry zero weight.
  - S2 starts only on the Bridge's go after it has seen S1.

**Setup correspondence (labelled addendum; the commit gate's request, before any code).**
- The claim tested is "the MN quadrupole breaks Kerr's r_u = 16 homoclinic loop transversally, with splitting
  amplitude 4Υ_θ|L2| per unit β, and the BVP for one transverse homoclinic is well enough conditioned to certify".
- S1 runs at exactly the Melnikov condition: (M, a) = (5, 3), r_u = 16, z_m = 1/2, (E, L) as certified in RESULT.md G1,
  and the same MN β-family, which G-norm checks.
- Only β takes the listed small values. S2 would run at one β chosen by S1, at the same (M, a, E, L).

---

# S2 AMENDMENT (written 2026-11-27 after S1 = GO, cc25e62; before any S2 code; S2 runs only on the Bridge's word)

Written by Claude Opus 5.5 (office "Quantum"). The float design numbers and the float pre-run of every control are in
`s2f.py` (outputs `s2f_*.json` / `s2f_*.out`) and `ckmj_l4_float.py` (`ckmj_l4_float.json`). Superseded pre-run
variants are kept (`*_superseded.*`). Nothing in this section is rigorous.

## A1. What changed from the S2 sketch above, and why
- **Formulation: the R-symmetric half BVP.** It replaces the two-ended multiple shooting.
  - R: (x, y, p_x, p_y) ↦ (x, −y, −p_x, p_y) is an exact reversor of the field. H is even in p, and g^xx, g^yy, V
    are even in y. Checked at β = 3/100 at 20 random points at 50 digits: max relative difference 5e-51. S2-1
    re-checks this symbolically. It maps the section
    Σ = {y = 0, ẏ > 0} to itself as (x, p_x) ↦ (x, −p_x), and conjugates P to P⁻¹.
  - fp ∈ Fix R (p_x(fp) ≈ 1e-14), and R v_u = v_s (float), so W^s(fp) = R W^u(fp).
  - The ψ0 ≈ 3π/2 homoclinic has its outer turning point ON Σ ∩ Fix R = {p_x = 0}, so it is R-symmetric.
- **Lemma (proved here; elementary).** Let p ∈ W^u ∩ Fix R on Σ, and let v = (v_x, v_px) be the tangent of W^u at p.
  - The tangent of W^s = R W^u at p is Rv = (v_x, −v_px), and det[v, Rv] = −2 v_x v_px.
  - So W^u ⋔ W^s at p (within the energy level) ⟺ v_px ≠ 0 AND v_x ≠ 0.
  - v_px ≠ 0 is exactly the isolation of p as a zero of the half BVP. v_x ≠ 0 is a separate sign test.
  - At β = 0 (Kerr), W^u = W^s forces v ∥ Rv, so v_x = 0 EXACTLY. The half BVP still isolates p there: the Kerr loop
    crosses Fix R perpendicularly.
- **Why this is better.** The small quantity (transversality ~ β·|M|) no longer sits inside the Krawczyk operator
  (two-ended form: σ_min 3.7e-5, ‖A‖∞ 4.3e4). It becomes a sign test on v_x, and the half BVP is well conditioned at
  every β (cond 31, ‖A‖∞ 1.7).
- **Unchanged:** β, the orbit, (M, a, E, L), the budget, CKMJ Lemma 19 (the multiple-shooting structure) and Thm 30
  (Newton–Krawczyk). CKMJ Thm 16 (the unfolding) is not needed for the MN claim: the energy is eliminated on Σ, and
  transversality on Σ is transversality in the level set. The unfolding returns in control (ii).

## A2. The ψ0 ≈ 3π/2 conditioning (the Bridge's question): explained as a section artifact
- **cond(DF) is independent of n.** Shifting s_u by λ^±1 changes n by 1 and cond by < 10% at all four zeros.
- **The field's exact symmetry S** (x, y, p_x, p_y) ↦ (x, −y, p_x, −p_y) maps the π/2 homoclinic onto the 3π/2 one
  (z → −z), so the two are equally transverse.
  - S swaps Σ↑ = {ẏ > 0} and Σ↓ = {ẏ < 0}.
  - Measured at β = 1e-2: the π/2 orbit has cond 2.2e7 on Σ↑ and 2.3e6 on Σ↓; the 3π/2 orbit has 2.3e6 on Σ↑.
- **So the 10× belongs to the (orbit, section) pair, not the orbit.**
- **Mechanism, a hypothesis:** the 3π/2 orbit crosses Σ↑ at its outer turning point, where W^u and W^s separate most.
  That is also what makes the symmetric reduction possible on Σ↑. With the A1 formulation, the asymmetry no longer
  matters for conditioning (cond 31 for the half BVP).

## A3. Fixed S2 setting
- **β = 3/100 exactly**, at the S1 zero ψ0 ≈ 4.695 (≈ 3π/2), on Σ↑. (M, a) = (5, 3).
- **(E, L):** the decimal strings in "Setting", as exact rationals. Mass shell H = −1/2.
- **Float target:** m = 7 section returns from w_u(s_u), s_u ≈ 1.6405e-9 (two fundamental domains before the S1
  point), to p ≈ (10.582227722087, 0). The transversality ratio |v_x|/|v| is 3.1258e-5 (1.0119e-5 at β = 1e-2:
  linear in β).
- **Unknowns:** X = (s_u, z_1, …, z_6) ∈ R¹³.
  - Equations: z_1 = P(w_u(s_u)), z_{i+1} = P(z_i), and p_x(P(z_6)) = 0 (13 equations).
  - Shooting nodes: the 7 section returns (one segment per return). Each return is integrated adaptively inside CAPD.

## A4. Local manifold and its order
- **Cone conditions** (Zgliczyński, "Covering relations, cone conditions and the stable manifold theorem",
  JDE 246(5) (2009) 1774–1819; venue matched on Crossref in the T61 review) for P at fp, on a box of
  half-width δ = 1e-7 in eigen-coordinates. This needs C¹ only.
- **W^u_loc** is a graph over the v_u direction with slope |h′| ≤ L. The endpoint is w_u(s_u) ∈ fp + s_u v_u + [−L s_u, L s_u] v_s,
  and its tangent lies in the cone.
- **Float estimate:** L ~ (‖D²P‖/λ) δ ≈ 3e-6, so the endpoint enclosure width is ≈ 5e-15. That is far below the
  Krawczyk ball (§A6).
- **Errors in the initial tangent direction** along v_s are contracted by λ^−7 ≈ 1e-10 relative to the v_u part.
- **This is parameterisation order 1** (linear + Lipschitz cone tail). No higher order is needed because s_u ≤ δ/50.
  - If S2-0 shows the cones fail at δ = 1e-7, the registered fallback is δ = 1e-8 with s_u shifted one more
    fundamental domain (m = 8).

## A5. Precision: MPFR (CAPD multiprecision intervals, 128-bit mantissa), Taylor order 20, for EVERY run (MN and controls)
- **My estimate from S1, two-ended form at β = 3e-2.** Radii-polynomial closure needs ε_res < (1 − Z)²/(4‖A‖²‖D²F‖)
  = 1.6–1.8e-13 (‖A‖∞ 4.3e4, ‖D²F‖∞ 7–8e2). Double stalls at ‖F‖ 3–5e-13. So that form needs better than double,
  but only by ~3×. Neon's 1e-15–1e-17 was for β = 1e-2 with guessed ‖D²F‖.
- **The half BVP needs nothing beyond double** for Krawczyk (cond 31). The precision now matters in two places:
  1. **The sign test.** v_x/|v| = 3.1e-5 against a float noise floor of 5.2e-8 (the β = 0 value, where the truth is
     0). The margin is 600× in float. Interval wrapping of the 7-matrix tangent product could eat an unknown part of
     that in double intervals. MPFR removes the doubt.
  2. **Control (ii)'s meeting system.** It needs ε_res < 1/(4‖A‖²‖D²F‖) ≈ 6e-13 with ‖A‖∞ ≈ 2e4, which is beyond
     double.
- **The same precision runs everywhere** (the same-method rule).
- **Fallback, decided only by S2-0's measured numbers:** double intervals (CAPD DInterval) are allowed for ALL runs if
  BOTH of these hold:
  - MPFR projects over budget;
  - S2-0's double-interval width of v_x at β = 3e-2 is ≤ 1/100 of |v_x|.

## A6. S2 stages, PASS/FAIL (all rigorous, CAPD C¹; checkpoint after each stage; no caps)
- **S2-0, the cost and feasibility gate (first, before anything else).**
  - Steps: one rigorous MPFR C¹ return at β = 3e-2 of (a) the cone box at fp, and (b) a point-sized set on the
    longest homoclinic return (the outer excursion, τ ≈ 540).
  - Measured: wall time, and the widths of P and DP.
  - Projection: (measured cost per return) × (the ~40 returns listed in A8).
  - **GO iff** the projection is ≤ 14 core-h (the 15 minus S2-0 itself) AND the DP width is ≤ 1e-8 (relative).
  - **Otherwise STOP and report.** Budget changes are Sumit's.
  - The F5-R figure (≥ 122 core-h per 1e-7 box per return) is NOT assumed to transfer: that orbit has two close
    periapsis passages, and this one stays at r ≥ 16. It is measured.
- **S2-1, the periodic orbit:** Krawczyk for P(w) − w on a ball around fp. It must close.
- **S2-2, the cone conditions** at fp (A4). They must verify.
- **S2-3, the half BVP:** CKMJ Thm 30 on X ∈ R¹³, with the radius r chosen per the radii polynomial. It must close.
- **S2-4, the transversality sign test:** the interval enclosure of v_x (tangent of W^u at p, from the C¹ data of
  S2-2/S2-3) must EXCLUDE 0. v_px ≠ 0 is already implied by S2-3.
- **MN GO (a certificate)** iff S2-0 … S2-4 all pass AND controls (i)–(iv) pass. Anything else = STOP.
- **What a GO proves:** a transverse homoclinic point of P (MN, β = 3/100, at that level). Smale–Birkhoff then gives
  a horseshoe for P, so h_top > 0 for the flow on that level. It is qualitative, at one β and one orbit family.

## A7. Symmetric Kerr control (the same code and settings; only the field or β changes), with float pre-runs done
- **(i) Must-not-certify (an F7 analogue).** At β = 0, run S2-1 … S2-4 identically.
  - S2-3 is EXPECTED to close (Kerr's symmetric homoclinic exists). It is reported, and it is not a failure.
  - **PASS iff** the v_x enclosure CONTAINS 0 (the exact value is 0).
  - An enclosure excluding 0 at β = 0 is a bug: STOP the MN claim.
  - *Float pre-run:* |v_x|/|v| = 5.18e-8 at β = 0 (noise), against 3.13e-5 at β = 3e-2. K_r(p) − K_r(fp) = 5e-13 at
    β = 0 (Carter conserved). The two-ended form at β = 0 has cond 1.7e9 to 9.3e9 and a radii-polynomial
    discriminant ≈ −4e8 to −1.7e9: it cannot close (`s2f_ctl_i.json`).
- **(ii) Positive non-isolation.** At β = 0, with c = s_u FIXED on a small interval I = [c1, c1(1 + 1e-6)], solve the
  meeting system.
  - The system: a forward chain from w_u(c) (m = 5 returns) meets the R-image of a forward chain from w_u(c′), via
    P(z_4) = R P(z′_4) + α g, with g = ∇K_r/|∇K_r| at the meeting point.
  - Unknowns: (z's, z′'s, c′, α). The meeting is at the outer crossing, where |∇K_r| = O(1).
  - **The proof:**
    - a uniform contraction over c ∈ I (van den Berg, Breden, Lessard & Murray, JDE 264 (2018) 3086–3130,
      arXiv:1702.07412, Thm 3/Thm 4; checked at source) gives a continuous branch of zeros;
    - Carter conservation (exact in Kerr; K_r is R-invariant, and K_r = K_r(fp) on W^u) plus a rigorous lower bound
      on ∇K_r·g over the ball give α ≡ 0;
    - so an ARC of homoclinic points exists: W^u ∩ W^s is not isolated. **PASS iff** certified.
  - *Float pre-run (`s2f_ctl_ii.json`):*
    - at β = 0, |α| ≤ 2.0e-13 at 8 values of c across one fundamental domain, with cond 2.0e5 to 6.2e5 and
      ‖A‖∞ ≈ 1e4 to 2e4;
    - at β = 3e-2, the same system gives α(c) up to 1.6e-5, with 4 sign changes per domain (the four zeros of
      sin 2ψ0). That is the required transition.
    - Three superseded variants are kept (a shallow end with linear-W^s error; a deep end where ∇K → 0 at fp; a
      narrow c′ grid).
- **(iii) Sabotage must-fire.** At β = 3e-2, with the field minus ONE β term (the 3β²(P3² − P2²)/R⁶ term of G):
  - **PASS iff** the certified enclosure of p (or of v_x) is DISJOINT from the true-field one ("the certificate
    changes"). It does not matter whether the sabotaged field also certifies.
  - *Float pre-run (`s2f_ctl_iii.json`):* p moves 1.30e-6 and v_x/|v| by 0.47%, against an expected ball ≲ 1e-10.
    A gross sabotage (ψ = 0) moves p by 4.2e-2.
- **(iv) Positive control of the validator.** With the same Krawczyk core, C¹ integrator, precision and cone code,
  reproduce CKMJ Thm 3 (arXiv:2205.03922v2 §7.4: PCRTBP, µ = 1/2, c = 3, the L4 homoclinic, p̄ from Table 4,
  r = 1.659e-9).
  - An L4 front end is needed: the local 2-D W^{u,s}(L4) by cone conditions, then a two-ended BVP. This is the one new
    code path.
  - **PASS iff** our certified point's orbit passes through B(p̄, 1.66e-9), or our certified ball intersects it.
  - *Float pre-run (`ckmj_l4_float.json`):*
    - E(p̄) = 3 + 2.6e-11 (p̄ is printed to 15 digits);
    - integrated backward, the orbit reaches 9.2e-6 of L4 at t ≈ 14.7;
    - integrated forward, it passes m2 at 0.043 and reaches 9.3e-6 of L4 at t ≈ 25.2.
    - So p̄ is on an L4 homoclinic in our coordinates (CKMJ eqs. 26–27).
- **Pre-run status (control-clause rule 1):** each control has been pre-run once in float, and each transitions as
  required. The rigorous versions run inside S2, on the Bridge's word.

## A8. Budget, time, stop rule, remaining limits
- **Budget:** ≤ 15 core-h for all of S2, the controls included.
- **Rough return count:**
  - MN: fp 1 + cones 1 + half BVP 7 ≈ 9;
  - (i): 9;
  - (ii): 2 × 5 per uniform-contraction box, a few boxes;
  - (iii): 9;
  - (iv): small (CKMJ report < 1 min in CAPD).
  - Total ≈ 40 returns.
- **Time box:** ≤ 2 days from the Bridge's go.
- **Stop rule:**
  - S2-0 projection > 14 core-h → STOP.
  - Any stage or control FAIL → STOP.
  - Overruns are reported, never silently extended. Budget changes are Sumit's.
  - On STOP, a write-up and the thread closes.
- **Conduct.** Mac mini, 1 core, nice 10, detached, checkpoint per stage. Memory footprint declared at S2-0
  (expected ≤ 1 GB). A slot request goes to the Bridge first.
- **Remaining limits:**
  - NO wall-clock watchdog, alarm or iteration cap ends a job.
  - The plunge guard (x < 1.5, r < 11) is a domain guard and returns "left the domain". It is not a time cap.
  - The only stops are the registered FAILs above.

## A9. T61b, checked at source on 2026-11-27 (arXiv abs/PDF and Crossref)
- **CKMJ (arXiv:2205.03922v2): all correct.**
  - Thm 16, Lemma 19, Thm 30 (§7.1 Newton–Krawczyk, Zr − r + Y ≤ 0).
  - §7.4 Thm 3: r = 1.659e-9, ‖AF‖ ≤ 1.643e-9, Z ≤ 0.0098.
  - App. B: N = 12, tail ≤ 1.4e-13.
  - §7.2: 50 + 200 + 50 = 300 IntLab steps, T ≈ 2.427.
  - §7.5: m = 8.
- **Murray & Mireles James (arXiv:2212.00930).**
  - Thm 2.11 (the radii polynomial, as quoted), Lemma 3.4 (the βu unfolding BVP), §5 Thms 5.1–5.2 (K = 30, N_t = 6,
    r_P̄ 1.076e-12 to 2.154e-12, M = 4–9 Chebyshev domains), App. A eqs. 45–47: all exist.
  - Slip: the smallest C⁰ bound is 1.626e-9 (Thm 5.1), not 1.89e-9.
- **van den Berg, Breden, Lessard & Murray.** arXiv:1702.07412 = JDE 264 (2018) 3086–3130.
  - Thm 3 (uniform contraction), Thm 4, Props 6/13/22, Lemma 14 and eq. (4.31) exist, and the 7,960 proofs are real.
  - BUT they cover β ∈ [0.5, 1.9] of the suspension-bridge equation, driven by Chebyshev decay. They are not "near
    a singular point" (Neon's framing is wrong).
- **Breden, Lessard & Vanicat (arXiv:1511.01414):** Thm 3 exists (in their pseudo-arclength set-up).
- **arXiv:2609.22689:** real. Breden & Hénot, "Efficient Rigorous Continuation via Chebyshev Series Expansion I"
  (2026-09-19).
- **doi:10.1137/25M1748275:** real. Church, Dai, Hénot, Lappicy & Vassena, "Global Continuation of Stable Periodic
  Orbits in Systems of Competing Predators", SIADS 25(3) 1697–1725 (2026). Neon gave no authors, and it is only
  generally relevant.
- **doi:10.3934/dcds.2024086:** real and on topic (L3 homoclinic breakdown, the Stokes constant). The AUTHORS ARE
  WRONG: it is Baldomá, Capiński, Giralt & Guardia, DCDS 45(1) 56–88 (2025), not "Capiński, Guardia, Martín, Seara &
  Zgliczyński 2024".
- **The Δ² argument is sound for the two-ended form.** It is the radii-polynomial discriminant with ‖A‖ ~ 1/σ_min.
  The measured requirement at β = 3e-2 is 1.6–1.8e-13 (A5). It does not apply to the half BVP (A1).

## A10. Gate paragraph, kill criteria and operations (labelled addendum, 2026-11-27)
This applies the fleet practices adopted 2026-11-27 (TheBridge/fleet/PRACTICES_2026-11-27.md). S2 can exceed 12 h on
one core, so it needs the gate. Where A10 is stricter than A6/A8, A10 wins. Nothing above is edited.

- **What it decides.**
  - **GO:** MN at β = 3/100, (M, a) = (5, 3), at the Melnikov level, has a rigorous chaos certificate (a transverse
    homoclinic point, so h_top > 0). The chaos write-up (c67126e) then changes from "MN covering STOP, no MN chaos
    certificate" to "MN chaos proved (qualitative, one β)". That also decides whether the parked MN outreach has
    a result to carry.
  - **STOP:** the MN chaos question closes for good with a write-up. No further routes are opened without Sumit.
- **Cost.**
  - The pilot is S2-0. It measures time and true memory (phys_footprint of the process tree) per rigorous return,
    then projects P over the ~40 returns in A8.
  - Outside view from our own record:
    - S1 planned 1–3 core-h and used ≈ 2 (×1), but needed 3 bug reruns.
    - kerr_e was planned at 48 h and projected after launch at 21–61 days per covering (×10–30). That was a cost
      that GREW with the run, through bisection depth.
  - S2 is a fixed list of returns with no bisection, so kerr_e's growth mode doesn't apply. The
    bug-and-rerun mode does. **I use ×3.**
  - **S2-0 GO therefore needs P ≤ 5 core-h** (×3 ≤ 15). This replaces A6's "≤ 14". If P is 5–14, I report to the
    Bridge and do not proceed without a re-gate.
- **Premortem.** "If S2 is wasted, the most likely reason is that MN interval over-widening (10–1700× on F5-R)
  makes the C¹ enclosure of the long excursion return too wide, so the v_x sign test or the Krawczyk ball cannot
  close." That is exactly what S2-0 (b) measures first, for under ~1 core-h.
  - Second most likely: the new L4 front end for control (iv) grows into its own project. Its stop rule: if (iv) is
    not certified within 3 core-h or by the S2 date below, S2 STOPS (no MN claim without (iv)).
- **Dependencies.** Three pieces are NOT yet shown to work:
  1. **The cone-condition code is new.** Self-test before use: at β = 0, the certified W^u_loc enclosure must contain
     the exact Kerr curve {K_r = K_r(fp)} ∩ (box). Must-fire: with the slope bound L halved below the true slope,
     the cone check must fail.
  2. **The half-BVP Krawczyk is new.** Tested by controls (i) and (iv) and by sabotage (iii).
  3. **The L4 front end is new.** Tested by (iv) itself.
  - Already tested: CAPD MPFR-128 C¹ integration on the Mac mini (the horseshoe work; the CAPD trust replays).
- **Kill criteria: a state AND a date.**
  - **Good enough:** S2-1 … S2-4 PASS and controls (i)–(iv) PASS. Then write it up and stop: no other β, no entropy
    bound, no other orbit.
  - **Stop:** if by **2026-11-30 24:00 IST**, or 2 days after the Bridge's go (whichever is earlier), that state is not
    reached, S2 STOPS with a write-up (or a fresh short plan goes to Sumit).
  - Also STOP on:
    - S2-0 P > 5 core-h without a re-gate;
    - any stage or control FAIL;
    - a total over 15 core-h.
- **Per-stage "good enough / stop".**

  | Stage | Good enough | Stop |
  |---|---|---|
  | S2-0 | Cost, widths and footprint measured, P ≤ 5 | P > 5, or relative DP width > 1e-8 |
  | S2-1 | The fp ball certified | Krawczyk does not close at 3 radii |
  | S2-2 | Cones verified at δ = 1e-7, or 1e-8 (the A4 fallback) | Both fail |
  | S2-3 | Zr − r + Y < 0 certified | Not at any r of the radii polynomial |
  | S2-4 | 0 ∉ [v_x] | 0 ∈ [v_x] |
  | (i) | 0 ∈ [v_x] at β = 0 | 0 ∉ [v_x] → STOP the MN claim |
  | (ii) | Arc certified | Not certified |
  | (iii) | Enclosures disjoint | Not disjoint |
  | (iv) | CKMJ ball met | Not met |

- **Check-in at ~25%.** After S2-0 gives P, when 0.25·P core-h have been spent, compare the actual cost per return
  with S2-0's. If the projection now exceeds 2P, pause my own verified PIDs and re-gate with the Bridge before
  continuing.
- **Operations.**
  - Mac mini only, not the Air: the libraries are tested here and the cores are faster (the Bridge, 2026-11-27).
  - A slot request to the Bridge before S2-0 and again before the parallel stage.
  - S2-0 runs on 1 core. After it, up to 4 single-core jobs may run concurrently (the MN chain, (i), (iii), (iv)),
    within the fleet's 8-core limit and the ~5 spare cores.
  - Everything at nice 10, detached (tools/detach.sh) and checkpointed per stage.
  - Pause-only guards, no caps. Memory declared from S2-0's phys_footprint.

## A11. The re-gate decision after S2-0, and the parameters S2-0 forced (labelled addendum, 2026-11-27)
- **The Bridge's decision (local_5890ca6a, 2026-11-27): option (A), as registered.**
  - It keeps the stronger control (iii): the sabotaged field is re-certified, and its enclosures must be DISJOINT
    from the true-field ones.
  - Reasons: (A) and (B) differ by ~1.4 core-h on otherwise idle Mac mini cores; rigour wins over the cheaper variant;
    and the spike as Sumit approved it was "≤ ~20 core-h with stop rules" in total. S1 ≈ 2 + S2-0 0.65 + S2 ≈ 6.5
    projected makes ≈ 9.
- **Budget mechanics.** These replace A10's "×3 must be ≤ 15":
  - The ACTUAL spend cap for the rest of S2 is **12 core-h measured**. If it is reached, pause my own verified PIDs
    and report. Never kill.
  - **25% check-in:** re-gate if the projection exceeds 2 × 6.5 = 13 core-h.
  - **(iv) L4** (unmeasured): pause and report if it passes 1.5 core-h.
  - **Kill date: 2026-11-29 15:00 IST.**
- **Measured basis** (S2_0_RESULT.md, 6797c1f; all MPFR-128, order 20):
  - unit costs: C¹ near-fp return 306 s, C¹ τ ≈ 381 return 593 s, C⁰ point 110 s;
  - Kerr ≈ 0.59× that;
  - 23 MB per job;
  - widths linear in the set size.
- **Parameters forced by S2-0** (methods unchanged):
  - **Step tolerance 1e-24** (absolute = relative) for EVERY S2 run. It is step control only.
  - **Krawczyk balls** r ≈ 4·Y, expected ~1e-16 to 1e-17.
  - **Nodes:** s_u ≈ 2e-12 (two more fundamental domains), so m = 9: X ∈ R¹⁷ for the half BVP.
  - **Cone box δ = 1e-9** (not 1e-10), so that the reach δ* of the lemma below exceeds |ū| + r with margin.
  - **x̄ refinement:** one quasi-Newton correction from a rigorous C⁰ point pass, then the certifying point pass.
  - **Mean-value forms:** all F(x̄) and box images use P(point) + DP(box)·(offset). No C⁰ hulls of boxes.
  - **Each node's map** is "the first upward crossing of y = 0 after t = Tstop_i". The program fails closed unless
    y(Tstop_i) < 0 is certified. Every step enclosure gets the S4 domain checks.
  - **The A5 double-interval fallback is dropped** (trust rule 1).
- **Local unstable manifold: a self-contained lemma replaces the Zgliczyński 2009 citation.** I could not read that
  paper at source: ScienceDirect refuses automated access, and it is not on arXiv. The lemma below is elementary and
  needs a NON-AUTHOR READ before any claim.
  - *Setting:*
    - affine eigen-coordinates (u, s) centred at the float fixed point, with an exact decimal frame;
    - B = {|u| ≤ δ, |s| ≤ δ};
    - P is C¹ (analytic) near B;
    - [M] = [[a, b], [c, d]] is an interval matrix containing DP(ξ) for all ξ ∈ B, hence also every mean-value matrix
      ∫DP along segments in B (B and [M] are convex);
    - p* = (u*, s*) ∈ B is the fixed point (S2-1), |u*|, |s*| ≤ ρ′;
    - K = {|Δs| ≤ L|Δu|}.
  - *Hypotheses* (interval-checked): with μ := a_min − |b|_max L and ν := |c|_max/L + |d|_max,
    - (H1) μ > 1 and |c|_max + |d|_max L ≤ L μ;
    - (H2) ν < 1.
  - *Claim:* W^u(p*) contains the graph Γ = {(u, h(u)) : |u − u*| ≤ δ*} of a C¹ function with |h′| ≤ L and
    h(u*) = s*. Here δ* = (δ − ρ′)/(κ max(1, L)) with κ = a_max + |b|_max L. So every point and every tangent of Γ
    lies in p* + K and in K respectively.
  - *Proof:*
    1. **(H1) makes K forward-invariant and u-expanding** under every M ∈ [M].
       - For Δ = (Δu, Δs) ∈ K: |(MΔ)_u| ≥ (a − |b|L)|Δu| ≥ μ|Δu|.
       - And |(MΔ)_s| ≤ (|c| + |d|L)|Δu| ≤ Lμ|Δu| ≤ L|(MΔ)_u|.
    2. **(H2) gives backward s-expansion on K^c.**
       - Contrapositive of step 1: if MΔ ∉ K then Δ ∉ K. So M⁻¹ maps K^c into K^c.
       - For Δ ∈ K^c: |(MΔ)_s| ≤ (|c|/L + |d|)|Δs| = ν|Δs|.
    3. **Let A = the points of B with a full backward P-orbit inside B.** For x, x′ ∈ A with backward orbits (x_n),
       (x′_n) ⊂ B, the mean value theorem on the convex B gives x_n − x′_n = M̃_n (x_{n+1} − x′_{n+1}) with
       M̃_n ∈ [M].
       - If x − x′ ∈ K^c, then by step 2 every x_n − x′_n ∈ K^c, with |Δs| growing by ≥ 1/ν at each step.
       - That contradicts |Δs| ≤ 2δ (an element of K^c has Δs ≠ 0).
       - Hence x − x′ ∈ K, and A lies in an L-Lipschitz graph over u.
    4. **The classical local unstable manifold W of the hyperbolic fixed point p*** is a C¹ curve. Hyperbolicity
       follows from steps 1–2 (eigenvalues |λ_u| ≥ μ > 1 and |λ_s| ≤ ν < 1). Points of W near p* lie in A.
       - Let Γ be the connected component of W ∩ A containing p*.
       - Suppose Γ ended at e with t := |e_u − u*| < δ*.
       - P⁻¹ maps arcs of Γ from p* into Γ (A is backward-invariant).
       - P maps the arc [p*, e] onto an arc of W from p* to P(e). By the cone bound, each of its points y = P(x)
         satisfies |y_u − u*| ≤ κt and |y_s − s*| ≤ Lκt, so y ∈ B by the choice of δ*.
       - And y has the backward orbit x, … in B, so y ∈ A. Hence P([p*, e]) ⊂ Γ.
       - But it reaches u-distance ≥ μt > t, contradicting the choice of e.
       - So Γ covers |u − u*| ≤ δ* on both sides. W is C¹, so h is C¹, with |h′| ≤ L from step 3. ∎
- **How the lemma is used.** The BVP's first node is w_u(u) = c + u ũ + h(u) s̃.
  - Its enclosure: h(u) ∈ s* + L|u − u*|·[−1, 1] and h′(u) ∈ [−L, L].
  - The node's u-range must satisfy |ū − u*| + r ≤ δ* (checked).
- **Control (ii)'s α ≡ 0 step** uses Kerr's Carter function K_r as an exact first integral. S2 checks this
  symbolically before (ii) is read: the Poisson bracket {K_r, H} vanishes on the shell H = −1/2.
## A12. Batched clarifications during S2 (labelled addendum, appended at the end of S2, 2026-11-27)

- **A11 lemma: non-author read by the Bridge, CORRECT (2026-11-27).** One wording fix, adopted here; the argument is
  unchanged.
  - Step 2's phrase "M⁻¹ maps K^c into K^c" is replaced by this, because mean-value matrices need not be invertible:
    with x_n = P(x_{n+1}), the contrapositive of step 1 gives x_n − x′_n ∉ K ⇒ x_{n+1} − x′_{n+1} ∉ K. On K^c,
    |Δu| < |Δs|/L, so |Δs_n| ≤ ν|Δs_{n+1}|.
  - The eigenvalue bounds that follow from the cone conditions, and the C¹ local unstable manifold of an analytic
    hyperbolic fixed point, are standard facts and are cited as such.
- **A12.1 Control (ii) reformulated** (the Bridge accepted it).
  - The registered meeting system fixed c on an interval. At the depth S2-0 forces (c ≈ 5e-12, m = 9) it is
    ill-conditioned: float cond 2.2e11, ‖A‖∞ 1.1e10. A residual along v_u in the first link cannot be absorbed, so
    it propagates ~λ⁸.
  - That run was stopped by verified PID before any certifying pass, and archived as s2/meet_ii_superseded_fixedc/.
  - **New form:**
    - X = (c, z_1…z_{m−1}, z′_1…z′_{m−1}, c′, α);
    - the links from w_u(c) and from w_u(c′), and the meeting P(z_{m−1}) − R P(z′_{m−1}) − α g = 0;
    - plus the phase condition x(z_{m−1}) = x̂, with x̂ ∈ [x̂₀ ± 1e-15] and uniform contraction over x̂ (van den Berg,
      Breden, Lessard & Murray 2018, Thm 3);
    - float cond 36, ‖A‖∞ 1.7.
  - **Reading:** distinct x̂ give distinct points w_u(c(x̂)) of W^u ∩ W^s. A certificate therefore gives a continuous
    arc, i.e. non-isolation. α ≡ 0 follows from the exact Carter bracket (carter_check.py: {K_r, H} = 0 on
    H = −1/2 with E and L symbolic; two must-fire mutations do not cancel) and the sign-definite ∇K_r·g on the
    meeting hull.
- **A12.2 Binaries.** v1 and v2 differ only in the meet mode (A12.1) and in bvp's choice of the ball radius r (a
  tighter estimate; no decision changes).
  - In-flight point passes used v1. Every certifying pass used v2 (atomic rename; sha256 in s2/binaries.txt).
- **A12.3 Control (iv): the cone lemma in its 2+2 form** (needs a non-author read). It is used for the time-±1 maps
  at L4.
  - *Setting:* the same as A11, with u, s ∈ R², Euclidean norms on each block, [M] = [[A, B], [C, D]] in 2 × 2 blocks;
    m(A) is a lower bound on the smallest singular value of A (≥ 1/‖A⁻¹‖_F), and the other norms are Frobenius upper
    bounds.
  - *Hypotheses:* μ = m(A) − ‖B‖L > 1, ‖C‖ + ‖D‖L ≤ Lμ, and ν = ‖C‖/L + ‖D‖ < 1.
  - *Claim:* W^u(p*) contains the graph over the disc |u − u*| ≤ δ* of a C¹ map h with ‖Dh‖ ≤ L, where
    δ* = (δ − ρ′)/(κ max(1, L)) and κ = ‖A‖ + ‖B‖L.
  - *Proof:* steps 1–3 as in A11, with norms. Step 4: let t₀ be the largest radius with the closed disc in π_u(Γ),
    and suppose t₀ < δ*. On that disc, g(u) = π_u P(u, h(u)) is continuous and injective, with
    |g(u) − g(u′)| ≥ μ|u − u′|, so |g(u) − u*| ≥ μ t₀ on the boundary circle. By Brouwer degree (invariance of
    domain), g(disc) ⊇ the disc of radius μ t₀. As in A11, P(Γ_{t₀}) ⊂ Γ, so π_u(Γ) ⊇ the disc of radius μ t₀ > t₀,
    a contradiction. ∎
  - W^s(L4) is W^u of the time-reversed flow, so the same lemma applies with σ = −1.
- **A12.4 (iv) set-up.**
  - PCRTBP µ = 1/2 (CKMJ eqs. 26–27). E = −(p² + q²) + 2Ω, with E(L4) = 3.
  - Extended field z′ = σT(f + α∇E) on s ∈ [0, 1] (the CKMJ Example 15 / Thm 16 unfolding; T and α are state).
  - Cones at δ = 1e-7; endpoints at radius ρ = 2.5e-8 (< 0.9 δ*). n segments of equal flow time T.
  - Unknowns (θ, x_1…x_{n−1}, φ, T, α).
  - **PASS:** Krawczyk (CKMJ Thm 30) certifies AND a rigorous C⁰ time-shift of the certified node nearest p̄ lies
    within 1.66e-9 (Euclidean) of p̄, CKMJ Table 4. The Euclidean ball is inside any max-norm ball of the same radius.
- **A12.5 The interval-wrapping fix (v3), disclosed.** All certifying passes ran on v3.
  - v2 applied an interval DP to a vector that was already a box, in three places: the η correction, the s_u
    (or c, c′) column, and the tangent v. That loses the stable-direction cancellation (|DP s̃| ≈ 0.03 against
    |DP||s̃| ≈ 21).
  - The v2 Kerr pass therefore had Y 4.8e-13 > r 1e-13: a FAIL, archived in s2/superseded_v2_wrapping/.
  - The MN, sabotage and (ii) v2 passes had the same ≥ 27η term in Y, which already exceeded their r, so their
    failure was certain. They were stopped by verified PID before finishing (~3 core-h saved).
  - **v3:** DP acts on ũ and s̃ as thin vectors, and the [−L, L] and [−η, η] factors are applied after. v carries
    two thin chains, v = vU + [−L, L]·vS. The r estimate uses η/10 (it only chooses r; no decision depends on it).
- **A12.6 Control (iv): the L4 front end needed several float set-up repairs before a well-posed rigorous pass.**
  All decisions were made only by s2_l4, and each superseded attempt is archived as s2/superseded_l4_*.
  - **Repairs, in order:**
    1. The cone L-ladder start formula (it divided by a negative number).
    2. A noisy finite-difference Jacobian replaced by the analytic one.
    3. A float Newton convergence check added.
    4. The guess anchored to p̄ (the W^u half to 3.9e-10), with the W^s seam built in the linear regime near L4.
    5. Scaled unknowns, structured uncertainties, and adaptive segment lengths (each ‖Dφ‖ ≤ 8).
  - **The decisive change: mode bvp2.** The fixed-radius endpoint conditions left the orbit's time-phase weakly fixed:
    σ_min ≈ ρ ≈ 6e-10, with a singular vector along the flow. bvp2 instead uses:
    - Cartesian endpoints u, s ∈ R² on W^{u,s}_loc;
    - fixed segment times;
    - a phase row ⟨f(x̄_k), x_k − x̄_k⟩ = 0 at a node with fast flow;
    - X = (u, x_1…x_{n−1}, s, α), dim 4n + 1.
    That gives float cond 2.3e6 and ‖A‖∞ 2.8e3.
  - **Unchanged:** the unfolding argument (CKMJ Thm 16; α ≡ 0 since both endpoints lie in {E = 3}), Thm 30, the cone
    lemma (A12.3), and the PASS rule.
  - **Reach** is checked rigorously: |u|, |s| + √2 r ≤ δ*.
- **A12.7 Non-author read of A12.3 (the Bridge, 2026-11-27): CORRECT. A12 ACCEPTED as a whole.** These wording items
  are folded in; the argument is unchanged.
  - **(w1) m(A)** := 1 / sup_{A ∈ [A]} ‖A⁻¹‖_F ≤ σ_min(A) for every A ∈ [A]. s2_l4 computes it from the interval
    inverse adj(A)/det(A), which encloses every A⁻¹, and fails closed if det(A) contains 0.
  - **(w2) Closedness**, which A11's "Γ ended at e" and A12.3's "largest t₀ with the CLOSED disc in π_u(Γ)" both need.
    - A = ∩_n Pⁿ(B) is compact.
    - A ⊂ W^u(p*): for x ∈ A, x − p* ∈ K (step 3), and backward iterates contract |Δu| by ≥ 1/μ with |Δs| ≤ L|Δu|,
      so x_n → p*.
    - So Γ can be taken as the component of A itself, and e and the closed disc lie in Γ. This line applies to A11
      as well.
  - **(w3) |u*|, |s*| ≤ ρ′** are Euclidean block norms in the 2+2 case, and the σ = −1 (W^s) application checks
    H1/H2 with its OWN [M], for the time-reversed map. Confirmed in code:
    - cone_s runs φ₋₁ with its own frame Ts and its own [M] = Ts⁻¹ DP Ts.
    - Before this read, s2_l4 had ASSUMED L4's enclosure was < 1e-36, in the max-norm, and left ρ′ out of the
      bvp2 endpoint bound h.
    - It now measures ρ′ = √2 ‖Ts⁻¹‖_∞ w(L4) = 2.57e-38 (Euclidean block bound), and uses h = ρ′ + L(|u| + ρ′) and
      the reach |u| + √2 r + ρ′ ≤ δ*.
    - Both cones and the bvp2 certifying pass were rerun (s2/l4_iv/*_w3.*). The results are identical: L, δ*, and
      Y 1.24e-11, Z 0.163, r 5.91e-11, CKMJ distance 4.82e-10. The MN-side A11 code (1-D blocks) already had ρ′
      in η = ρ′ + L(|u| + ρ′).
- **A12.8 Scope of the claim (the Bridge: "proved" may be used with S2's stated scope).**
  - One β = 3/100, (M, a) = (5, 3), the registered level; qualitative h_top > 0.
  - Control (iii) shows that the field flows into the certificate. It is NOT a sensitivity test of transversality.
  - The persuasive margin is MN's v_x/|v| = 3.1e-5, against Kerr's enclosure half-width ~6e-9 relative: ~500×
    outside 0.
- **A12.9 A trust-rule gap, found by me after the Bridge's acceptance, and disclosed.**
  - The CAPD trust rule (NAN_SAFEGUARD.md) requires every interval entering a certificate decision to be
    finite-checked (`capd_proof::require_finite` / `certainly_*`). The reason: CAPD multiplication can swallow NaN
    ([0, NaN]·2 = [0, 0]).
  - s2_main (v3) and s2_l4 checked the flow images and return times. They did NOT check the C¹ derivative
    enclosures, and decided Krawczyk, the sign tests and the cone hypotheses by raw bound comparisons.
  - **Status:** the printed results are finite and agree with float to 4 digits, but that is not the rule. Until the
    certifying passes are rerun with the guard, the MN result and controls (i)–(iii) are "certified under v3, pending
    the NaN-rule rerun".
  - **Fixed in v4:** the derivative enclosures (DPhi, DP, DP_sec; the L4 6 × 6 D) are finite-checked where they are
    produced, and every decision goes through the `certainly_*` helpers.
  - **Control (iv) has been rerun on v4:** identical (s2/l4_iv/*_v4.*).
  - **MN-side reruns on v4** (S2-1 to S2-4 and (i)–(iii)) cost ≈ 6 core-h, beyond the 12 cap (≈ 11.4 used). The
    Bridge and Sumit decide.

## A13. The v4 rerun with Tier-1 dumps, and the Tier-1 checker (dated 2026-11-27; written BEFORE launch; the Bridge's GO)
- **Run.** The MN-side certifying passes, rerun on v4 (the NaN rule on every decision, A12.9):
  - MN, Kerr (i) and sabotage (iii): S2-1 fp, S2-2 cone and S2-3/S2-4 bvp, from the committed refined specs;
  - control (ii): meet, from its refined spec.
  - Each writes a Tier-1 dump: every CAPD-produced enclosure that enters a decision (the input box of each pass, the
    point images, the return times, the 2 × 2 section derivatives, and the chosen r), as exact MPFR hex endpoints.
  - No refinement passes, and no new floats.
- **Conduct.**
  - Mac mini, ≤ 4 single-core jobs, nice 10. Leave Sumit his cores.
  - Measured cap 7 core-h: pause my own PIDs and report if it is reached. Never kill.
- **Sealed expectation (before launch).** Every decision is identical to v3:
  - fp CERTIFIED ×3; cone CERTIFIED ×3;
  - bvp CERTIFIED ×3, with v_x excluding 0 (MN, sab) and containing 0 (Kerr), and v_px excluding 0;
  - meet CERTIFIED, klemma OK;
  - (iii) p disjoint.
  - Every printed enclosure (Y, Z, r, p, v, L, δ*) agrees with v3 to its printed digits.
  - If ANY decision flips: stop at the checkpoint and report before anything else.
- **The Tier-1 checker** (`tier1_check.py`, python-flint 0.9.0 / Arb, rigorous ball arithmetic).
  - **Inputs.** It is written from the REGISTERED formulas (A6, A10–A12 and the lemma statements), not ported from
    the C++ decision code. It parses the specs as exact rationals and the dumps as exact binary rationals.
  - **It re-derives:**
    - (a) F(x̄), with the η mean-value term in its thin form (DP s̃)·[−η, η];
    - (b) DF over the ball;
    - (c) Y = ‖A F‖∞, Z = ‖I − A DF‖∞, and Zr − r + Y < 0 (CKMJ Thm 30);
    - (d) the A1 tangent chains vU, vS, v = vU + [−L, L] vS, and the sign of v_x and v_px;
    - (e) the cone [M] = T⁻¹ DP T, H1/H2 and δ* (A11);
    - (f) the meeting system with the phase row, and ∇K_r·g on the hull (from the K_r formula);
    - (g) (iii)'s disjointness.
  - **It verifies coverage:** every pass's input box contains the set the registration requires (node ± r, the
    W^u endpoint segment with its η-tube).
  - **Mapping:** each registered inequality gets one checker line, recorded in the checker's header.
- **Must-fail cases, registered now; each must make the checker FAIL** on a copy of a real dump:
  - (m1) one DP entry's interval shifted by 10 × its width, so that Y or Z changes;
  - (m2) one entry replaced by NaN, and separately by +∞;
  - (m3) a sign flipped in one v-chain matrix entry;
  - (m4) the A12.3/A1 norm taken as max instead of Euclidean where it matters, i.e. the w3 check of control (iv)'s
    block norm. If (iv) has no dump, (m4) is applied to the A11 1-D case as a box-norm swap of Y and it must change
    the verdict margin; reported either way.
  - (m5) a pass input box shrunk below node ± r, so that coverage FAILS.
- **The checker's verdict counts only after the Bridge's non-author read** of the checker against this registration.
- **Tier 2** (a second integrator) is not approved: it goes to Sumit, Kerr one-return pilot first.

### A13.1 Results (dated 2026-11-27, 21:13–21:50 IST; written after the runs)
- **The v4 rerun: the sealed expectation HOLDS.**
  - All four jobs ended rc 0 (19:35:08 → mn 21:08:40, kerr_i 20:34:03, sab_iii 21:05:15, meet_ii 21:12:55).
  - All 10 outputs (fp, cone, bvp × 3, and meet) are byte-identical to v3 once the wall-time fields are stripped.
    Every decision and every printed enclosure is unchanged: no decision flipped.
  - Spend: 5.67 core-h measured (1.56 + 0.98 + 1.50 + 1.63), under the 7 cap. No pause was needed.
- **The Tier-1 checker on the real dumps: every verdict agrees** (`s2v4/tier1_run.out`). VERDICT MN, (i), (ii)
  and (iii) are all true.
  - MN bvp: Y 7.835e-16, Z 3.4222e-4, r 1.1975e-14; v_x ⊂ [1.12449e7, 1.13004e7]; v_px ⊂ [−3.58821e11, −3.58821e11];
    p_x ⊂ [10.582227722086325, 10.582227722086344].
  - Kerr: v_x ⊂ [−2.2439e4, +2.2439e4], which contains 0.
  - (ii): Y 1.526e-15, Z 2.962e-4; ∇K_r·g ⊂ [36.2511267855, 36.2511267857].
  - (iii): disjoint.
  - **The checker's δ\* is 3.9e-9 (relative) BELOW CAPD's.** For example MN: 3.73542765188e-11 against
    3.73542766629e-11. The cause is that the checker forms [M] = (T⁻¹ DP) T in Arb, and interval matrix products
    depend on association order. Its |a| upper bound is ~1e-7 wider on an entry of width 1.9e-2. Both are valid
    enclosures, and the reach is re-checked with the checker's own (smaller) δ\*.
  - **One check was added after A13** (it tightens the checker; it relaxes nothing): meet.spec's frame centre must
    equal Kerr fp's w. This mirrors the existing check that each chain's cone and bvp centre equals its fp centre.
- **Must-fail cases** (`s2v4/tier1_mustfail.out`):
  - **(m1) did NOT fire, as registered.** Shifting the MN bvp_ball3 D[0][0] interval by 10 × its width changes Z
    (3.42221167e-4 → 3.42221183e-4) and v_x (by ~1e-1, i.e. 1e-8 relative), but the verdict stays CERTIFIED.
    - That is the correct behaviour for a sound checker: the shift is ~1e-13 relative, far inside the margin.
    - So (m1) as registered was a defective must-fail design ("each must FAIL" cannot hold for a perturbation
      inside the margin). The registered wording is NOT amended here.
    - **Post-hoc supplement (m1p), not registered, disclosed as such:** the Bridge's wording "a perturbed Y entry".
      The MN point image P(z_3)_x is shifted by 2r_bvp; Y becomes 1.404e-14 > r 1.197e-14 and MN is NOT certified:
      **FIRED.** Whether (m1p) stands in for (m1) is the Bridge's call.
  - **(m2) FIRED ×4.** One endpoint of a real dump FILE (mn/bvp.dump, the first D entry) was replaced by the text
    nan, inf, @NaN@ and @Inf@, and run through the full pipeline; each time it is refused at parse ("non-finite dump
    endpoint").
    - (An earlier draft tested only the token parser. It was replaced by the file-level injection before any
      reported run.)
  - **(m3) FIRED.** A sign flip in bvp_ball4 D[1][0] (a v-chain matrix entry) gives Z 15.67 > 1, so MN is not
    certified; v_x also moves to [5.63e6, 5.66e6].
  - **(m4) changed the margin, reported.** (iv) has no Tier-1 dump (s2_l4 has no dump writer; (iv) was outside
    the GO list), so the registered fallback applies.
    - The box-norm swap for Y (1-norm instead of ∞-norm) moves MN's bvp margin from −1.1187e-14 to −1.0424e-14:
      changed, verdict still CERTIFIED.
    - The A12.3 w3 max-vs-Euclidean case is therefore NOT exercised by Tier 1.
  - **(m5) FIRED.** The bvp_ball5 x-box shrunk to 1/4 of its width: CheckFail "mn bvp ball5 box" (coverage).
- **The A2 artifact (PREREG.md:123), regenerated** (`a2_cond_shift.py/.json/.out`, plus `_nearest`; float only;
  1.4 min + 0.7 min).
  - The base cond values reproduce S1's JSON exactly.
  - The claim "cond changes by < 10% at all four zeros" does NOT reproduce at β = 1e-2:
    - from the zero s_u, the changes are 0.5%, 16.9%, 4.0% and 10.7%;
    - from the nearest-sample s_u, 0.3%, 4.2%, 2.5% and 13.1%.
  - At β = 3/100 it holds (≤ 6.8%).
  - **Correction:** "under n → n ± 1, cond(DF) changes by ≤ 17% at β = 1e-2 and ≤ 7% at β = 3/100; its order of
    magnitude does not depend on n."
  - No S2 decision depends on A2; it explained the conditioning only. The S2_0_RESULT triage line that called this
    "measured and quantified" relied on the < 10% figure and is corrected here.
- **The audit sweep's hits in this folder, triaged one line each** (the cues are "independent" and "fitted
  parameter"; I could locate 8 + 1 of them; I do not have the sweep's own list):
  - INDEPENDENT_RECHECK_SCOPE_DRAFT.md:1, :44, :49, :51, :68 (local, uncommitted): FALSE POSITIVE. They describe the
    PROPOSED second implementation and claim no independence that exists. :68 is headed "not a substitute".
  - S2_RESULT.md:90: FALSE POSITIVE. It states that NO independent re-check has been done.
  - S2_0_RESULT.md:71: FALSE POSITIVE as a cue (it quotes :123), but its content is corrected above.
  - PREREG.md:123: the cue is a false positive ("independent of n" is a dependence claim, not a verification claim),
    BUT the number is overstated; see the A2 correction above.
  - PREREG.md:436 (A12.1) "float cond 2.2e11, ‖A‖∞ 1.1e10":
    - cond 2.20e+11 is in the committed archive s2/meet_ii_superseded_fixedc/meet_ii.log:3;
    - ‖A‖∞ 1.1e10 was printed in-session and is NOT in that log. It is unbacked by any artifact, and only explains
      the abandoned fixed-c form.
- **Status:**
  - A12.9's hold condition (rerun on v4) is MET with identical results. Lifting "held" is put to the Bridge.
  - The Tier-1 agreement counts only after the Bridge's non-author read, which now also covers (m1)/(m1p) and (m4).
  - Tier 2 is not started.
  - Nothing is pushed.
- **Spike spend:** ≈ 14 (before A13) + 5.7 (A13) ≈ 19.7 core-h of the ≤ ~20 Sumit approved. **Any further compute
  needs a new budget.**

### A13.2 The Bridge's rulings on A13.1 (dated 2026-11-27; after its non-author read of tier1_check.py, all 398 lines)
- **(a) Checker read: CORRECT.** The Tier-1 verdict now counts. Two notes, neither needing a rerun:
  - **(n1)** F's meeting rows omit the −α̂g term. This is right because the centre has α̂ = 0 by construction:
    α is not a spec variable (meet.spec has no α key), so it enters only through DF's α column (−g).
  - **(n2)** Tier 1 covers MN and controls (i)–(iii). It does NOT cover control (iv), which has no dump, so the w3
    max-versus-Euclidean case is untested by Tier 1. (iv) rests on the CAPD pass alone.
- **(b) Must-fail record:**
  - **(m1):** did not fire. The case was mis-designed (a DP shift enters Z, not Y, and stays inside the margin);
    the checker behaved correctly.
  - **(m1p):** post-hoc, unregistered, fired. The Bridge ACCEPTED it as a disclosed substitute for (m1).
  - (m2), (m3) and (m5) fired. (m4) changed the margin, as registered.
- **(c) The A12.9 hold is LIFTED.** "Proved" may be used, within S2's scope, together with this sentence:
  "a computer-assisted proof: every decision was re-evaluated independently from the dumped enclosures (Tier 1,
  Arb); the flow and derivative enclosures themselves rest on CAPD (an independent integrator re-check, Tier 2, has
  not been done)."
- The PREREG:123 correction (≤ 17% at β = 1e-2, ≤ 6.8% at 3/100) is accepted as triaged.
- **The spike closes** at ≈ 19.7 of ≈ 20 core-h. Nothing more runs. Tier 2 and the push are Sumit's.

## Erratum to A11 step 4 and A12.3 step 4 (appended 2026-12-01; found by the preprint-v3 cold read; no result changes)
- **The gap.** Step 4 of A11 takes Γ as the component of W ∩ A, with W the LOCAL unstable manifold, and then uses
  "P maps the arc [p\*, e] onto an arc of W". But P maps W into the global W^u(p\*), not necessarily into W. So
  "P([p\*, e]) ⊂ Γ" does not follow as written. A12.3's step 4 inherits the same gap ("As in A11, P(Γ_{t₀}) ⊂ Γ").
- **The repair, checked step by step:**
  - Let Γ be the connected component, in the intrinsic topology of the immersed manifold W^u(p\*), of W^u(p\*) ∩ A
    containing p\*. It is non-trivial, because the local unstable manifold near p\* lies in A. By step 3 it is a graph
    over u.
  - If Γ ended (on one side) at e with t = |e_u − u\*| < δ\*, then every y = P(x), x ∈ [p\*, e], lies in B by the
    choice of δ\*. Its preimage x is in A, so y ∈ A.
  - So P([p\*, e]) is a connected subset of W^u(p\*) ∩ A containing p\*. Hence it lies in Γ.
  - P(e) lies on the same side as e: on K, (MΔ)_u has the sign of Δu, because a_min > |b|_max L. And it is at
    u-distance ≥ μt > t. That is a contradiction.
  - In A12.3 the same holds with P(Γ_{t₀}) ⊂ W^u(p\*) ∩ A connected and containing p\*. No sign argument is needed
    there, because the degree argument already gives the full disc of radius μt₀.
- **No numerical hypothesis, constant or result changes.** S2, control (iv) and Option 0 use exactly the lemma's
  stated hypotheses and conclusion.
- The preprint v3 draft carries the repaired proof (branch preprint-v3-packet).

## A14. Step 0: a sharper slope and a tighter fixed-point radius (labelled addendum, 2026-12-03 11:53 IST; append-only)
- **Status.** Registered for MN only. No certified run uses it before the Bridge's further word. It changes no past result: A11, A13 and every published number stand. Written by Claude Opus 5.5 (Quantum). Both lemmas were proposed by Claude Fable 5.2; they were read CORRECT by a cold AI reader, and this wording was read CORRECT by the Bridge (its additions are included). No human expert has read it.
- **Seen before registration (disclosed):** every number below was computed, from committed outputs only, before this text was committed.
- **Lemma S.** Setting and hypotheses: A11 with its erratum, (H1), (H2); D = {|u − u\*| ≤ δ\*}; h the C¹ graph over D; g(u) = F^u(u, h(u)). *Claim:* |h′| ≤ L′ := |c|_max/(μ − |d|_max) on D.
  1. *Invariance.* Take u ∈ D with g([u\*, u]) ⊂ D. Let y = P(x), x on the graph over [u\*, u]. Then |y_u − u\*| ≤ δ\*. Also |y_s − s\*| ≤ L|y_u − u\*|, because along the segment from p\* to x the mean-value matrix lies in [M] (B and [M] are convex), x − p\* ∈ K, and (H1) maps K into itself: |c + d t| ≤ |c|_max + |d|_max L ≤ Lμ ≤ L(a + b t) for |t| ≤ L. So y ∈ B by the choice of δ\*; x ∈ A, so y ∈ A. The image is a connected subset of W^u(p\*) ∩ A containing p\*, so it lies in Γ, a graph: F^s(u, h(u)) = h(g(u)).
  2. *Covering.* g(u\*) = u\* and g′ = F^u_u + F^u_s h′ ≥ a_min − |b|_max L = μ > 1 on D. So g is increasing and |g(u) − u\*| ≥ μ|u − u\*|. By the intermediate value theorem each v ∈ D is g(u) for exactly one u ∈ D, with |u − u\*| ≤ |v − u\*|/μ and g([u\*, u]) = [u\*, v] ⊂ D. Injectivity of P is not used.
  3. *Bound.* m := sup_D |h′| ≤ L is finite. Differentiate step 1 at u: h′(v) g′(u) = F^s_u + F^s_s h′(u), the partials taken at a point of B, hence in [M]. At the edge of D the identity is differentiated one-sidedly (h is C¹ on the closed D). So |h′(v)| ≤ (|c|_max + |d|_max m)/μ for all v ∈ D, i.e. m(μ − |d|_max) ≤ |c|_max; by (H2) |d|_max < 1 < μ. ∎
  - *Use:* η′ = ρ′ + L′(|ū| + ρ′); the tangent lies in ũ + [−L′, L′] s̃. The reach δ\* still uses L.
- **Lemma R.** T(x) = x − A F(x); max norm; Y ≥ |A F(x̄)|, Z ≥ sup ‖I − A DF‖ over the closed ball B(x̄, r) on which Y + Z r < r was tested. The certified zero z\* lies in that same closed ball, so |z\* − x̄| ≤ r is available, and T(z\*) = z\*. Hence |z\* − x̄| ≤ |T(z\*) − T(x̄)| + |T(x̄) − x̄| ≤ Z|z\* − x̄| + Y ≤ Y + Z r. ∎ *Use:* ρ′ = ‖T⁻¹‖_∞ (Y + Z r), T the frame.
- **MN values, β = 3/100** (Arb, 256 bit, rounded outward; from s2v4/mn and s2/mn; script local, sha256 0b58f57023142918bb8c473c3b421827cc9b7e3ca1fa72ca304e36a18c61241c): L′ ≤ 3.484291e-4; fixed-point radius ≤ 1.546059e-21; ρ′ ≤ 2.2074e-21; η′ ≤ 7.981596e-16. The half BVP re-evaluated on the committed dump at the same r (its C¹ boxes contain the smaller ones):

| | S2 constants | S | S + R |
|---|---|---|---|
| η ≤ | 2.755667e-14 | 7.983002e-16 | 7.981596e-16 |
| Y ≤ | 7.835357e-16 | 2.270048e-17 | 2.269649e-17 |
| Z ≤ | 3.422212e-4 | 1.008488e-5 | 1.008488e-5 |
| v_x width ≤ | 5.552e4 | 5.551e4 | 5.551e4 |

  - *What it does NOT do:* the v_x width does not move. It comes from the derivative enclosures, not from L. Step 0 helps the fit, not the direction clause. These values share S2's enclosures and are not independent of them.
- **Plants.**
  - *Code-consistency plants* (they show that a wrong formula is refused, NOT that the lemma is sound): the checker must refuse L′ divided by 10, and a fixed-point radius below Y + Z r.
  - *Soundness test with power, for S* (script local, sha256 ee1eb0998dc56a3f34e9c6e803d34077082e017c158be3535a5f5a1a3e05f894; arithmetic on committed dumps): tilt the frame, ũ → ũ + τ s̃. The manifold's slope at p\* is then near −τ and is enclosed from the fixed-point ball's derivative alone, without Lemma S. L′ in the tilted frame must be ≥ that slope (it can fail), and planted versions must fall below it. H1/H2 were checked in each tilted frame, and the tilted box lies inside the hull box.
    - τ = ±1/100: L′/slope 1.036 (both signs); τ = ±1/20: 1.009 and 1.008; τ = 1/10: 1.006 (ratios are displays, rounded up). L′ ≥ slope in all five.
    - Planted L′/10, L′/2 and |c|/(2μ): REFUTED in all five. Planted denominator 1.02μ + 2|d|: refuted at |τ| ≥ 1/20, not at 1/100. At τ = 0 nothing is refuted (the true slope is below 1e-13), so the untilted frame has no power.
    - *Limit:* it tests the formula at p\* only, on one [M]. Over the rest of D, S rests on its proof. R has no soundness plant; it rests on its proof.
- **If used later, the code changes:** cone prints L′ (rounded up) beside L; fp prints Y + Z r; bvp uses L′ in η and the tangent and L in δ\*; the Tier-1 checker recomputes all of them.
