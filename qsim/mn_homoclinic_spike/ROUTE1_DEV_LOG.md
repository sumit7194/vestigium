# Route-1 pilot: development log (development only; NO compute claims; no certifying runs)

## D1 (2026-11-28): β carried as a state variable, and the C² jet checked against floating point
- **Code:** capd/r1_dev.cpp, guard-built (GUARD OK).
  - The field is gen/mn_field.h with c[2] fed from state component 4. β′ = par[4] = exact 0.
  - Map: MpIMap(mn_vf5, 5, 5, 5). C² via MpIC2OdeSolver, MpIC2TimeMap and MpC2Rect2Set. Order 20, MPFR-128, step
    tolerance 1e−24.
- **Test:**
  - a thin point (x, y, p_x, p_y) = (2.76, 0, 0.01, p_y lifted at β = 0.01), with β = 1/100;
  - time map over T = 1; 29 s on one core.
- **Comparison:** float DOP853 finite differences (rtol 1e−13), with the initial state held fixed.

| quantity | CAPD (mid) | float FD |
|---|---|---|
| ∂_β x(T) | −1.21768156e−3 | −1.21768e−3 |
| ∂_β p_x(T) | −9.42264999e−2 | −9.42265e−2 |
| ∂²x/∂x₀∂β | 2.00187854e−3 | 2.00188e−3 |
| ∂²p_x/∂x₀∂β | 1.87953867e−1 | 1.879541e−1 |
| CAPD H(i, β, β), x | −1.47490e−5 | FD ∂²x/∂β² = −2.94968e−5 |
| CAPD H(i, β, β), p_x | −3.38128e−3 | FD ∂²p_x/∂β² = −6.76257e−3 |

