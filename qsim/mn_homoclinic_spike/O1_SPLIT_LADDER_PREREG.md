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

## Result (ladder 2026-12-08 22:09:49–22:21:41 IST at 63f5f9a; confirmation k = 74 22:24:10–22:30:15 at 63d4758)
Header time correction: this note was committed at 22:08:28, so it was written just before that, not at 22:10.

**Incident.** split_run.sh's lane limit (`jobs -r` inside `$( )`) saw no jobs in zsh, so all 63 ladder pieces ran at once at nice 10 (1-min load about 81). The fleet's nice-15 jobs were slowed, not stopped. It was reported to the Bridge at once.
- The results stand, because each piece is deterministic: K 32 J 18 run alone reproduces t 357.431982 exactly, with 61 s of CPU.
- The ladder's per-piece walls are inflated by the timesharing.
- Fixed in split_run2.sh (own child PIDs; dry self-test peak 3 of 3). The k = 74 run used it, and 3 live pieces were checked.
- split_run3.sh adds a per-piece free-memory gate. runner_lane_test.sh, with its must-fail twin, PASSes (new runner max 3; the old runner's dry copy max 10; 6b7ce0c).

- **Controls:** C1 PASS (k = 1 fails at 40.867913, as in the wrap log). C2 union OK at every k (1, 2, 4, 8, 16, 32, 74).
- **Ladder** (worst piece: failure t; WRAP at t 40 / at its last step):

  | k | worst failure t | WRAP at t 40 / last step |
  |---|---|---|
  | 1 | 40.87 | 136 / 1.2e7 |
  | 2 | 59.74 | 12.3 / 1.2e7 |
  | 4 | 94.04 | 4.5 / 2.6e6 |
  | 8 | 138.59 | 2.7 / 9.6e6 |
  | 16 | 222.40 | 1.8 / 1.6e7 |
  | 32 | 357.43 | 1.3 / 3.4e7 |

  Every piece fails at every k ≤ 32.
- **Scaling (ESTIMATE):** t_fail = −400.5 − 87.2 ln(width) over k ≤ 32; γ_eff = 0.0115 per time unit. Max residual 54, so it reads **UNRELIABLE**. It extrapolates to 73.4 pieces for T_stop, the k run as the confirmation.
  - The plain shape is closer to a power law: each halving adds more time (+19, +34, +45, +84, +135), t ∝ width^−0.62. That puts the crossing near k ≈ 35 (the Bridge's reading), untested.
- **Confirmation k = 74: all 74 pieces reach T_stop** (183–184 steps, about 13 s each, 990 s = 0.27 core-h in all). **Splitting breaks the loop: YES at k = 74.**
  - Margin: WRAP at T_stop has median 29.7 and max 31.0 (J 73). The largest WRAP along t over all pieces is 51.3 (J 5, at t 353.9), after which it falls back as the true set widens.
  - In the failing runs the runaway set in once WRAP passed about 10²–10³, so k = 74 keeps every piece below that knee, by a factor of about 2–20.
- **True per-piece CPU:** 13 s for a piece that reaches T_stop (k = 74). 33–62 s for one that fails, most of it in the final step-size collapse (k = 1: 33 s; K 32 J 18: 61 s).
- **Plain words.**
  - Splitting along β works. A 32-fold split carries the worst piece from t 41 to 357. A 74-fold split carries every piece to T_stop, with WRAP ≤ 51, for 0.27 core-h in double.
  - The loop is weak per unit width: γ_eff ≈ 0.01 per time unit by the (unreliable) log fit. It still grows faster than the true dynamics, because a narrower piece's Jacobian width shrinks in proportion.
  - This is C0 position only. O1 needs Cⁿ jets of the return map; no Cⁿ or MPFR piece was run here.
