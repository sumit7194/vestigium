# First-return check (MN, beta = 3/100): RESULT, 2026-12-03. LOCAL branch, not pushed, held with the erratum draft.
Registration dfd93fb, code 77b0cae (both before any run), binary 05f9a277bc30. Run 11:57:35 to 12:36:46, rc 0 for all nine targets, 0.528 core-h of compute (wall 0.653 h incl. gate waits), max RSS 26.3 MB, no INFORM. Claude Opus 5.5 (Quantum).

Reader's output, verbatim (out/plants.read, out/all.read):
    FR PLANT p1: REFUSED AS NAMED (refused UPWARD at step 155, t 108.7500 to 109.6250, after 1 downward step(s))
    FR PLANT p2: REFUSED AS NAMED (refused UPWARD at step 117, t 82.0312 to 82.8438, after 1 downward step(s))
    FR PLANTS PASS
    FR BOX cone: CLEAR (steps 152 initial 1 downward 1)
    FR BOX ball1: CLEAR (steps 152 initial 1 downward 1)
    FR BOX ball2: CLEAR (steps 152 initial 1 downward 1)
    FR BOX ball3: CLEAR (steps 152 initial 1 downward 1)
    FR BOX ball4: CLEAR (steps 152 initial 1 downward 1)
    FR BOX ball5: CLEAR (steps 152 initial 1 downward 1)
    FR BOX ball6: CLEAR (steps 152 initial 1 downward 1)
    FR BOX ball7: CLEAR (steps 163 initial 1 downward 1)
    FR BOX ball8: CLEAR (steps 317 initial 1 downward 1)
    FR READING PASS (boxes CLEAR 9/9, plants PASS)

## My reading
- **PASS.** On each box, no orbit has an upward crossing of y = 0 in (0, Tstop_i]. From Tstop_i to the return S2's certificate is used (section 6.2: y(Tstop_i) < 0, then CAPD's first minus-to-plus crossing). So Q_i is the first-return map P on the cone hull box and on the balls of z_1..z_8; by the coverage in section 1 this holds along the whole homoclinic orbit and at w.
- So at beta = 3/100 Theorem 1's "first-return" wording is certified, with "on an open subset of Sigma". Nothing here is about the other seven beta of Theorem 3.
- In every box: one touching step at the start (ydot > 0), one later (ydot < 0), as the float look suggested (the prior was PASS).

## Limits
- Same CAPD, field, set type and start boxes as S2: it adds a property, it does not check S2's enclosures independently.
- Both plants were refused as UPWARD. The INDEFINITE branch was exercised only in the reader's self-test.
- P2 rests on a float minimum; P1 does not.
- The start gate held the run seven times for 60 s (niced + 100 > 900), before ball2 and ball5. The gate acts only at each box's start; the fleet total while a box ran was not limited by it.

## Added 2026-12-03 (the Bridge's acceptance; append-only)
- Both plants were refused as UPWARD, so no run exercised the INDEFINITE refusal path (only the reader's self-test did).
- The plants share the step logic with the targets (same program, same loop). They show that an early crossing is seen by that logic; they are not an independent implementation of it.

# The other seven beta (registration section 9): RESULT, 2026-12-03 (append-only). LOCAL branch, not pushed, held with the erratum draft.
Registration aaf2058, code 40eba07 (both before any run), binary 05f9a277bc30 (sha re-checked after the run; no tracked file changed). Launched 12:39:49, FR7 DONE 18:55:20: wall 6.258 h, of which 3.3 h PAUSED (out7/PAUSE, 12:42 to 15:59, giving way to DeepStrain on the Bridge's word; only p1e-3 p1 had run before it) and ten 60-s gate waits. Compute 2.76 core-h (the 70 programs' own wall; registered 3.4, range 2.5-4.5). rc 0 for all 63 targets, rc 3 for all seven plants, max RSS 26.3 MB. One INFORM: "INFORM 2026-12-03 18:39:55 wall 6.001 h passed 6.0 h; carrying on (inform only)" (that wall includes the pause).

Reader's lines, verbatim (out7/all.read has every box; a second run of the reader reproduced all eight .read files byte for byte):
    FR7 p1e-3 PLANT p1: REFUSED AS NAMED (refused UPWARD at step 150, t 107.2812 to 108.1875, after 1 downward step(s); rt_fp 107.6573)
    FR7 p1e-3 beta 1/1000 READING PASS (boxes CLEAR 9/9, plant PASS, cover True)
    FR7 m1e-3 PLANT p1: REFUSED AS NAMED (refused UPWARD at step 150, t 107.1562 to 108.0625, after 1 downward step(s); rt_fp 107.5752)
    FR7 m1e-3 beta -1/1000 READING PASS (boxes CLEAR 9/9, plant PASS, cover True)
    FR7 p3e-3 PLANT p1: REFUSED AS NAMED (refused UPWARD at step 151, t 107.6875 to 108.5938, after 1 downward step(s); rt_fp 107.7393)
    FR7 p3e-3 beta 3/1000 READING PASS (boxes CLEAR 9/9, plant PASS, cover True)
    FR7 m3e-3 PLANT p1: REFUSED AS NAMED (refused UPWARD at step 150, t 106.9375 to 107.8438, after 1 downward step(s); rt_fp 107.4930)
    FR7 m3e-3 beta -3/1000 READING PASS (boxes CLEAR 9/9, plant PASS, cover True)
    FR7 p1e-2 PLANT p1: REFUSED AS NAMED (refused UPWARD at step 151, t 107.2812 to 108.1562, after 1 downward step(s); rt_fp 108.0252)
    FR7 p1e-2 beta 1/100 READING PASS (boxes CLEAR 9/9, plant PASS, cover True)
    FR7 m1e-2 PLANT p1: REFUSED AS NAMED (refused UPWARD at step 151, t 106.8125 to 107.6875, after 1 downward step(s); rt_fp 107.2045)
    FR7 m1e-2 beta -1/100 READING PASS (boxes CLEAR 9/9, plant PASS, cover True)
    FR7 m3e-2 PLANT p1: REFUSED AS NAMED (refused UPWARD at step 155, t 105.8438 to 106.6875, after 1 downward step(s); rt_fp 106.3722)
    FR7 m3e-2 beta -3/100 READING PASS (boxes CLEAR 9/9, plant PASS, cover True)
    FR7 ALL: PASS 7/7, ALL PASS

## My reading (seven beta)
- **PASS at all seven.** Section 1's statement holds at each: no upward crossing of y = 0 in (0, Tstop_i] from any point of the nine boxes; from Tstop_i to the return Option 0's certificate is used. With 3/100 above, Theorem 3's eight values all have the "first-return" wording certified, on the stated open sets, at those values only (nothing between them).
- In every box: one touching step at the start (ydot > 0), one later (ydot < 0). The prior was PASS.

## Limits (seven beta)
- The limits above apply: same CAPD, field, set type and boxes as Option 0, so no independent check of its enclosures; the plants share the step logic with the targets.
- All seven plants were refused as UPWARD, so the INDEFINITE path is still exercised only in the reader's self-test. P2 was not repeated (registered).
- Run conditions: nice 10 at launch; the box processes ran at nice 15 (zsh lowers background jobs by 5). The registration said nice 10; this does not touch the arithmetic.
