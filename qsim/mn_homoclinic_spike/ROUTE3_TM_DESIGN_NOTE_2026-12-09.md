# Route 3, Stage 2: design note for a proof-grade version (2026-12-09; thinking only, no runs)

Asked by the Bridge with Sumit's word after the Stage 1 gate (TM_WALL_DEMO_PREREG.md, result 363b272). For Neon's review; Sumit decides. Nothing here is built or run. **Every size, time and cost figure below is an ESTIMATE**, labelled where it appears.

## 0. What Stage 1 established (float, not rigorous)
- **On node 8's real orbit, over the whole w 1e−2 β box to T_stop,** carrying β as a polynomial of degree ≥ 4 in every tracked quantity keeps both the position and the first derivative J1 at the float truth (ratio 1.00), with no slicing.
  - Degree 3: 1.13. Degree 2: 27. Degree 1: fails, like CAPD's C1/Cⁿ sets (rx 6222, rJ 21.8).
  - The QR frame and slicing were not needed.
- **The O1 wall was the enclosure's self-feeding:** an interval Jacobian over a set that was too wide in β. A polynomial in β removes the width at its source.
- **The fourth leak was the thin (a, b) box (about 1e−5).**
  - In the leftover, it wraps.
  - Carried to first order through J1, it is exact.
  - With a global second-order bound (‖D²f‖ ≤ 20), it costs 13× at the β curve's thinnest point (t ≈ 102).
