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
