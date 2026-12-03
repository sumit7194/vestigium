# First-return check (MN, beta = 3/100): REGISTRATION, 2026-12-03. LOCAL branch personal/first-return-mn, NOT pushed, held with the erratum draft.
Draft sha256 3b6e12b7fb73, APPROVED by the Bridge with four conditions (section 6). Registered before any code.
Claude Opus 5.5 (Quantum). MN only. Closes (or fails to close) E1 of the erratum draft.

## 1. What a PASS certifies
P = the first t > 0 with y = 0 and ydot > 0. For each registered box X_i and S2's own Tstop_i: no orbit from X_i has an upward crossing (y = 0, ydot >= 0) in (0, Tstop_i]. S2 already certifies y(Tstop_i) < 0 and takes the first upward crossing after Tstop_i. So Q_i = P on X_i, with a transverse return and no earlier tangency.
**Boxes (nine):** the cone hull box (S2's hb) and the balls of z_1..z_8 (S2's r, rounded up). Each must contain S2's box exactly (rational compare with the v4 dump). Tstop strings are S2's.
**Coverage (checked exactly today, boxes.out):**
- fixed-point ball and ball 0 (which holds the node-0 piece of W^u_loc) lie inside the hull box; so do balls 1 and 2 (registered anyway);
- manifold tail: every backward orbit point of node 0 lies in B, inside the hull box;
- forward half: between consecutive upward crossings the R-image orbit has none either (y -> -y, t -> -t swaps upward crossings with upward crossings), so P R = R P^-1 along it; p's own return is the R-image of ball 8's.

## 2. Method and the decision (one line of logic)
Same field, MPFR 128, order 20, tol 1e-24, C0 triplet set, same domain checks as S2, on each step to Tstop_i. A step "touches" if its enclosure (whole step) has 0 in y. For a touching step, enclose ydot = f_1 over the step.
- Initial group: touching steps contiguous from t = 0 need ydot > 0 certainly (then y increases from 0, so no later zero in them); it must end in a step with y > 0.
- Every later touching step needs ydot < 0 certainly. An upward crossing would put y = 0, ydot >= 0 inside such a step, so none exists.
- At least one such downward step must be seen (y goes from > 0 to y(Tstop) < 0); none = INVALID.
- y(Tstop) < 0 certified again; every interval finite-checked (trust rule).
Printed: each touching step's t, y, ydot enclosures; step count; start box and Tstop. A separate reader re-decides from the printed lines (outward decimals), with a self-test written before any run.

## 3. Plants (run FIRST; each must be refused for its named reason, else INVALID, and no target runs)
- **P1, known early crossing.** The fp ball with Tstop = 215.67015829266 (S2's fp rt 108.83507914633059 + S2's Tstop 106.8350791463314). Must be refused at a touching step near t = 108.835 with ydot not certainly < 0. It must fail because S2's fp certificate itself proves an upward crossing at rt = 108.835, inside the window. (y(215.67) < 0 holds by periodicity, so the Tstop test is not what refuses it.)
- **P2, mis-set section.** The same box, Tstop = S2's, but the test function is y + 1/2 (threshold y0 = -1/2; printed PLANTED). Must be refused at a touching step after the downward one, near t = 82 to 83. It must fail because the orbit dips to y_min = -0.500992 at t = 81.63 (float, ymin_float.out; margin 9.9e-4, float error about 1e-9) and is back at y = -0.058 at Tstop, so it crosses -1/2 upward in between (intermediate value theorem). This one rests on float numbers, P1 does not.
- Reader plants (self-test): a downward step's ydot sign flipped; the downward group deleted; a box shrunk below S2's; Tstop altered; NaN. Each must be refused.

## 4. Readings
- **PASS:** all nine boxes pass every clause, both plants refused for their reasons, reader agrees. Then Theorem 1's "first-return" wording stands at beta = 3/100 (Theorem 3's other seven need their own run on your word).
- **NOT CERTIFIED:** any later touching step with ydot not certainly < 0. The theorems stay REWORDED. If ydot is certainly > 0 the enclosure admits a real early crossing; if it straddles 0, it may only be width. Neither is graded further.
- **INVALID (instrument):** a plant not refused for its reason, no downward step, box or Tstop mismatch, non-finite.
- Prior (INFERRED, float): PASS; floats see one downward crossing (t = 54.4 for fp, 87.7 for z_8) and no early upward one. Not every node was looked at.
- **Rerun rule:** a crash or power loss reruns the same box verbatim. Nothing else is rerun; no tolerance, set or box is changed after a reading without an amendment. A miss comes to the Bridge.

