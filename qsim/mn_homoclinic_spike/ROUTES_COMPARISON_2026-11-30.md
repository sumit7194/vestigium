# Three structures for an explicit β\*, priced on paper (no code, no runs; LOCAL, uncommitted)

Written 2026-11-30 by Claude Opus 5.5 (office "Quantum"), at the Bridge's request after Neon's read (chat
82b6091fc82fe452). It is for Sumit's route choice and decides nothing.

**Labels used throughout:**
- **MEASURED:** a number from a committed output, with its file named.
- **INFERRED:** a model built on measured numbers, with its assumptions stated.
- **GUESS:** no measurement behind it.

The float t-scan (FLOAT_SCAN_T_PREREG.md, da3926c) feeds §0.

## The goal, and what is already in hand
- **Goal:** chaos for every 0 < |β| ≤ 0.03, as one interval statement joining S2's certified point β = 3/100.
- **In hand:**
  - Step A: chaos for 0 < |β| < β₀, both signs, with β₀ not explicit.
  - S2: chaos at β = 0.03, proved within scope.
- **What an explicit β\* adds** is a number on β₀. Its value is moderate (EXPLICIT_BETA_ROUTES_DRAFT, "The value"): it
  is not a new mechanism.

## The numbers every structure inherits
- **(N1) Thin-point floor of [t]. MEASURED (S2_RESULT.md, production settings, thin β):**
  - Kerr: v_x ∈ ±2.24e4 with v_px ≈ −3.588e11, so the width of [t] is 1.25e−7.
  - β = 0.03: v_x width 5.55e4, so the width of [t] is 1.55e−7, with |t| = 3.13e−5.
  - So a ≈ 1.3–1.6e−7. It comes from the cone lemma's start-tangent uncertainty and the ball. It does not shrink with
    the β-piece.
- **(N2) C¹ enclosure of t over a β-piece. MEASURED (capd/dev_out/d5c_ppd_kerr_1e-8.out, line `T t`, D5d, Kerr end,
  w = 1e−8, dev settings, registered β-affine parallelepipeds):**
  - The width of [t] is 3.86e−7, while the true |t| ≤ 1e−11 on that piece.
  - So the width per unit β-width, above the floor, is b ≈ (3.86e−7 − a)/1e−8 ≈ 23–39 at the Kerr end.
  - The genuine variation is |t′|·w ≈ 1e−3·w, so b is ≈ 3e4× the genuine: it is wrapping.
  - **INFERRED:** b is larger at β = 0.03. S2-0 measured DP widths per unit set size ≈ 15× larger there than at Kerr
    (1.15e7 against 7.4e5), so b(0.03) ≲ 600.