- **Not measured in Stage 1:**
  - second derivatives (D′, needed by route 3's t′ assembly);
  - the other 8 returns;
  - β beyond [0, 1e−2];
  - any rigorous arithmetic.

## 1. What Stage 4 would certify (plain words)
- **Claim.** For every β in a stated range [−β*, β*] (route 3's draft target β* = 0.03), the Manko–Novikov reduced flow at the paper's (E, L), on the mass shell H = −1/2, has a transversal homoclinic orbit to the hyperbolic periodic orbit γ_β. By the Smale–Birkhoff theorem it therefore has a horseshoe for its return map, and positive topological entropy.
- **Route.** The same proof structure as route 1 (ROUTE3_TM_PREREG_DRAFT.md §1):
  - the splitting function satisfies t(0) = 0 exactly;
  - on each piece of a partition of [−β*, β*], 0 ∉ [t′], with one common sign;
  - so t(β) = β·t′(ξ) ≠ 0 for β ≠ 0.
- **How it is certified:** a Taylor-model Krawczyk for the BVP X(β) and the telescoped [t′], with every quantity carried as a polynomial in β.
- **What it extends.** It replaces "small β" (Step A, proved at scope) by an explicit range. Theorem 2 (Melnikov, printed level) is unchanged.
- **Conditions already binding on any such claim:**
  - F2 (CFdlL Part II read at source);
  - the lemma's non-author read;
  - a Tier-1-style Arb re-check of the decision arithmetic, by a separate session;
  - the cite-everything rule;
  - "computer-assisted" stated plainly.

## 2. The (a, b) treatment: a first-class design choice
- **Where the (a, b) box came from.** In D0 and O1 it was the coverage box: a fitted cubic centre's residual (sup |t_a| = 1.59e−5) plus the node ball (2.3e−10), inside a C3 parallelepiped.
  - In a Taylor-model Krawczyk the centre X̄(s) is itself a degree-q polynomial from float continuation. The transverse uncertainty is then only the Krawczyk ball, r ≈ 1e−11 (route 1's radius), not 1e−5.
  - At r ≈ 1e−11 the second-order term is ½·‖D²Φ‖·r² ≈ ½·(1e6)·1e−22 ≈ 1e−16, using an ESTIMATED ‖D²Φ‖ ~ 1e6 over a return. That is negligible even under a global bound.
- **Choice 1 (recommended): a 1-variable Taylor model in s, with the ball in the remainder.**
  - Every quantity is degree N in s, plus an interval remainder.
  - The ball enters as DΦ(set)·[−r, r], by route 1's A3 rule (both forms, intersected).
  - 5 coefficients per quantity at N = 4 (9 at N = 8).
  - This is Stage 1's structure with a better centre.
- **Choice 2 (fallback, if the ball cannot be made small enough): a 3-variable Taylor model in (s, a, b).**
  - Degree 4 in total: C(4 + 3, 3) = 35 coefficients per quantity.
  - Anisotropic variant: degree 4 in s and degree ≤ 2 in (a, b), with cross terms. About 30 coefficients.
  - The second-order (a, b) term is then in the polynomial, and only third-order terms reach the remainder, with a local (per-step) D²f bound on the current set instead of a global 20.
  - Cost: about 7× choice 1 per operation (35² against 5² products, ESTIMATE ~50× worst case for the dense product; sparse anisotropic ~10–20×).
- **The deciding test** (a cheap mechanism test, before any build): in the float prototype, set the (a, b) box to the Krawczyk-ball size (1e−11) and rerun the full set with the global D2 = 20 bound. If rx stays near 1, choice 1 is enough. This is test T3 in §7.

## 3. Option A against option B
- **Option A: CAPD with β (and a, b) as state variables.**
  - This is what D0 and O1 already did: β as the 5th state, Cⁿ jets.
  - CAPD's sets (C0, C1, Cⁿ doubletons and tripletons) are affine in their initial box. The β-dependence beyond linear goes into the r box, and from there into the self-feeding loop.
  - Measured:
    - C0, C1 and Cⁿ all fail together at w 1e−2;
    - slicing fixes the position but not the jets (Cⁿ order 4 at k 74: J1 width 65 against a true ≤ 20);
    - the registered cost floor is then ≥ 17.8·k core-h, so BLOCKED at k 74.
  - CAPD has no Taylor-model-in-parameters set type. Its HO sets are higher-order in time, not in parameters.
  - A thin-jet route (3b in the draft: coefficients from thin jets at β̄, remainder from a C^{q+1} pass over the set) needs that set pass, and the set pass wraps.
  - **Verdict: A is the measured dead end.** It is kept only as an independent check at points (thin jets at fixed β, where CAPD is excellent).
- **Option B: our own rigorous 1-D Taylor model in β, in a validated integrator.**
  1. **The Taylor-model type.**
     - Coefficients: Arb balls (or MPFR intervals) at 128+ bits. The remainder is an outward-rounded interval.
     - Products truncated at degree N, with the dropped part bounded rigorously (the sum of |coefficient| upper bounds, or Bernstein bounds for tightness).
     - Elementary functions by Taylor series about the constant term, with the Lagrange remainder bounded by interval evaluation of the (N + 1)th derivative over the whole range. That replaces Stage 1's estimate.
  2. **Validated time stepping.**
     - A Taylor method in t of order p (15, as CAPD's setting), with Taylor-model-valued coefficients from automatic differentiation of the generated field `mn_field<S>`.
     - A rigorous a priori enclosure of the solution over the step: Picard iteration in Taylor-model arithmetic, or CAPD-style "rough enclosure then refine".
     - The step's remainder bounded from the a priori enclosure and added to the leftover.
     - The QR frame (Lohner) kept for the leftover: not needed in Stage 1, but cheap insurance.
  3. **Variational data:** J1, and the second variational D′ (∂/∂β of DP) for t′, in the same arithmetic.
  4. **Section crossings:** the crossing time τ(s) as a Taylor model, by Taylor-model Newton on y(t, s) = 0. Containment comes from the a priori enclosure over a time window.
  5. **The Krawczyk and the t′ assembly:** route 1's mathematics unchanged, with Taylor-model arithmetic in place of intervals (draft §3).
- **Option B′ (existing software): Julia TaylorModels.jl `validated_integ` / TaylorIntegration.jl.**
  - It already implements a multivariate Taylor model in (t, parameters) with rigorous remainders, Picard validation and shrink-wrapping, over BigFloat intervals.
  - It is the natural *second implementation* (§5), or the first, if its cost at BigFloat is acceptable (draft open question D0).
- **Recommendation: B, choice 1 (1-D Taylor model, ball in the remainder), as implementation 1. B′ as implementation 2.**

## 4. Tight enclosures of the MN field on polynomials: the hard functions
The generated field (mn_field.h, 417 lines) is rational in (x, y, p_x, p_y), with sqrt and exp. In Taylor-model arithmetic each function needs a rigorous enclosure over the polynomial's range. The hard ones:
1. **Half-integer powers of t6 = x² − 1 + y²:** 1/√t6, t6^{−3/2}, t6^{−5/2} (t7, t8, t46).
   - Domain: t6 > 0, which is where O1's sqrt failed.
   - Stage 1's orbit keeps t6 ≥ 8.9, so the series converge fast. The enclosure must still prove t6's range positive at every step: a hard gate.
2. **The quadrupole exponentials:** exp(β·(3x²y²/t6 − 1)/t6^{3/2}) and the products exp(±2β·…), exp(±4β·…) (t9, t21, t24, t38, t40).
   - They are compositions exp ∘ rational with β inside: the β-dependence is exactly what the polynomial must carry.
   - The arguments are O(β·0.03) here, so they are mild. Their derivatives multiply through the chain rule into D′.
3. **The big denominator** t26 = k²·[α²(…)² + (…)²], a sum of squares times exponentials. It must be bounded away from 0 rigorously; a positivity proof on the Taylor model.
4. **The lift's sqrt** (p_y from the energy shell). Its radicand must stay positive on the start set.
5. **The section-crossing solve:** division by ẏ, which must be bounded away from 0 near the crossing.
6. **Second derivatives** for D′: the dual-of-dual (hyper-dual) arithmetic over Taylor models, cost about 3× J1's.

## 5. Two-implementations plan
- **Implementation 1** (C++ or Python + python-flint/Arb, our code): option B as in §3. Guard-built, build-stamped, with outward rounding throughout.
- **Implementation 2:** Julia TaylorModels.jl (independent code base, a different validation algorithm). Exact Mac-mini versions pinned under the air-install rule. The same pieces and outputs.
- **Agreement rule:** on every piece, the two [t′] enclosures must intersect and have the same sign. Both are reported.
- **Reviews and controls:**
  - the decision arithmetic is re-checked in Arb by a separate session (Tier 1);
  - implementation 1's code gets a non-author read (the faithfulness rule, as for Lean);
  - controls c1–c11 from the draft (§6 there) run in both implementations, including the known-answer harmonic oscillator (c6) and degree 1 (c11), which must reproduce the wall.

## 6. Size and cost (ESTIMATES, unmeasured)
- **Development, implementation 1:**
  - Taylor-model type with rigorous elementary functions: 3–5 days;
  - validated stepper, a priori enclosure, crossing solve, variational and second-variational data: 1.5–3 weeks;
  - Krawczyk and t′ in Taylor-model arithmetic, reusing route 1's code: about 1 week;
  - controls: 3–5 days.
  - **Total about 3.5–6 weeks (ESTIMATE).**
- **Implementation 2 (Julia):** setup, field port (code-generated from the same symbolic source) and controls: 1.5–3 weeks (ESTIMATE).
- **Compute per β piece of width 1e−2** (ESTIMATE, from Stage 1's measured 28.6 s for node 8, position and J1, N 4, double):
  - × about 9 for MPFR/Arb (measured double against MPFR: 33 s against 285 s in the wrap log);
  - × 3–10 for validated stepping against RK4;
  - × about 5 for the second variational data;
  - × about 9 for all returns, of which node 8 is the worst;
  - **That gives about 3–30 core-h per piece.**
- **The range** [−0.03, 0.03] at w 1e−2 is 6 pieces, if degree ≤ 8 holds across it (unmeasured beyond [0, 1e−2]): **about 20–180 core-h per implementation, so about 40–360 core-h for both (ESTIMATE).**
  - That is far below the CAPD route's registered floor (≥ 1319 core-h at k 74). The registered rule's c₈ ratio was built for CAPD jets and does not transfer; a Taylor-model engine needs its own calibrated cost model (draft §7).

## 7. Cheap mechanism tests before any build (float prototype, minutes each; Stage 3's first step if Sumit approves)
- **T1, D′ at node 8:** extend tm_wall to second derivatives (hyper-duals). Does degree ≤ 8 keep D′ at the truth? This is the main unknown: t′ needs D′.
- **T2, the other 8 returns and β ∈ [−0.03, 0.03]:** the same ladder on each return, and on the pieces at the range's ends. Does k = 1 at w 1e−2 still hold?
- **T3, the (a, b) leak at the Krawczyk-ball size:** the full set with the box at 1e−11 and the global D2 bound. Does rx stay near 1 (choice 1 enough)?
- **T4, precision:** the prototype in double against a 128-bit build, on node 8. Does t′'s cancellation (about 1e3, per D5d) survive?
- Each test is registered first, with a known-answer control that can fail, as in Stage 1.

## 8. Premortem
1. **D′ needs a higher degree than J1** (curvature in β is weaker than second derivatives in β). T1 tests it.
2. **Other returns or larger β are more curved.** Slicing (lever 3) returns, with a measured piece count. T2 tests it.
3. **Rigorous elementary-function remainders** (§4 items 1–3) are much wider than Stage 1's estimates, and the leftover self-feeds again. Implementation 1's control is c11, against degree q.
4. **Validated stepping collapses its step in the curved stretches** (t 20–40, 100–158), as CAPD's did. A Taylor-model set with a tiny leftover should not, but this is unproven.
5. **Implementation 2 is too slow at BigFloat.** The fallback is a second implementation in C++ by a separate session, from the design only.
6. **Over-reading.** Stage 1 is a float demonstration of the structure, not evidence that the rigorous version will certify.