- **Convention (IMPORTANT for the lemma's second partials):** CAPD's C² Hessian set(i, j, c) holds the second-order
  Taylor coefficients.
  - For j ≠ c it is the FULL mixed derivative ∂²f_i/∂x_j∂x_c.
  - For j = c it is ½ ∂²f_i/∂x_j².
  - So F_uu = 2·H(·, u, u), F_ss = 2·H(·, s, s), F_ββ = 2·H(·, β, β), while F_us = H(·, u, s) and F_uβ = H(·, u, β).
- The enclosure widths at a thin point over T = 1 are ~1e−22 to 1e−25.

## D2 (2026-11-28): the C² section return in reduced coordinates (x, p_x, β), with the β-dependent lift
- **Code:** capd/r1_dev.cpp, mode `ret`, guard-built (GUARD OK).
  - The lift L(x, p_x, β) = (x, 0, p_x, p_y, β) on H = −½ is its own CAPD C² map: p_y comes from the header's mn_lift,
    with β as a variable.
  - Then the flow runs to T_stop, with y(T_stop) < 0 certified.
  - Then the CAPD C² Poincaré map (MinusPlus) and computeDP give the Taylor coefficients.
  - The chain rule then gives d²(P∘L) = d²P(DL, DL) + DP·d²L, converting coefficients to true derivatives (diagonal ×2).
- **Test:** u = (2.76, 0.01, β = 0.01), T_stop = 106, at DEV settings (order 15, tolerance 1e−14, MPFR-128).
  **610 s on one core.**
- **Against float finite differences** (DOP853, rtol 1e−13; h = 1e−5 for D, H = 1e−3 for D²):
  - P agrees to 1e−8 and D to 1e−7.
  - All 12 second derivatives agree within the FD's own truncation error (~1e−4 relative). For example:
    - d²x/dx² 13.92750 (FD 13.92747);
    - d²p_x/dβ² −313.277 (FD −313.290);
    - d²p_x/dx dβ 303.592 (FD 303.650).
  - **So the lift's β-dependence and both Hessian conventions (Map and PoincareMap) are composed correctly.**
- **COST FINDING (premortem (c)):**
  - At the production settings (order 20, tolerance 1e−24), D1's C², 5-variable jet cost 29 s per flow-time unit, about
    10× S2's C¹, 4-variable passes.
  - That gives ≈ 52 min per near-fixed-point return, and ≈ 9 core-h for one 9-return C² chain at a single point.
  - At dev settings: ≈ 10 min per return, ≈ 1.7 core-h per chain.
  - The 12 core-h pilot cap therefore cannot hold the production settings for more than ~1 pass. The settings must be
    fixed by an amendment before any pass.
  - Widths at dev settings, at a thin point: relative D-width ~5e−9, relative D²-width ~5e−7, per return. That is far
    below the 1% bar on [t′].

## D3 (2026-11-28): the fixed point uniformly over a β-interval (parametric Krawczyk), and c′(β)
- **Code:** capd/r1_dev.cpp, mode `fpw`, guard-built.
  - G(z, β) = P(L(z, β)) − z, with z = (x, p_x).
  - C¹ passes over lifted boxes: the mean-value lift enclosure, with D(P∘L) = DP·DL(U).
  - Dev settings (order 15, tolerance 1e−14).
- **First attempt: FAIL (Kerr end, β ∈ [0, 1e−8], r = 3e−8).**
  - Y = 2.3e−7 > r.
  - The cause: G(z̄, B) evaluated over the whole β-box varies by ∂_βG·w ≈ 1.4e−7, and A·G loses the correlation with
    the moving fixed point (c′ ≈ 1.16). This is the β-wrapping blocker on a small scale.
- **Fix: a parametric centre** ẑ(β) = z̄ + c̃(β − β̄), with c̃ the float c′ = (1.15924840, 0).
  - Y = |A G(z̄, β̄)| + |A D_τG|·w/2, where D_τG = D_zG c̃ + ∂_βG − c̃ is evaluated over (z̄ + [−R, R]²) × B,
    with R = r + |c̃|w/2.
  - **Result: CERTIFIED.**
    - Y = 2.59e−10, Z = 0.0263, margin −2.90e−8.
    - For every β ∈ [0, 1e−8] there is a unique fixed point in ẑ(β) + [−3e−8, 3e−8]².
    - 253 s on one core.
  - c′ ∈ x: 1.1608 ± 0.064; p_x: (−0.3 ± 97)e−3. It contains the float FD value (1.15925, ~0).
- **Width structure (a development observation, NOT a pilot result):**
  - Over the 3.6e−8 derivative box, DP's enclosure has relative width ≈ 1e−3: DPz width 1.3e−2 on 13.45. That is
    ≈ 3e4 × the set size.
  - The genuine curvature ratio |D²P|/|DP| from D2 is only ≈ 2–20. So ≈ 99.9% of the width is box wrapping in the C¹
    variational evaluation over the hull box, not real variation.
  - A naive extrapolation to a 1e−4 set gives O(1) relative derivative widths.
  - **Remedy to develop (D3b; registered remedy R-b):** mean-value forms. DP(set) ⊂ DP(centre, thin C², tight) +
    [D²P(set)]·Δ.
    - The D² enclosure over the set is itself wrapped, but it multiplies Δ.
    - Which form is tighter at w = 1e−6 and 1e−4 is exactly what the pilot measures. Both are built before any pass.

## D3b (2026-11-29): the mean-value derivative form, and the intersection rule
- **Code:** capd/r1_dev.cpp, guard-built (GUARD OK).
  - New `ret2()`: one C² return of a lifted box U.
    - It gives P(U), the plain D(P∘L)(U), and the TRUE second derivatives D²(P∘L)(U), by
      d²(P∘L)(U) = d²P(DL(U), DL(U)) + DP·d²L(U). The lift is now a C² map (order 2).
    - The diagonal ×2 convention is as in D1 and D2.
  - Mode `fpw` takes a 12th argument, `form`:
    - `plain`: D3's C¹ box enclosure, unchanged.
    - `mv`: the mean-value form D(ū) + Σ_c D²(U)_c·(U_c − ū_c), where D(ū) is the thin C¹ pass at the centre.
    - `both`: the INTERSECTION of the C² pass's plain D(U) and the mean-value form. An empty intersection throws, as a
      bug.
  - Each entry prints both widths and the one used (`DFORM` lines), plus D²(U) (`D2BOX` lines).
- **Test:** the Kerr end, β ∈ [0, 1e−8], r = 3e−8, and the same parametric centre as D3. Dev settings (order 15,
  tolerance 1e−14, MPFR-128). The outputs are in capd/dev_out/.
  - **Regression:** `plain` reproduces D3 exactly (Y 2.593991679e−10, Z 0.026317, same c′). 315 s.
  - **`both`:** CERTIFIED, with **Y 2.25e−11 (was 2.59e−10) and Z 2.24e−5 (was 0.026)**. 1026 s, i.e. **3.3× the plain
    form**: the thin C¹ pass plus one C² box pass.
  - **The derivative-entry widths, plain → mean-value:**

    | entry | plain | mean-value |
    |---|---|---|
    | D_x x | 1.51e−2 | 3.36e−6 |
    | D_px x | 9.1e−3 | 3.9e−6 |
    | D_β x | 2.56e−2 | 3.9e−6 |
    | D_x px | 4.57e−2 | 4.5e−5 |
    | D_px px | 2.83e−2 | 3.6e−5 |
    | D_β px | 8.10e−2 | 5.1e−5 |

    That is about 4500× tighter for x and about 1000× for p_x. In every entry the intersection equals the mean-value
    form.
  - **c′:** x 1.1592484 ± 4.9e−5 (was ± 0.064); p_x (0.0 ± 2.8e−5). It contains the float value (1.15924840, ~0).
- **Width structure (a development observation, NOT a pilot result):**
  - The mean-value width is now about the GENUINE first-order variation of D over the box, |D²|·Δ. For D_x x:
    14.3·7.2e−8 + 27.3·7.2e−8 + 18.2·1e−8 ≈ 3.2e−6, against 3.36e−6 measured. So at this size the wrapping that
    dominated D3 is gone.
  - The D² box enclosures themselves are still wrapped: relative widths ≈ 5–14% (for example d²x/dx² 14.27 ± 0.99).
    In the mean-value form they only multiply Δ.
  - The expectation for larger sets: the mean-value relative width grows like (|D²|/|D|)·size, about 2–20 × size,
    plus D²-wrapping growth. That is untested beyond w = 1e−8; it is what the pilot's ladder measures.
- Feeds amendment A3 (the enclosure method fixed before any pass).

## D4 (2026-11-29): the lemma hypotheses (K1)–(K4) and the bounds H_β, H_uu, H_uβ
- **Code:** capd/r1_dev.cpp, mode `lem`, guard-built (GUARD OK).
  - Z in w-coordinates is {w_β + Tz : z ∈ [−δ, δ]², β ∈ B}, enclosed by the box ẑ(B) + [−r − |T|δ, r + |T|δ]² × B.
  - One run makes a thin C¹ centre pass and one C² pass over that box, and applies A3's intersection rule to every
    set derivative.
  - From these it:
    - re-certifies w_β, using the derivative over the larger box, which is valid because it is only wider;
    - encloses c′;
    - forms F_z = T⁻¹DP_wT, F_β = T⁻¹(∂_βP + (DP_w − I)c′), F_zz = T⁻¹D²P_ww(T·, T·) and
      F_zβ = T⁻¹(D²P_wβ + D²P_ww[c′])T;
    - checks (K1)–(K4) with L := 2c/(1 − d);
    - computes Q and H as in ROUTE1_LEMMA_DRAFT §3. Every value is an upper bound.
  - Frame: S2's T (Kerr eigenvectors), with δ = 1e−9 as in S2.
- **Test:** the Kerr end, β ∈ [0, 1e−8], r = 3e−8, and D3's parametric centre. Dev settings. 1113 s on 1 core
  (20 min). Output: capd/dev_out/d4_lem_kerr_1e-8.out.
  - **RESULT lem OK.** The fixed point is CERTIFIED (Y 2.2e−11, Z 2.2e−5), and c′_x = 1.1592484 ± 4.7e−5.
  - a = 26.8687, b = c = 1.97e−5, d = 0.03724, so L = 4.09e−5, μ = 26.869, ν = 0.519 and κ = 0.0372. K1, K2, K3 and K4
    all hold.
  - δ* = 3.7218e−11. S2's Kerr cone run gave 3.7207e−11, which is consistent.
  - **H_β ≤ 1.50e−3, H_uu ≤ 0.501, H_uβ ≤ 0.713.**
- **Width structure (development observations, NOT pilot results):**
  - **b and c are wrapping.** Their true size is about 5e−8 (F_z u_s and s_u at the midpoint). The 3.9e−5 width of
    every F_z entry comes from the intersected DP widths, about 4e−5, carried through T. This is harmless: it only sets
    L.
  - **H_β is wrapping-dominated, about 1e5 ×.** F_β's width is 2.9e−3, while its true size over Z is about
    |F_zβ|·δ ≈ 2e−8.
    - The cause is a cancellation: ∂_βP and (I − DP)c′ cancel exactly at z = 0, but the interval sum carries
      |DP − I|·width(c′) ≈ 26 × 1e−4.
    - **A rigorous identity-based alternative (NOT used; it would need an amendment).** F(0, β) = 0 for every β, so
      F_β(0, β) = 0, and F_β(z, β) = ∫₀¹ F_zβ(tz, β) z dt. Hence |F^i_β| ≤ Σ_j ‖F^i_{z_jβ}‖·δ ≈ 20 × 1e−9.
    - A3(b) fixes the enclosure forms, so this third form is NOT applied. It is proposed to the Bridge as a candidate
      amendment.
    - Its effect is small anyway. H_β and F_β enter Q_uβ through H_β‖F^s_us‖ (≈ 5.8e−3) and H_uu·G_β·(A + bL)
      (≈ 0.5 × 1.45e−3 × 26.9 ≈ 1.95e−2): about 0.025 out of 19.1, i.e. 0.13%. At the BVP
      start point, h_β(s, β) is bounded more tightly by H_uβ|s|, since h_β(0, β) = 0 (for D5).
  - **The second-derivative enclosures are the plain C² ones (A3(b)).** F_zz has width 6.95 on every entry, and F_zβ
    has width 18.7. F^s_uβ = 9.75 ± 9.35 dominates Q_uβ (19.1). That is the D² box wrapping disclosed in A3(a), now
    seen in the frame.
  - Q_uu (361) is dominated by the genuine |F^s_uu| ≈ 358.

## D4-A4 (2026-11-29): the lemma rerun with A4's identity-based F_β
- Code: mode `lem`, now with A4. Same inputs as D4. 1113 s on 1 core. Output: capd/dev_out/d4a4_lem_kerr_1e-8.out.
- **A4 check:** the enclosure of F(0, β) over B is (5e−16 ± 1.1e−6, −2e−17 ± 1.1e−6). It CONTAINS 0, so the identity
  is supported.
- **F_β widths:**

  | component | plain | mean-value | identity | used (intersection) |
  |---|---|---|---|---|
  | u | 0.121 | 2.89e−3 | 6.37e−8 | 6.37e−8 |
  | s | 0.121 | 2.89e−3 | 5.69e−8 | 5.69e−8 |

- **H_β ≤ 2.96e−8 (was 1.50e−3).** H_uu ≤ 0.501 is unchanged. H_uβ ≤ 0.7121 (was 0.7130).
- RESULT lem OK; everything else matches D4.
- **D5 code** (mode `bvp`) is in the same commit, guard-built but NOT yet run. It is described in the D5 entry once its
  smoke test is in.

## D5 (2026-11-29): the β-uniform half BVP, s′, and [t′] (smoke test, Kerr end, w = 1e−8)
- **Code:** capd/r1_dev.cpp, mode `bvp spec`, guard-built.
  - **Stage 0:** the parametric fixed point in FRAME coordinates, with componentwise radii, checked to lie inside
    lem's ball.
  - **Stage 1:** thin C¹ passes at the centres.
  - **Stage 2:** C² node sets over the ball × B, using the A3 forms.
  - **The half BVP:** a componentwise parametric Krawczyk (S2's equations).
  - **X′** by a weighted-norm bound.
  - **v and v′** by two thin chains, then [t′] = (v_x′v_px − v_xv_px′)/v_px².
  - The spec comes from d5_spec.py (S2's Kerr X(0); X′ from d5_float.py at h = 1e−5; the D4-A4 bounds rounded
    outward). Outputs are in capd/dev_out/d5_*.
- **Attempt 1:** FAIL at the reach check, as designed: r_u 4.9e−10 against δ* 3.7e−11. 51 min.
  - The cause was a code wrapping bug. The start offset T(±r_u, ±r_s) was boxed before DP was applied, so r_s was
    amplified by |DP| ≈ 25 instead of contracted by 0.037.
  - Fixed: (DP·T) is applied to the frame interval, here and in the u-column, and v and v′ use thin chains.
    The radius factor went from 4× to 2×; A5 fixes it.
- **Attempt 2:** 4 h 05 min on 1 core (13816 s), against the 3.5 h estimate.
  - **Stage 0 CERTIFIED.** r_u = 4.36e−12 (Y_u 1.09e−12), r_s = 1.17e−10, c′_x = 1.15924839 ± 8e−6.
  - **Reach** = |ū| + |u′|w/2 + r_u = 1.35e−11, against δ* = 3.72e−11. The margin is 64%.
  - **The half-BVP Krawczyk is CERTIFIED** in every one of the 17 components (for example Y_u 5.67e−12 < r_u
    1.12e−11). The weighted ‖I − A DF‖ is 1.5e−5.
  - **Node derivative widths (A3):** the mean-value form is 1e3–1e4× tighter than the plain one at every node. The
    intersection equals the mean-value form, with widths 4e−7 to 9e−6.
  - **u′** = −2.1e−11 ± 9.7e−6. The weighted-norm X′ bound is loose: weights equal to the Krawczyk radii mismatch the
    sizes of e, which a componentwise bound would fix. Its effect on [t′] is small.
  - **v** = (1.89 ± 2.7e5, −3.7232e11 ± 4e5). S2's Kerr production run gave (±2.2e4, −3.7232e11).
  - **v′** = (3.72e8 ± 2.3e11, 4.55e11 ± 2.7e11).
  - **[t′] = −9.9957e−4 ± 0.62: rel_width ≈ 1250, and 0 ∈ [t′].** At A1's 1% bar that is UNINFORMATIVE.
  - The midpoint agrees with Step A's certified t′(0) = −1.00307e−3 to 0.35%. That is consistent physics, and a cross
    check of the assembly at the midpoint.
- **Diagnosis (a development finding, partly inferred; NOT a pilot result):**
  - [t′]'s width is v_x′'s. Because v is nearly along p_x (t ≈ 0 at Kerr), v_x′ ≈ 3.7e8 is a small residue of chain
    terms that are each about |Dp_k|·|v|/27 ~ 1e11. Here Dp_k = D²P[x_k′] + D²P_β.
  - The plain C² box enclosures of D² (A3(b): there is no mean-value form for D²) carry percent-level wrapping. That
    is enough to make v_x′ about 1e3× too wide. Reaching the 1% bar needs D² over the node sets to about 1e−5
    relative.
  - This is inferred from the term magnitudes. The per-term widths were not printed, so the next run should print
    them.
- **Harness deviation from the registered design (found here, disclosed):** ROUTE1_PILOT_PREREG "What is computed"
  registers β-AFFINE PARALLELEPIPED node sets, {z̄_i + z_i′(β − β̄) + ball} × {β}, "not a box in (z, β)".
  - r1_dev's node sets (D3–D5) are box hulls, whose β-drift ~1.16 × w/2 ≈ 6e−9 dominates the ball (≤ 2.3e−10).
  - So these widths measure the box form, not the registered one.
  - **Next (D5c):** implement the registered parallelepiped initial sets, as CAPD doubletons whose C matrix carries
    the β column through the lift. Print the per-term v′ widths, and use a componentwise X′ bound. Then re-measure.
  - A C³ mean-value form for D² (CAPD Cn jets) is a further option. It is a new enclosure form, so it would need an
    amendment before any pass.

## D5c pilot (2026-11-29): D and D² widths over one node set, as a box versus the registered parallelepiped
- **Code:** capd/r1_dev.cpp, `ret2p` and mode `d2cmp`, guard-built.
  - The parallelepiped {ū + C₃r̃}, with C₃ = [[1, 0, z′_x], [0, 1, z′_p], [0, 0, 1]], is lifted as a CAPD C²
    doubleton: c + B r̃ + rem, with B = mid(DL(ū)C₃) and rem = (DL(U)C₃ − B)r̃ by the mean value theorem.
- **Run:** node 1 of D5 (T_stop 105.616, the same radii and β ∈ [0, 1e−8]), at dev settings, 28 min on 1 core.
  Output: capd/dev_out/d5c_d2cmp_node1.out.
- **Result:**
  - **D² relative widths: box 2.7e−3 to 4.3e−2; parallelepiped 5.1e−4 to 1.1e−2. The ratio is 0.19–0.30** (the max
    ratio is 0.26).
  - **D:** 3.5–6× tighter.
  - The hull extents are identical (x 1.2e−8, p_x 4.6e−10), so the gain is purely from the representation.
- **The implied [t′]** (D5's rel_width 1250, scaled by the D² ratio, if every node improved alike): **≈ 240–330**,
  against A1's 1% bar. A naive D² scaling cannot reach it.
- **The non-D² floor of [t′]'s width** (inferred from D5's numbers and S2's |M s̃|_x ≈ 2.17e6). The bar allows a
  t′ width of 1e−5:
  - the h_uβ term, 2|M s̃|_x·H_uβ ≈ 3.1e6 in v_x′, gives 8.3e−6, i.e. **83% of the bar**. With no wrapping at all
    (F^s_uβ = 9.75 genuine, so H_uβ ≥ 0.363), it would still be ≥ 42%;
  - the v_x width (5.3e5) × v_px′/v_px² gives 1.75e−6, i.e. 17.5%;
  - the thin dev-setting D² widths (≈ 7e−7 relative) give ≈ 17% (rough).
  - So the 1% bar needs a ~1e5× gain on the D² term AND a tighter H_uβ.
- **A rough C³ estimate (to be measured, not assumed).** A mean-value D² (thin C² at the centre + D³(set)·Δ) might
  reach about 1e−6 relative. That would put the D² part of [t′] at about 3% relative, plus the ~1% floor.
  - **This is NOT under 1%, but it is far under the rel_width < 2 that 0 ∉ [t′] needs.** The 1% bar is the pilot's
    informativeness arbiter for the scaling projection; it is not the proof's requirement.

## D5c C³ pilot (2026-11-29): the mean-value D² over one node set (CAPD Cn jets)
- **Code:** capd/r1_dev.cpp, `ret3p`, `jd` and mode `c3cmp`, guard-built. D² over the registered parallelepiped is
  computed as thin C² at the centre plus D³(set)·Δ, from CAPD C³ jets (Faà di Bruno at order 3); it is intersected with
  the plain C³-pass D² (A3(b)).
- **Run:** node 1 of D5, dev settings, 65 min on 1 core (the C² `d2cmp` run took 28 min, so 2.3× per node). Output:
  capd/dev_out/d5c_c3cmp_node1.out.
- **Result:** the D² max relative width is **1.4e−6 mean-value** against 4.9e−2 plain (C³ pass) and 1.1e−2 for the C²
  parallelepiped. That is about **8000× tighter** than the C² parallelepiped. The mean-value width sits on the thin
  centre's own width (1.0e−6 at dev settings), so the dev settings are now its floor.
- A C³ D² is a new enclosure form, so it needs an amendment before any pass.

## D5c lem over the parallelepiped (2026-11-29)
- `lem` with the 17th argument `ppd`. Output: capd/dev_out/d5c_lem_ppd_kerr_1e-8.out.
- lem OK. The frame fixed point is CERTIFIED. L = 3.43e−5, δ* = 3.72e−11, H_β = 2.65e−8, H_uu = 0.500,
  **H_uβ = 0.658** (0.713 with boxes).

## D5d (2026-11-30): the β-uniform half BVP over the registered parallelepipeds, both [t′] assemblies
- **Run:** `r1_dev bvp dev_out/d5c_ppd_kerr_1e-8.spec` (`sets ppd`), at the Kerr end, β ∈ [0, 1e−8], dev settings.
  2 h 59 min on 1 core (10,671 core-s). Output: capd/dev_out/d5c_ppd_kerr_1e-8.out.
- **The checks all pass:**
  - the frame fixed point is CERTIFIED, inside lem's ball;
  - the BVP Krawczyk is CERTIFIED, with weighted ‖I − A DF‖ = 1.3e−6;
  - the reach is 1.35e−11 against δ* = 3.72e−11 (the margin is 64% of δ*);
  - det(D_k) contains 1 at all 9 nodes (the symplectic check behind the telescoped assembly).
- **[t′], telescoped:** −1.0021e−3, width **0.295, rel_width 295**, so 0 ∈ [t′]. The old assembly gives width 0.371,
  rel_width 370. The midpoint agrees with Step A's certified −1.00307e−3 to 0.1%.
  - The parallelepiped brings the old assembly from 1250 (D5, boxes) down to 370, a factor of 3.4. Telescoping gains a
    further 1.26×.
- **Where the width sits:** TTERM 8 (the last half-step) has width 0.283, which is 96% of the total. TTERM 7 has width
  0.012. Each earlier term has a relative width of about 0.09, and the cancellation in ω amplifies the relative width
  of D′_k by about 30×.
- **Two floors.**
  1. **D² over the node sets.** The C² parallelepiped D² reaches 1.1e−2 relative. The C³ pilot gives 1.4e−6.
  2. **The X′ enclosure.** The ZPRIME widths are 6.6e−5 (x) and 7.9e−5 (p_x), against |z′_x| ≈ 1.16.
     - Float X″(0) from d5_x2.py (output capd/dev_out/d5d_x2_float.out; three h agree on the x components) is
       z″_x ≈ −1.46 at every node and z″_p ≤ 0.47.
     - So the genuine variation of z′ over w = 1e−8 is about 1.5e−8. **The enclosure is about 4000× wider than the
       genuine variation.** This is the dependency loss in −DF⁻¹F_β over the set, not the dynamics.
     - A mean-value X′ (thin X′(β̄) + X″(set)·w/2, needing only C² over the sets) would remove it. That is a new
       enclosure form, so it needs an amendment.
- **Inferred, not measured:**
  - **C³ D² alone** (X′ kept as now) shrinks the D′ widths by about 5–25×. At node 1 the D′ width goes from 1.10 to
    0.20, and the z′ widths then dominate. That gives [t′] rel_width ≈ 12–60, so 0 stays in [t′].
  - **C³ D² plus a mean-value X′** leaves the thin-centre floor, about 1e−6 relative on D′. Through the ×30
    cancellation and TTERM 8's further ×30, that gives **[t′] rel_width of order 1e−3 to 1e−2, around the 1% bar
    (0.01), on an unknown side.**
  - The genuine t″ has not been measured. It is a possible third floor.
- **Growth with w:** both mean-value widths are linear in w. So 1e−6 would be about 100× worse (rel 0.1–1) and 1e−4
  about 10⁴× worse (uninformative). The reach at 1e−4 has not been checked.
- **Cost (estimates, not limits):** a C³ pass is about 2.3 × 3 h ≈ 7 h on 1 core. An explicit β₀ needs β₀/w passes.