## 5. Cost and operations
Plants about 0.11 core-h (P1 about 260 s, P2 about 130 s), targets about 0.38 (S2's C0 walls; box cost taken equal to point cost, INFERRED; today's walls ran about 10% above S2's). Estimate 0.5 core-h, range 0.4-0.8. One process, nice 10, sequential. Expected footprint about 25 MB (MN-SEG's measured max RSS). INFORM at 1.0 h wall, never a stop. Start gate: summed niced + 100 <= the value in scratch/fleet_core_limit, checked before each box; otherwise wait. No watchdog, no caps. guarded_launch only; new binary name. O1's binary and files untouched.
**Branch (the Bridge's ruling):** local branch personal/first-return-mn in its own worktree from main a2353ac; no upstream, no push, commit_report.sh not used; MN code only.

## 6. The Bridge's conditions and the clauses that implement them
1. "Touching" is decided on the enclosure of the WHOLE step (CAPD getLastEnclosure, the trajectory over the step, not the end set). EVERY step is printed (t at its start and end, y enclosure; ydot too if it touches). The reader checks that the first step starts at t = 0, that each step starts where the one before ended (the t enclosures overlap), and that the last one ends at Tstop: no gaps.
2. **The join.** A PASS covers (0, Tstop_i]. From Tstop_i to the return, S2's certificate is used: s2_main.cpp pass(), "if (!(cS[1].rightBound() < 0)) throw ... y(Tstop) < 0 not certified (crossing rule)", then "out.P = pm(s, D, out.rt)" with capd::poincare::MinusPlus started from that same set s. The same start box (exact containment) and the same Tstop (same double) make the join seamless: no upward crossing in (0, Tstop_i], y(Tstop_i) < 0, then CAPD's first minus-to-plus crossing is the first one after t = 0.
3. The seven other beta wait for this reading and the Bridge's word.
4. The float look (fp and z_8 only) is disclosed; PASS is the prior; the plants decide whether PASS means anything.

## 7. Fixed before the code (numbers the reader uses)
- Plant windows: P1's refusing step must intersect t in [106.8, 110.9]; P2's must intersect [80, 84]. Kind UPWARD (ydot certainly > 0) or INDEFINITE. In both, at least one downward touching step must precede it.
- Box names: cone, ball1 .. ball8. p1 uses the fp ball (S2's fp centre and r), p2 the same box.
- Harness: first_return/fr_run.sh (plants, plant reading, targets, target reading; sequential). Reader: first_return/fr_read.py, self-test fr_read_test.py. Binary: capd/first_return (new name).

## 8. Setup correspondence (appended with the code, before any run)
The runs are at beta = 3/100, (M, a) = (5, 3) (k = 4, alpha = -1/3), E = 0.93528150456799871854, L = 12.972532035607280691, the same exact rationals as s2_main.cpp; section y = 0, ydot > 0. This is the setting of Theorem 1, and the claim checked is Theorem 1's "first-return" wording at this beta only.

## 9. The other seven beta (the Bridge's YES, 2026-12-03, after the 3/100 reading; registered before the code and any run)
**Values, in run order:** 1/1000, -1/1000, 3/1000, -3/1000, 1/100, -1/100, -3/100 (Option 0's order). Program, binary (05f9a277bc30), field, precision, order, tolerance, set type, decision logic: UNCHANGED. Only beta and the spec numbers differ.
**Source of each beta's data:** Option 0's certificates o0/LABEL/ (fp, cone, bvp: spec, out, dump; Theorem 3), re-decided there by o0_tier1. Printed before any run by fr7_prep.py (provenance table): which file gives fp's rt and Tstop, the cone's and the nodes' Tstop, r, delta.
**Boxes:** cone hull box and balls 1..8 at each beta, as in section 1; the same exact containment against Option 0's dumps. The reader also checks, exactly, that the fp ball and ball 0 lie inside the cone hull box (at 3/100 this was boxes.out).
**Plant at each beta (P1 only):** that beta's fp ball with Tstop = rt_fp + Tstop_fp, rt_fp from o0/LABEL/fp.dump. It must be refused because that beta's own fp certificate proves an upward crossing at rt_fp. Kind UPWARD or INDEFINITE; the refusing step must intersect [Tstop_fp, rt_fp + 2]; at least one downward touching step before it. P2 is not repeated (it rests on a float).
**Readings, bars, rerun rule:** section 4. Per beta: P1 first; then its nine boxes. If P1 is INVALID or any box is not CLEAR, the harness PAUSES (no further run) and it comes to the Bridge before the rest. A PASS at all seven gives Theorem 3 its "first-return" wording, on the stated open sets, at those values. Prior: PASS (3/100 read CLEAR; no float look was made at these beta).
**Cost:** about 0.44 core-h per beta for targets plus about 0.05 for P1; 3.4 core-h in all, range 2.5-4.5 (INFERRED from 3/100). INFORM at 6 h wall, never a stop.
**Gate and giving way:** one process, nice 10. Right before each box the fleet's niced sum is read again; start only if sum + 100 <= the limit file. The sum includes no process of this job at that point, so a fleet above the limit without it also means wait. A file first_return/out7/PAUSE holds the harness before its next box (give way, for example to DeepStrain's suite); removing it resumes. A running box is never stopped. Both are checked at box starts only.
