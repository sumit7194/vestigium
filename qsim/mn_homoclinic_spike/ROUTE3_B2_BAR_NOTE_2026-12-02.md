# What B2 tolerates per node: a desk derivation (route 3, step (i) of the projection memo)

Written 2026-12-02 by Claude Opus 5.5 (Quantum), on the Bridge's GO for step (i). This is analysis only: no build, no
run. Every number comes from committed output, mostly D5d (capd/dev_out/d5c_ppd_kerr_1e-8.out: the certified half BVP
at the Kerr end, β ∈ [0, 1e−8]).

**Labels.**
- **CHECKED:** arithmetic on printed numbers, reproducible by hand.
- **INFERRED:** follows from printed numbers plus a stated assumption.
- **GUESS:** an order of magnitude with no data behind it.

## 1. The target
- B2 (ROUTE3_TM_PREREG_DRAFT §4) requires 0 ∉ [t′] on every piece. At the Kerr end, t′ = −1.0021e−3 (D5d TPRIME_TEL).
  So the radius of [t′] must stay below **1.00e−3**.
- The variation of t′ inside a piece is |t″|·w/2. It is negligible at w ≤ 1e−2 if |t″| ≈ |t′|/0.6. That figure is
  INFERRED from the jet-check fit's singularity at |β| ≈ 0.6, and t″ itself was never measured.

## 2. Where [t′]'s radius comes from (telescoped assembly, r1_dev.cpp)
- **The assembly:**

      t′ = Σ_k TTERM_k,  TTERM_k = ω(a_k, v_{k+1}) / v_px²,  with a_k = D′_k v_k and ω(a, b) = a_x b_px − a_px b_x.

- **The normaliser (CHECKED):**
  - v_px = −3.7232e11, so v_px² = 1.386e23;
  - v_x = 1.87;
  - v is almost exactly along p_x.
- **Only TTERM 7 and 8 have size (CHECKED):**
  - TTERM 7 = 0.10191 and TTERM 8 = −0.10317. Their sum, −1.26e−3, is a 100:1 cancellation.
  - TTERM 6 = 2.6e−4, and each earlier term is about 720× smaller than the next.
- **Invariance (CHECKED).** ω is unchanged by the area-preserving D_k (det D_k ∋ 1, D5d DET lines). So
  TTERM_k = ω(VTERM_k, v)/v_px² ≈ VTERM_k,x / v_px, where VTERM_k is a_k carried to the end.
  - Recomputed from the printed VTERM and V lines: k = 6, 7, 8 give 2.58026e−4, 0.1019057, −0.1031661.
  - These match the printed TTERMs to better than 1e−7 relative.
  - So, to first order, **only the component of each a_k transverse to the unstable direction moves t′**.
- **Cancellation factor** κ_k = |a_k||v|/|ω(a_k, v)|, in the end frame (CHECKED): κ_8 = 2.9, κ_7 = 1.2, κ_6 = 480.
  - The earlier terms are nearly parallel to v, so an isotropic relative error ε in a_k with k ≤ 6 would cost about
    0.12·ε each. That is not automatically harmless.
  - But D5d's own TTERM widths for k ≤ 6 sum to about 2.6e−5. Their errors lie along v. So in practice the radius is
    TTERM 7's and 8's.

## 3. The budget
- **The split.** I give half the 1.00e−3 radius each to TTERM 7 and TTERM 8, i.e. rad(TTERM_k) ≤ 5.0e−4. Any other
  split moves the numbers below by a factor ≤ 2.
- **Node 8 (CHECKED).** rad(TTERM 8) ≈ rad((D′_8 v_8)_x)/|v_px|. So
  **rad((D′_8 v_8)_x) ≤ 1.87e8**:
  - 4.9e−3 of |(D′_8 v_8)_x| = 3.84e10;
  - 1.7e−3 of |D′_8 v_8| = 1.11e11.
- **Node 7.** The same holds for (D_8 D′_7 v_7)_x: rad ≤ 1.87e8, which is 4.2e−3 of |VTERM 7| = 4.48e10 (CHECKED).
- **The chain vector v (INFERRED; first order).** A relative error δ in v transverse to itself enters TTERM 8 as about
  κ_8·δ·|TTERM 8| = 0.30δ. That needs δ ≤ 1.7e−3. The normaliser v_px² tolerates far more.

## 4. Into per-node Taylor-model remainders (the step that needs ‖v_8‖)
- **Entry-wise bound.** rad((D′_8 v_8)_x) ≤ R_{D′8}·‖v_8‖₁, where R_{D′8} is the remainder bound on D′_8's entries.
  So R_{D′8} ≤ 1.87e8/‖v_8‖₁.
