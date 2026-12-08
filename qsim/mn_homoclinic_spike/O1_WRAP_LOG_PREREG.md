# O1 wrap log: registration (written 2026-12-08, before any run)

Asked by the Bridge with Sumit's word, 2026-12-08, after the stretch diagnostic (O1_STRETCH_DIAG_PREREG.md, 4c46bc3). A learning test with rigorous (MPFR interval) sets. **Not** a proof route: nothing here becomes a claim. TS stays closed.

**Setup correspondence:** O1's own conditions: the field d0_main was built with (`qsim/capd/horseshoe/gen/mn_field.h`, blob 152c0d4), d0_main's parameters, lift and start-set construction (u0, C3, r3 and the lift remainder, copied from `phiJet`), torder 15, tol 1e−14, MPFR 128 bits, T_stop 375.63445076275184, O1's Stage A spec (w 1e−2) and B2 spec (w 1e−3). Only the set type and the logging differ from O1.

## Question
Along O1's node-8 orbit:
1. At which t does the enclosure first become much wider than the true cloud (4c46bc3: max spread about 3w)?
2. Which part grows first: the seed part (C·r0, the image of the initial box), the dirt part (B·r), or, in the Cⁿ run, the jets?
3. How does the step control react?

## Runs (`capd/wrap_main.cpp`, a new program; d0_main is not changed), cheapest first, every step logged until failure or T_stop
1. **C0** `MpC0Pped2Set` (position only), at w 1e−2 (Stage A spec) and w 1e−3 (B2 spec).
2. **C1** `MpC1Pped2Set` (position plus first derivative), at w 1e−2.
3. **Cⁿ** only if runs 1 and 2 do not reproduce the failure: O1's `MpCnPped2Set` at w 1e−2, at order 2 first (the Bridge allows 2 or 3), with a projected time sent to the Bridge before launch if it is over 3 h.

"Reproduces the failure" means the run errors before T_stop, or its WRAP passes 1e6.

## Per-step log (one WRAPLOG line per accepted step, flushed)
- step, t, h;
- the centre mid(x) (x, y, p_x, p_y);
- per coordinate: the hull width of the set; the seed width Σⱼ|mid C|ᵢⱼ·2r0ⱼ; the dirt width wid((B·r)ᵢ); the max |rᵢ| of the r box;
- singular values (max, min) and condition number of mid(C) on the three live columns (r0 is zero in the other two), and of mid(B) (5 × 5), in double from the midpoints (descriptive);
- the step's Taylor remainder: max width of the set's `rem` (CAPD's DoubletonData, the remainder of the one-step map at the centre) and max width of the interval Jacobian `jacPhi`, which is what multiplies the box and feeds wrapping;
- the t6 range: x² − 1 + y² evaluated over the hull (interval);
- C1 also: max width of the derivative part D and of its remainder `jacRem`.
- Cⁿ: CAPD keeps its C0 r and B private, so its lines carry hull, seed (from mid of the first-order jet), exc = hull − seed and the jet widths per order, as A2's diag did. This is said again in the result.

**WRAP** is computed by the reader, not by the run: max over the four coordinates of hull width divided by 2 × the float cloud's max spread at the same t (4c46bc3's cloud_A.tsv for w 1e−2, cloud_B2.tsv for w 1e−3; linear interpolation on its 0.25 grid). It is ≈ 1 when the enclosure is as tight as the true set allows.

## Readings (fixed now; reader `wrap_read.py`)
- **WRAP thresholds:** for each run, the first t with WRAP > 10, > 100 and > 1e6, or "not reached".
- **Which part first:** at the first step where WRAP > 10 (or at the end if never), DIRT-LED if the max-coordinate dirt width exceeds the seed width there; SEED-LED if the seed width alone is > 10 × 2 × spread; otherwise MIXED. The first step where dirt width > seed width is reported too.
- **Remainder or wrapping:** the sum of the per-step `rem` widths up to WRAP > 10, against the dirt width there. REMAINDER-FED if the sum is ≥ 50% of the dirt width; WRAPPING-FED if ≤ 5%; otherwise MIXED.
- **Jets:** JETS MATTER if run 2 (or 3) reaches WRAP > 100 earlier than run 1 at the same w by more than 0.1 × T_stop, or fails while run 1 completes; JETS DO NOT MATTER if the WRAP > 100 times agree within 0.1 × T_stop (or none reaches 100); otherwise UNCLEAR.
- **Step control:** h collapses if h falls below 1e−2 × its median before the end; the t where h first falls below 0.1 × median is reported.
- Plot `wrap.png`: WRAP, the seed and dirt widths (and hull) and h against t, per run.

## Launch, cost and safety
- C0 is expected to take minutes per run (D3 check 3's C0 Pped2 pass at w 1e−4 took minutes). C1 is unknown; it is timed on run 1's pace before launch. Any run expected over 1 h is launched detached through tools/guarded_launch.sh (HEAD = launch hash, committed code, the binary by its build stamp), at nice ≥ 10, with per-step log writes. Over 3 h, the projection goes to the Bridge first.
- Pause only, no caps, no timeouts. Built with guard_build.sh (MPFR only).
- Outputs: `capd/dev_out/o1_wrap/`. Committed locally with a result section appended here; not pushed unless the Bridge says so.
