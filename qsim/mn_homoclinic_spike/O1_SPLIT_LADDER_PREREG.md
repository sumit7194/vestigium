# O1 split ladder: registration (written 2026-12-08 22:10 IST, before any run)

Asked by the Bridge with Sumit's word, 2026-12-08, after the wrap log (O1_WRAP_LOG_PREREG.md, result 197d4d4). A learning test: does splitting the initial set break the self-feeding loop, and at what cost? **Not** a proof route: nothing here becomes a claim. TS stays closed.

**Setup correspondence:** the wrap log's conditions: the same field (blob 152c0d4), d0_main's start set from O1's Stage A spec (w 1e−2), torder 15, tol 1e−14, T_stop 375.63445076275184, double intervals, and C0 Pped2. C0 Pped2 is the best performer: at w 1e−2 all set types fail within 0.1 time units of each other, and at w 1e−3 Pped2 lasts longest (158.2). Only the splitting is new.

## Split direction (from the start set's actual extents)
The start box in u = (a, b, β) coordinates is u0 + C3·z with |z| ≤ r3 = (1.586e−5, 5.794e−6, 5.000e−3), and C3's β column (1.204, −0.198, 1). So the β direction is 315 times wider than the a extent and 863 times wider than b. Through C3 it also carries the box's x and p_x width (1.2 × 5e−3 = 6.0e−3 against 1.6e−5). The curvature fit (wrap log, amendment C) put the only bending along β. **Split along z₂ (β) only.**

## Pieces
- For k pieces, piece j (0 ≤ j < k) has z₂ ∈ [−r3₂ + 2j·r3₂/k, −r3₂ + 2(j+1)·r3₂/k] and the full z₀ and z₁ ranges.
- Its centre is u0 + C3·(0, 0, z₂c), and its radius in z₂ is (r3₂/k)·(1 + 1e−12). The small inflation makes neighbours overlap, so rounding cannot leave gaps.
- Its lifted start set (c, B5, r0, rem) is built from that centre and box exactly as d0_main builds the whole set. The lift remainder is recomputed over each piece.
- **Union check (control):** every piece prints its z₂ range with outward bounds. The reader checks that piece 0's lower bound is ≤ −r3₂, piece k−1's upper bound is ≥ r3₂, and each upper bound is ≥ the next piece's lower bound. FAIL if any check fails.

## Runs
- **Ladder:** k = 1, 2, 4, 8, 16, 32; every piece run to failure or T_stop; 63 pieces in all. Program: `capd/wrap_dbl.cpp` with the new arguments `split K J`.
- **Runner:** `capd/split_run.sh`.
  - It skips a piece whose log already has a RESULT line, so it is resumable.
  - It runs up to L lanes at once (L = 3, from the load and memory at 22:08: load 6 of 10, fleet niced 520%, 38% memory free). It writes each piece's log as the piece finishes.
- **True cloud per piece (float, for WRAP):** `o1_stretch` mode `cloudp A K J` runs 256 random points and the 8 corners of the piece to T_stop on the 0.25 grid, the same integrator as 4c46bc3. WRAP of a piece = its max hull width divided by 2 × its own cloud's max spread at the same t.

## Readings (fixed now; reader `split_read.py`)
- **Control C1:** k = 1 must fail at t 40.868 ± 1e−3 (the wrap log's Pped2 run, 40.867913). FAIL otherwise; the ladder is then not read.
- **Control C2:** the union check, at every k.
- **Per k:** the worst piece (the earliest failure t, or T_stop if all survive); its WRAP at t 40 and at its last step; and the total wall time of the k pieces.
- **Splitting breaks the loop:** YES if some k in the ladder reaches T_stop with every piece; PARTLY if the worst failure t rises with k but none reaches T_stop; NO if the worst failure t moves by less than 1 time unit from k = 1 to k = 32.
- **Scaling law (an estimate):** a least-squares fit of the worst piece's failure t against ln(piece width), using the k that fail. The slope is reported as 1/γ_eff, the loop's effective growth rate. The k needed for T_stop is extrapolated from the fit, with cost = k × the mean per-piece wall at the largest k. It is reported as an ESTIMATE, together with its weak point: failure t is not linear in t, because the loop bites in the curved stretches (t 20–40 and 100–158). If the fit's residuals exceed 10 time units, the estimate is reported as UNRELIABLE.
- **Confirmation run:** only if the estimate is under about 2 h of compute, that k is run once with every piece logged. Over 3 h, the projection goes to the Bridge first.
- **Plot** `split.png`: worst survival t and every piece's survival t against piece width (log scale), and WRAP against t for the worst piece of each k.

## Launch and safety
Launched through tools/guarded_launch.sh. The runner is detached if the whole ladder is projected over 1 h (the wrap log's piece-sized runs took 33–76 s each, so the ladder is projected at about 1 h on 3 lanes). Nice 10. Pause only, no caps, no timeouts. Outputs go to `capd/dev_out/o1_split/`. Local commits; nothing is pushed unless the Bridge says so.