- **‖v_8‖ is not printed. INFERRED range [1.4e10, 3.7e11]:**
  - lower end: node 8's half-step stretches like a full node (×26.9 per node, from the THIN p_x growth);
  - upper end: D_8 is O(1) and the 26.9⁸ ≈ 2.7e11 growth comes from nodes 0–7.
- This gives:
  - **R_{D′8} ≲ 5e−4 to 1.3e−2** (absolute, per entry; INFERRED). The implied |D′_8| is 0.3 to 8.
  - **R_{D8}** (D_8 entries, through v = D_8 v_8): ≲ 1.7e−3·|v|/‖v_8‖ = **1.7e−3 to 4.5e−2** (INFERRED).
- **The node-8 ball.** The BVP ball enters D′_8 through ∂_z D′_8, which involves D³P_8: r_8 ≲ R_{D′8}/|∂_z D′_8|.
  - |D²P_8| ≈ 1e2, INFERRED: D5d's DFORM n8 mean-value widths (≤ 1.2e−6) divided by the node set's z-extent
    (≈ |z′_8|·1e−8 ≈ 1.2e−8).
  - |D³P_8| is a **GUESS**, 1e2 to 1e4.
  - So **r_8 ≲ 5e−8 to 1.3e−4**. Even at the pessimistic end this is about 200× the inherited 2.3e−10.
  - Through the Krawczyk (r ≈ 2|A R_Φ|, with |A| near node 8 a GUESS of O(1) to O(30)), node 8's VALUE remainder
    R_Φ ≲ **1e−9 to 7e−5**.
- **Early nodes keep a hard limit, from the lemma.**
  - A value remainder at node k reaches u suppressed by about 26.9⁻ᵏ (INFERRED; A's u-row is not printed), and
    Y_u must stay under about 3.5e−11 (D5d BALL line).
  - So node 1 needs R ≲ 9e−10, node 2 ≲ 2.5e−8, and node 3 ≲ 7e−7. These are short returns.
  - Node 8 is effectively unconstrained by u (26.9⁻⁸ ≈ 3.6e−12).

## 5. What this changes
- **D0's bar was the wrong object as well as the wrong size.**
  - D0 measured the remainder of node 8's map VALUES against 1e−10.
  - B2 binds mainly on the DERIVATIVE Taylor models: D′_8 to about 5e−4 to 1.3e−2 and D_8 to about 1.7e−3 to
    4.5e−2 (absolute, per entry), i.e. D′_8 v_8 to 1.7e−3 relative.
  - Node 8's values matter only through the ball: R_Φ ≲ 1e−9 to 7e−5. That is at least 10×, and plausibly 10³ to 10⁵×,
    looser than 1e−10.
- **For option 1 (Pped2 Cⁿ sets in D0's ladder), if Sumit approves it:**
  - the readings should be the remainders of the order-1 and order-2 jets (D_8 and D′_8, as Taylor models in s) against
    §4's bars;
  - the value remainder should be read against the ball bar.
  - Both must be registered before any run.
- **The widest gap is ‖v_8‖ (a factor of 26 in R_{D′8}).** One printed line in any future node-8 pass, |v_8| from the
  thin chain, closes it.

## 6. Sanity check (stated so it could fail; evaluated on D5d)
- **The claim:** §2–§3's first-order decomposition reproduces D5d's own TTERM 8 radius from the printed VTERM 8 and V
  widths:

      rad(TTERM 8) ≈ [rad(a_x)|v_px| + rad(a_px)|v_x| + |a_x| rad(v_px) + |a_px| rad(v_x)] / v_px²

  with a = VTERM 8 = (3.84e10 ± 5.25e10, 1.04e11 ± 1.54e10) and v = (1.87 ± 7.2e4, −3.72e11 ± 5.0e4).
- **It would fail** if TTERM 8's width came mainly from somewhere else, for example from the v_px² normaliser, the
  h_u interval or the lemma term. A mismatch of more than 2× would mean §3's budget points at the wrong quantity.
- **Result:** predicted rad 0.1410, against D5d's printed 0.1415 (width 0.283). They agree to 0.4%. **PASS.**
- **The Bridge's suggested comparison:**
  - At D5d's certified β-piece, rad((D′_8 v_8)_x) = 5.25e10, which is 281× the 1.87e8 budget.
  - So §3 predicts 0 ∈ [t′] at D5d. D5d printed "0 IN [t′]": consistent.
  - This one is weaker, because a too-loose budget would also pass it.

## 7. Not claimed
- No chaos claim, no route-3 projection, and no change to any registered reading.
- §4's bars rest on the INFERRED ‖v_8‖ range and the GUESSED |D³P_8| and |A|. Before any of them is used as a gate,
  each must be measured, or bounded in a registered pass.
