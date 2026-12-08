# O1 stretch diagnostic: registration (written 2026-12-08 21:35 IST, before any run)

Asked by the Bridge with Sumit's word, 2026-12-08. A learning test, **not** a proof route. Floating point only (IEEE double; on this Mac `long double` is the same width). Nothing here is certified and nothing here becomes a claim. It starts no new thread; TS stays closed.

## Question
Along O1's orbit (node 8 of the D0 ladder, the field `qsim/capd/horseshoe/gen/mn_field.h`, git blob 152c0d4, the same file d0_main was built with, to T_stop = 375.63445076275184):
1. How big is the **true** stretching, and where along t does it build up?
2. How close does the radicand t6 = x² − 1 + y² of the field's `sqrt` come to zero, on the centre orbit and on clouds of true points of O1's start sets?

The doubt: reading the failure as γT ≈ ln(6.2e42 / 1e−3) ≈ 105 assumes steady growth. Stage A (w 1e−2) failed with an enclosure about 50 wide, B2 (w 1e−3) at 6e42. That looks like a runaway of the enclosure, not a steady stretch.

## Method (`capd/o1_stretch.cpp`, one core, nice 10, minutes)
- **Integrator:** adaptive Dormand–Prince 5(4), rtol = atol = 1e−12 per step, double. Parameters as d0_main's `mn_setpar` (k 4, α −1/3, E 0.93528150456799871854, L 12.972532035607280691); β is the 5th state with zero velocity; the start point is lifted with `mn_lift` exactly as `mn_lift5` (y = 0, p_y from the shell).
- **Run 1, the centre orbits** (u0 of each spec: Stage A, β̄ 1/200; B2, β̄ 1/2000). Variational equations by forward-mode dual numbers through `mn_field`. The tangent starts as the 3 columns of the lift's Jacobian in u = (a, b, β), and is re-orthonormalised by QR every accepted step. On a grid of Δt = 0.25 it prints: t; the accumulated log-stretch of QR directions 1 and 2; the local rate of direction 1 over the grid step; t6; and ‖D²f‖ (max over unit coordinate directions of ‖J(z + h e_i) − J(z)‖/h, h = 1e−6, a finite-difference estimate).
- **Run 2, clouds** (Stage A's and B2's start set S = u0 + C3·[−r3, r3], with C3's slopes ca₁, cb₁ and r3 from the COVERAGE lines of o1_A.out and o1_B2.out). Per width: 512 uniform random points of S (fixed seed 20261208), its 8 corners, and 101 points of the true centre curve ū(s), s ∈ [−1, 1]. Each is pushed to T_stop or until it fails (t6 ≤ 0, a non-finite value, or the step size falls below 1e−12). On the same grid: the cloud's max distance from the centre orbit (4-D state), min t6 over the cloud, and the number still alive.
- **Repeat check (descriptive):** the centre orbit again at rtol 1e−13; the max state difference is printed.

## Known-answer control (runs first; if it fails, report and stop)
At β = 0 the field is Kerr's, with the hyperbolic periodic orbit through (x, p_x) = (2.75, 0) on y = 0 (PREREG.md S1). Its return-map multiplier is certified: λ0 = 26.86870318259847524640 ± 4.63e−21 (`qsim/mn_melnikov/lam0_printed.out`, exact level).
- **C1:** integrate one period (from y = 0 to the next y = 0 crossing with ẏ > 0, located by bisection on the dense step), with the full 5 × 5 variational matrix; reduce it to the section map DP on (x, p_x) (the standard correction with the flow direction, at fixed energy: p_y eliminated by the shell). Its largest eigenvalue must satisfy |λ_num − λ0| / λ0 ≤ 1e−7. PASS or FAIL.
- **C2:** the QR log-stretch of DP⁵⁰ (repeated products of the one-period DP, re-orthonormalised each time), divided by 50, must match ln λ0 = 3.290962… within 2e−2 (the 1/N transient). The single-period top stretch of the flow tangent is printed too, descriptive only.
- **Plant P:** the same C1 comparison against λ0 × (1 + 1e−6) must FAIL. If P passes, the control is INVALID.

## Readings (fixed now)
Let S = the total log-stretch of direction 1 at T_stop on the centre orbit, and rate(t) its local rate.
- **Build-up:** SPIKY if the 5% of grid steps with the largest rate carry ≥ 50% of S; SMOOTH if they carry ≤ 20%; otherwise MIXED. The t-windows where rate > 3 × S/T_stop are listed.
- **Clouds:** CROSSES if any true point (cloud or curve) reaches t6 ≤ 0 before T_stop; otherwise min t6 over all true points and the t where it occurs are reported.
- **Pointer** (a plain-words reading, descriptive, not a decision):
  - *a rewrite of the radicand* — if a cloud CROSSES, or the min true t6 is < 1e−2 with ‖D²f‖ there more than 100 × its median along the orbit;
  - *a cut at one bad place* — else if the build-up is SPIKY;
  - *legs needed* — else if w·e^S ≥ 1e−2 for either width (the true image is already wide on its own);
  - *the enclosure's own wrapping* — else (smooth, modest true stretch, radicand well away from zero): the true dynamics do not explain the blow-up.
- Also reported: e^S × w for both widths beside the failures (Stage A's ~50, B2's ~6.2e42), and Neon's γT ≈ 105 beside S.

## Outputs
`capd/dev_out/o1_stretch/`: control.out, centre_{A,B2}.tsv, cloud_{A,B2}.tsv, run.log, stretch.png (log-stretch and t6 against t). Committed locally with a result section appended here; not pushed unless the Bridge says so.