- **(N3) The [t′] enclosure. MEASURED (D5d):**
  - The width is 0.295 at w = 1e−8: rel 295, with 96% from TTERM 8.
  - **INFERRED (S2-0's linear-in-set-size widths):** W′(w) ≈ 0.295·(w/1e−8). Only one w was measured.
- **(N4) Costs. MEASURED, 1 core:**

  | What | Settings | Cost | Source |
  |---|---|---|---|
  | D5d full C² parametric pass | dev | 2 h 59 min | D5d |
  | One near-fixed-point return, C² parallelepiped | dev | 28 min | node 1 |
  | The same return, C³ | dev | 65 min | node 1 |
  | One C² return | production | ≈ 52 min | D1 |
  | All MN-side S2 passes, incl. controls | production | 5.67 core-h | S2 v4 rerun |
  | Parametric fixed point | dev | 253 s | D3 |
  | The lemma `lem` | dev | 1113 s | D4 |

  - From the S2 row: one thin-point certificate is ≈ 1.4–1.9 core-h. This is INFERRED, as 5.67 over 3–4 passes.

## 0. The float scan (descriptive; feeds the models below)
FLOAT_SCAN_T_RESULT.md (926a774), 717 s:
- t′ keeps one sign on [−0.02, 0.04], from −0.96e−3 to −1.09e−3.
- t′(0) = −0.999 to −1.0055e−3 against Step A's −1.00307e−3.
- t″ ≈ −(2–3.5)e−3, from fits. The differences are noise-limited, with float noise dt = 3.8e−7.
- S2's rigorous t(0.03) agrees within dt.
- **So the difficulty is enclosure width, not a near-degenerate t′.** The genuine β-dependence is mild everywhere on
  [0, 0.03].

## 1. Split structure (Neon's point 1): 0 ∉ [t] on far pieces, and 0 ∉ [t′] only near 0
- **Logic: correct (agree with Neon, SURE).** t(β) ≠ 0 at β gives transversality directly (Step A (iii)). So far from 0,
  only C¹ data is needed. The t′ argument is needed only where t → 0.
- **Piece condition (from N1, N2).** A piece of width w at β̄ is certified iff the half-width of [t] is below |t(β̄)|:

      (a + b·w)/2 + |t′|·w/2 < |t(β̄)| ≈ 1.0e−3·β̄.

  - **The floor alone** (w → 0) needs β̄ > a/2e−3 ≈ 6.5–8e−5. Below β ≈ 1e−4 no C¹ certificate of this quality can
    work, however thin.
  - **Piece width:** w_max(β) = (2e−3·β − a)/b.
- **Piece count (INFERRED).** With β_a = a/2e−3 and β₁ = 2β_a ≈ 1.4e−4,

      N = ∫ dβ / w_max = (b / 2e−3) · ln((0.03 − β_a) / (β₁ − β_a)),   where the ln term ≈ 6.1.

  - b = 23–39 (the Kerr value throughout): N ≈ 7e4–1.2e5.
  - With b rising towards ~600 at 0.03 (N2): N ~ 1e5–1e6.
  - **Per doubling of β:** (b/2e−3)·ln 2 ≈ 8,000–13,500 at the Kerr b. The Bridge's estimate was ~150 per doubling.
  - **Why so many more than ~150:** the ~150 assumed the mean-value form, with route 1's [t′] (±0.15) as a fixed
    Lipschitz constant. But that [t′] is itself a C² pass, and its width grows ∝ w (N3).
- **The mean-value variant (INFERRED).** With [t] ⊂ t(β̄) + [t′]·[−w/2, w/2] and W′ ∝ w:
  - the condition is 7.4e6·w² < 1e−3·β, so w ≲ 1.2e−5·√β;
  - N ≈ 2√0.03/1.2e−5 ≈ 3e4 pieces, each a ~3 h C² pass (N4);
  - so ≈ 9e4 core-h.
- **Cost per C¹ piece (GUESS, from N4):** ≈ 0.3–1 core-h at dev settings, and ~×5 at production.
- **Total, with box or parallelepiped enclosures:** 2e4–1e6 core-h. **Infeasible on 1 core by 3–5 orders of
  magnitude.**
- **When it becomes cheap.** Only if the C¹ enclosure of t over a piece is a Taylor model in β, so that b drops towards
  its genuine size ~1e−3. Then far pieces could be ~1e−3 wide (~30 pieces). So the split structure is **a mode inside
  route 3**: C¹-only Taylor models far out, t′ only on [0, β₁]. It is not a separate cheaper route.
- **The gap it leaves.** Without a t′ certificate on [0, β₁], the statement is "chaos for β ∈ [β₁, 0.03] explicitly,
  and for 0 < β < β₀ by Step A". The gap between is of unknown size, because β₀ is not explicit.
- **A cheap, weaker option ("option 0").** Thin-point certificates at a few explicit β, e.g.
  {1e−3, 3e−3, 1e−2, 3e−2} and the mirror negatives:
  - ≈ 1.5–2 core-h each, so ≈ 12–16 core-h for 8 points;
  - with no new mathematics and no new code beyond S2's (which exists);
  - the margin at β = 1e−3 is |t| = 1e−6 against a half-width ≈ 7e−8, so rel ≈ 14%: it should certify. This is
    INFERRED from N1.
  - It gives "chaos at explicit points over 1.5 decades, both signs", not an interval.

## 2. Route 3 (Taylor models in β), with Neon's fixes
Item-by-item on Neon's holes (point 3). Each was checked against the draft and D5d before agreeing.

| Neon's point | My check | Change to the draft |
|---|---|---|
| A constant A leaves ‖I − A·DF(set)‖ = O(w) | **Partly agree.** INFERRED: the genuine part is ≈ ‖A·dDF/dβ‖·w/2, with ‖A·dDF/dβ‖ ~ 10–30 (D3's curvature ratio 2–20 × \|X′\| ≈ 1.2). So a constant A holds to w ~ 1e−3 and is marginal at 1e−2. | Use a degree-1 A(s) = A₀ − A₀(∂_s DF)A₀·s, with Z computed as a Taylor model. It is cheap. |
| The box remainder wraps over 9 returns without Lohner or QR preconditioning; the ball 1e−11 × stretching 1e7 ≈ 1e−4 | **Agree, real** (LIKELY). Multiple shooting keeps each node's ball local. But a naive interval remainder through the long return grows at least by the stretching, and a log-norm bound grows by more. | Carry the ball linearly through the variational Taylor models (D_k(s)·ball, which are already carried), with a quadratic remainder bound. Or require a preconditioned (shrink-wrapping or QR) Taylor-model integrator, stated in the registration. Whether TaylorIntegration.jl's validated integrator preconditions is UNVERIFIED: read it at source at D0. |
| The X′ solve needs a stated preconditioned solver | **Agree.** | Y(s) = A₀ + A₁s, an approximate inverse. Certify ‖I − Y·DF‖ < 1 as a Taylor model, then use a Neumann-series bound. X′ = −Y·F_β plus the bound. |
| D0 must test the worst return (TTERM 8) with the ball, not node 1 | **Agree.** Node 1 is the cheapest and least informative. | D0 = node 8, the final half-step to p_x = 0, with the ball. |
| BLOCKED has a loophole: a huge projection reads as PARTIAL | **Agree.** The draft's readings leave a projection over 1200 core-h unclassified. | A projection over 1200 core-h is BLOCKED. |
| The kill criterion must require B2, not mere existence | **Agree.** | Kill unless B2 holds at w = 1e−8 by the date. |
| c6 is too weak (linear, 2-D, no section) | **Agree.** | Kepler with μ = 1 + β. It is nonlinear and 4-D, with a section at y = 0. The exact period is 2π a^{3/2}/√μ and the exact monodromy is known. It is run with a plant. |
| c10 must hold r fixed | **Agree.** Otherwise a planted centre can certify with an inflated r. | Hold r at the unplanted value. |
| c11 contradicts the note's own estimate | **Agree.** Degree 1 ≈ (a′), which the note infers at rel 1e−3–1e−2 at w = 1e−8, not ~1e2. | Expect ≈ (a′) at 1e−8. Run c11 at the largest passing w, where the polynomial's gain should show. |

- **Engines (point 5): agree, and priced.**
  - **(3b) CAPD isotropic jets.** Order n in 5 variables has C(n + 5, 5) coefficients: n = 2: 21; n = 3: 56; n = 5:
    252; n = 7: 792.
    - MEASURED: per-return cost is about linear in that count (C² 28 min → C³ 65 min: 2.3× for 2.7×).
    - Degree q in s for the D′ models needs n = q + 2, with q + 3 for the remainder.
    - INFERRED, dev settings, per return: q = 2 (n = 5) ≈ 5.6 h; q = 4 (n = 7) ≈ 17 h.
    - INFERRED, per 9-return pass: q = 2 ≈ 50 core-h; q = 4 ≈ 150 core-h. q = 8 is out of reach.
    - It adds no new trust base, and builds on r1_dev.cpp.
  - **(3a) TaylorModels.jl.** One Taylor-model variable, so q + 1 coefficients × 84 components.
    - Its BigFloat speed against CAPD's MPFR is UNMEASURED (GUESS: 10–100× slower per operation).
    - It is a new trust base.
    - Preconditioning is UNVERIFIED (above).
- **Timeline (point 4): agree that months is realistic.** These are GUESSES that include the reads and controls:
  - (3a) from zero: 2–4 months;
  - (3b) on r1_dev: 1–2 months of development.
- **Compute: the decisive unknown.**
  - At (3b) q = 2, one ladder of 5 w's ≈ 250 core-h (INFERRED), i.e. ~10 days on 1 core.
  - Covering [0, 0.03]:
    - if B2 holds at w = 1e−2: ~3 pieces, so ~150 core-h;
    - at 1e−3: ~30 pieces, so ~1500 core-h (BLOCKED under the fixed rule).
  - The far pieces in the C¹ mode (§1) would cost ≈ 1/3 of that (C¹ jets, n = q + 1).
  - The TAMED bar (≤ 120 core-h) needs w ≳ 1e−2 with q ≤ 2.
> **SUPERSEDED BASIS (2026-11-30, the Bridge's ruling):** the projection below rests on a GUESSED convergence radius
> ~0.1. The descriptive jet-check fit (JET_CHECK_X_RESULT.md, b38c6c3; its reading UNRESOLVED by rule c-R) puts the
> nearest singularity near |β| ≈ 0.6, contradicting the guess. So the "~800–1500+ core-h" here and in §4 is **not a
> basis for any decision**. The route-3 projection is OPEN; if route 3 is ever opened, q(w) is measured at D0.

- **A coupling the scan sharpens: q is set by w** (INFERRED; one input is a GUESS).
  - The Taylor-model Krawczyk needs the residual of the degree-q centre X̄(s) below the BVP ball: r ≈ 1e−11 in u, and
    ≲ 2.3e−10 at the other nodes (D5d, KV lines).
  - The centre's truncation is ~|X^{(q+1)}|(w/2)^{q+1}/(q+1)!. MEASURED: X″ ≈ 1.46 per node (d5d_x2_float.out). The
    higher derivatives cannot be measured in float at dt = 3.8e−7.
  - With a GUESSED geometric growth X^{(k)}/k! ~ 0.73·10^{k−2} (convergence radius ~0.1):
    - affine (q = 1) holds only for w ≲ 2e−5;
    - w = 1e−3 needs q ≈ 3 (n = 5, ≈ 5.6 h/return, ≈ 50 core-h/pass, ×30 pieces ≈ 1500 core-h);
    - w = 1e−2 needs q ≈ 6 (n = 8, C(13, 5) = 1287 coefficients, ≈ 29 h/return, ≈ 260 core-h/pass, ×3 pieces ≈ 800
      core-h).
  - **Either way: PARTIAL at best under (3b), and BLOCKED if the guessed radius is smaller.** The radius is the single
    most valuable unknown.
  - **How to measure it.** Not with rigorous CAPD at n = 8: its isotropic jets would cost ~29 h/return even at a thin
    point. Instead, a NON-rigorous one-variable jet of X in β to order 6–8 at the Kerr end, by Float64 jet transport
    along β only. GUESS: days of development and minutes of compute. It decides q(w) before any route-3 build.

## 3. Route 2: complex β and Rouché (EXPLICIT_BETA_ROUTES_DRAFT, route 2 and Neon's card-2 corrections)
- **Logic:** t is holomorphic on the closed disc D(0, R), t(0) = 0, and |t − a₁β| < |a₁|R on |β| = R. Then β = 0 is the
  only zero.
- **Reach:** with |t − a₁β| ≈ |t″|R²/2, it needs R < 2|a₁|/|t″| ≈ 2·1.0e−3/(2–3.5)e−3 ≈ 0.6–1 (§0). This ignores
  higher terms and assumes holomorphy out to R. Both are unknown. If the GUESSED radius ~0.1 in §2 is right, holomorphy
  is the binding limit, not Rouché's margin.
- **The cover:** existence, uniqueness and analyticity of the BVP solution over a 2-D cover of the closed disc, not just
  the circle (Neon's correction).
  - With box enclosures, each complex ball is limited like a real piece. D3 needed a parametric centre even at 1e−8,
    and Z grows with the ball through wrapping. GUESS: balls ≲ 1e−8 for the BVP, so the interior cover is ~(R/1e−8)²
    ≈ 1e13 balls. **Infeasible.**
  - With Taylor models in complex β (Wiener-algebra style), it is route 3 in ℂ.
- **New pieces on top of route 3:**
  - a complex codegen of the MN field, with branch tracking for √(x² + y² − 1);
  - the holomorphy certificates;
  - a complex section crossing;
  - a holomorphic local-manifold lemma (parametrisation method), which needs a non-author read.
- **Timeline (GUESS):** route 3 plus 2–4 months.
- **Payoff:** possibly R ~ 0.1 or more, beyond 0.03. **Not recommended unless a β\* beyond 0.03 is wanted.**

## 4. Side by side

| | Option 0: points | Split, box C¹ | Route 3 (3b, q set by w) | Route 2, Rouché |
|---|---|---|---|---|
| Claim | chaos at 8 explicit β | interval [β₁, 0.03], gap below | interval (0, 0.03] | disc, maybe R > 0.03 |
| New maths | none | none (A11 cone lemma) | route-1 lemma, F2 read | route 3 + holomorphic lemma |
| Development | ~days (S2 code) | weeks | 1–2 months (GUESS) | 3–6 months (GUESS) |
| Compute | 12–16 core-h (INFERRED) | 2e4–1e6 core-h (INFERRED) | OPEN (the earlier ~800–1500 rested on a guessed radius now contradicted; see §2 note) | unknown; ≥ route 3 |
| Risk | low | infeasible | the per-pass cost and w_max are unmeasured | highest |

## 5. Recommendation (for Sumit, through the Bridge)
1. **Option 0 now, if a cheap, explicit, honest statement is wanted:** about 8 thin-point certificates, ~15 core-h,
   with S2's code and controls. It is weaker than an interval and says so.
2. **Route 3 only as two measured steps first.**
   - (i) The non-rigorous β-jet of X to order 6–8 (§2). It fixes the q(w) coupling, which is what most decides the
     projection.
   - (ii) If (i) leaves a projection under 1200 core-h: one D0 measurement, node 8 with the ball, at the q that (i)
     implies for the target w, with engine (3b) and Neon's fixes adopted (§2 table). It prices a pass.
   - Then stop-or-go against the BLOCKED line. No full build before that.
   - My honest outside view (GUESS) is that (i) will show route 3 at PARTIAL-to-BLOCKED on 1 core: hundreds to
     thousands of core-h, plus 1–2 months of development, to put a number on a β₀ that Step A already gives
     qualitatively.
3. **Do not pursue** the split structure with box enclosures (infeasible), or route 2 (unless the goal moves beyond
   0.03).

The draft ROUTE3_TM_PREREG_DRAFT.md stays as read by Neon (sha256 2e057f19…) until there is a ruling. The §2 changes
are listed here, not made there.

## Note added 2026-11-30 (after the jet check)
- **The jet check** (JET_CHECK_X_PREREG.md 57a8e5a; JET_CHECK_X_RESULT.md b38c6c3) is UNRESOLVED by its registered
  rule c-R. The Bridge accepted that as is: no third interval and no new fit, since either would be a post-hoc rescue.
- **Descriptive only:** the nearest singularity of X is near |β| ≈ 0.6.
- §2's projection and §4's route-3 compute cell are marked accordingly. Nothing else in this note changes.
