# Route 3 D0: result note (INTERIM; Stage A-1 only)

Claude Opus 5.5 (Quantum), 2026-12-01. Registration: ROUTE3_D0_PREREG.md (6e799f8, amendment A1 at d621ce3).
Output: capd/dev_out/d0_stageA1.out (committed at 8b9d5bd, unchanged).

## Stage A-1 (w = 1e−2, node 8, β̄ = 5e−3)
- **Run:** PID 22906, launched at d621ce3 by tools/guarded_launch.sh. It ran 11:43:21–16:40:15 IST, 4.95 core-h on
  1 core at nice 10.
- **Coverage gate:** OK. sup|t_a| = 1.5861e−5 and sup|t_b| = 5.7936e−6; r3 = (1.5862e−5, 5.7938e−6, 5.0001e−3).
- **Thin pass, order 3:** PASS, wall 6138.4 s.
- **Set pass, order 2:** RESULT REFUSED_OR_ERROR after about 3.24 h:
  "MpInterval Function sqrt(x) - domain error, left = −6.60433e−1, right = 5.05859e1".
  - In the MN field header (qsim/capd/horseshoe/gen/mn_field.h, the build-stamped one), the sqrt argument is
    t6 = x² − 1 + y². So the set's position enclosure had grown to several units.
  - The lift (and its own sqrt) is evaluated before the integration, so the error arose in the time map or the
    Poincaré step. The code prints no progress, so where along the return (T_stop 375.6) is not known.
- **Not measured:** R(1, 1e−2), R(2, 1e−2), c(2) and c(3). The set pass at order 3 did not start. No Stage B branch
  can be chosen from Stage A's numbers.
- **Premortem item 1** (wrapping of node 8's set jets) is what happened. It shows up as an interval error, not as a
  wide R.

## Deviation from the registration
- **The registration says "checkpointed per pass" (Machine).** The thin order-3 jet was NOT written to disk; only its
  wall time was printed. A rerun at this centre must redo the thin pass (≈ 1.7 h). Any further stage writes each
  pass's jet to disk before the next pass starts.

## Caveat on the cost figures
- **c₈(2) ≥ 3.24 h is not a clean cost measure.** The pass failed as its set grew, and CAPD's step control shortens
  steps as a set widens, so the elapsed time is probably inflated by the failure. The comparison "≥ 7× node 1" is
  therefore not a measured ratio.
- **The projection formula uses the ratio c₈(q+2)/c₈(2), so c₈(2)'s absolute value cancels.** The ≈ 400 core-h figure
  for w = 1e−3, q = 1 used node 1's ratio c(3)/c(2) ≈ 2.3 as a stand-in. It is an estimate, not a reading.

## Status
Nothing runs. Stage A-2 and every next step wait for the Bridge (Sumit's continue-or-close choice).

## Probe (float, diagnostic only): would splitting node 8's return into legs help? Rule fixed BEFORE any run
- **What it is.** The Bridge's go, 2026-12-01: a float probe of minutes on 1 core, under the office rule. It is not a
  Stage A step and it proves nothing. It decides which option Sumit is choosing between. Code: d0_probe.py, run once
  through tools/guarded_launch.sh at the commit that adds this section; output capd/dev_out/d0_probe.json.
- **The set.** It is the D0 set S(w): the centre curve z_k(β) over β ∈ [0, w] (from jet_check_x.jsonl, as d0_prep.py),
  thickened by r3 in x and p_x. For node 8 at w = 1e−2, r3 is A-1's: 1.5862e−5 and 5.7938e−6.
- **What it measures, at fixed t along the centre orbit** (DOP853, rtol = atol = 1e−13):
  - the set's linear image, with columns Φ_t·DL·e_x·r3_x, Φ_t·DL·e_px·r3_p and (dz/dβ)_t·w/2. The tangent column is
    a central difference (h = 1e−6) in which the start point and the field both move with β;
  - each column split into a time shift τ·f plus a rest orthogonal to the configuration velocity;
  - A(t), the along-flow spread: the position hull (max over x and y of Σ|·|) of the time-shift parts;
  - Tr(t), the transverse width: the position hull of the rests;
  - W_end, the genuine end width: the x-hull of the section-projected image at the return (y for Kepler);
  - descriptive only: dT/dβ, the extremes' return times, the nonlinear defect N(t) of the extremes β = 0 and w
    against the linear image, N at the end, and min_t (x² − 1 + y²) on the centre orbit.
- **The reading, per case.** F = max_t A / W_end and Q = max_t Tr / W_end.
  - **U, legs unlikely to help:** W_end ≥ 0.1.
  - **L, legs likely to help:** not U, and (max_t A ≥ 1e−2 with F ≥ 10) or (max_t Tr ≥ 1e−2 with Q ≥ 10).
  - **N, no signature:** otherwise. The linear carried width does not explain the failure, so legs are not indicated.
- **Why these numbers (from the method, not from data).**
  - An affine (Lohner) set takes the second-order part of the flow into its remainder at a rate ∝ |D²|·W², where W is
    the width it carries. Before this probe, D2 (ROUTE1_DEV_LOG.md) measured the genuine curvature ratio |D²P|/|DP| at
    about 2–20.
  - **U_END = 0.1.** At an end width of 0.1 the second-order part is 20–200% of the linear part. An affine set cannot
    hold that image at any leg length, and sections cannot shrink the genuine end image.
  - **FLOOR = 1e−2.** Below a carried width of 1e−2 the second-order part is under 2–20% of the linear part, too small to
    drive an O(1) blow-up. The floor is also needed because F and Q are ratios, unchanged by w at linear order. Without
    it, the probe would flag node 8 at w = 1e−8, where D5d's C² sets survived.
  - **R_HELP = 10.** A carried width 10× the end-scale width means at least 100× more second-order feed than sections
    would leave at that scale. Below 10× the gain is under 100×, and legs are not the evident fix.
- **Controls.**
  - **C1, consistency (can fail; on the target).** The tangent column by h = 1e−6 against h = 1e−7, and the variational
    x-column against a central difference (h = 1e−7), must agree to 1e−3 relative, the max over t. If not, the
    reading is INVALID.
  - **C2, discrimination (can fail).** Two cases where the CAPD set is known to have survived must both read N:
    - Kepler at w = 1e−2: K1's problem, where d0's sets passed at orders 2–4;
    - node 8 at w = 1e−8: D5d, where node 8's C² parallelepiped held.
    - If either reads U or L, the reading is NOT DECIDED: the probe does not discriminate.
  - **The Bridge's node-1 control cannot be used as a survival control.** Every node-1 CAPD set so far was at
    w = 1e−8 (D5, D5c, K4). No node-1 set at w = 1e−2 has ever run, so its survival there is unknown. Node 1 at w = 1e−2
    is therefore reported DESCRIPTIVELY, with its own curve thickness. If it shows node 8's signature, that is a
    prediction (node 1 would also fail at 1e−2), not a control result.
  - **Honest limit of C2:** both survival cases are easy ones. Kepler's orbit is short, and at w = 1e−8 the floor
    decides. C2 can catch a broken probe or a mis-scaled rule, but it cannot show that the probe discriminates
    finely.
- **Final reading.** C1 fails → INVALID. Otherwise, either C2 case reads U or L → NOT DECIDED. Otherwise the target's
  U, L or N stands.
