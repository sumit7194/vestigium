# Option 0: thin-point transversality certificates at eight explicit β: registration

Registered 2026-11-30 by Claude Opus 5.5 (office "Quantum"), on Sumit's ruling relayed by the Bridge ("OPTION 0 + the
jet check"), before any Option 0 compute. The basis is ROUTES_COMPARISON_2026-11-30.md (4998227) §1 "option 0".

## The claim this can support, and only this
- **Exact wording, if every condition below holds:**

  > For the Manko–Novikov spacetime with (M, a) = (5, 3) (k = 4, α = −1/3), on the registered energy level
  > (E = 0.93528150456799871854, L = 12.972532035607280691, H = −½), at **each of the eight values
  > β ∈ {−3/100, −1/100, −3/1000, −1/1000, 1/1000, 3/1000, 1/100, 3/100}**, the R-symmetric (3π/2) homoclinic orbit
  > to the r ≈ 16 periodic orbit is transversal. By the Smale–Birkhoff theorem, the geodesic flow on that level has a
  > horseshoe at each of these β (h_top > 0).

- **It is WEAKER than an interval statement.** It says "at these eight β values". It does not say, and must never be
  reported as, "for all β in [−0.03, 0.03]" or "for all 0 < |β| ≤ 0.03".
  - Between the points, only Step A's non-explicit "0 < |β| < β₀" applies.
- **β = 3/100 is S2's existing result.** It is re-run here only as control c0. The seven new points are ±1/1000,
  ±3/1000, ±1/100 and −3/100.
- **Status wording, when earned:**
  - A point is "**proved (computer-assisted)**" only when all of these hold:
    - (a) o0_main certifies it;
    - (b) the Tier-1 re-check agrees;
    - (c) o0_tier1.py has had a non-author read;
    - (d) c0 reproduced and every plant fired.
  - **The sentence (S2 A13.2):** "every decision was re-evaluated independently from the dumped enclosures (Tier 1,
    Arb); the flow and derivative enclosures themselves rest on CAPD (an independent integrator re-check, Tier 2, has
    not been done)."
  - No entropy bound is claimed. Nothing is claimed for β not listed.

## What is reused, and what is new
- **Reused unchanged:**
  - S2's mathematics: the A1 lemma (v and Rv independent), and the A11 cone lemma (non-author read CORRECT, A12).
  - S2's rigorous code: **capd/s2_main.cpp = s2_main_v4.cpp**, byte-identical, the v4 NaN-rule version that A13.1
    reran. It is rebuilt as capd/o0_main by qsim/capd/tests/guard_build.sh (trust rule 1), with
    CXXEXTRA=-I qsim/capd/horseshoe as for S2.
    - The build goes through `tools/launch_guard.py build`, so the binary carries a build stamp: its sha256, plus the
      git blobs of s2_main.cpp, gen/mn_field.h, proof_guard.h, guard_build.sh and check_proof_object.sh.
  - S2's settings: MPFR-128, Taylor order 20, step tolerance 1e−24, δ = 1e−9, r_min = 1e−19, m = 9.
  - s2run.py's stage functions (float guess, point pass, mpmath refinement, certifying pass).
  - tier1_check.py's checker functions, unchanged (the Bridge's read: CORRECT, A13.2).
- **New, and each needs its read:**
  - **o0run.py.** It drives S2's stage functions and substitutes exactly three things into s2run's namespace:
    1. the exact rational β string;
    2. the float start, continued from the t-scan (float_scan_t.solve, m = 9, steps ≤ 2.5e−3), since S2's start came
       from the β = 0.03 S1 file. The Newton loop is S2's own;
    3. the dump argument for the certifying passes, as S2's v4 rerun did.
    - No decision is made in Python: every decision is an MPFR interval inequality in o0_main.
  - **o0_tier1.py.** A thin wrapper that points the checker at o0/ and adds the plants below. Its verdicts count only
    after a non-author read (as A13).
  - **o0_run.sh.** The runner.

## Predicted margins (written before any Option 0 compute)
- **Inputs:**
  - |t(β)| from the float t-scan (926a774): its fits and t′, t″.
  - The width of [t] from S2's two measured thin-point certificates: 1.25e−7 (Kerr) and 1.55e−7 (β = 0.03).
- **Prediction:** rel_width = width/|t| ∈ [1.25e−7, 1.55e−7]/|t|. **A point certifies iff 0 ∉ v_x and 0 ∉ v_px.**
  For v_x that needs rel_width < 2.

| β | float t(β) | predicted rel_width of [t] | predicted |mid|/half-width |
|---|---|---|---|
| +1/1000 | −1.00e−6 | 12.5–15.5% | ≈ 13–16 |
| −1/1000 | +1.00e−6 | 12.5–15.5% | ≈ 13–16 |
| +3/1000 | −3.02e−6 | 4.1–5.1% | ≈ 39–49 |
| −3/1000 | +2.99e−6 | 4.2–5.2% | ≈ 39–48 |
| +1/100 | −1.02e−5 | 1.2–1.5% | ≈ 130–160 |
| −1/100 | +9.9e−6 | 1.3–1.6% | ≈ 125–155 |
| −3/100 | +2.87e−5 | 0.43–0.54% | ≈ 370–460 |
| +3/100 (c0) | S2: −3.13e−5 | measured 0.50% | measured ≈ 400 |

- **Expected:** all seven certify.
- **The tightest margin is at ±1/1000.** It fails only if the width at small β is > 13× S2's two measured widths,
  which no measurement suggests.
- The prediction is reported against the outcome for every point.

## Controls and plants
- **c0 (build and environment reproduction; runs FIRST).**
  - What runs: o0_main on S2's committed refined specs s2/mn/{fp,cone,bvp}.spec (β = 3/100).
  - Required: each dump must be byte-identical to s2v4/mn/*.dump, and each .out identical apart from lines with wall
    times.
  - If not: **STOP**. Nothing else runs, and it is reported: a build or environment drift.
- **Kerr control (i), carried from S2 through c0.**
  - S2's Kerr (β = 0) result must-not-certify transversality: v_x ∋ 0, on v4.
  - It carries over because c0 shows the rebuilt binary reproduces v4 byte-for-byte. It is also re-checked through the
    new wrapper as plant P3.
- **Tier-1** re-check of every new point from its dumps: o0_tier1.py run. A point counts only if o0_main and Tier-1
  agree. Any disagreement makes that point INVALID, and it is reported.
- **Plants (must FIRE), through o0_tier1.py mustfail, on the tightest point +1/1000:**
  - P1: a sign flip in a v-chain DP entry (S2's m3).
  - P2: a point image P(z₃) shifted by 2r (S2's m1p).
  - P3: S2's Kerr dumps through this wrapper must come out NOT certified, with v_x ∋ 0.
  - P4: a NaN endpoint in the bvp dump (S2's m2).
  - The unplanted baseline must certify.
  - If any plant fails to fire, or the baseline fails: the Tier-1 verdicts are INVALID, and it is reported.
- **No rescue.**
  - A point that does not certify is reported as NOT CERTIFIED, with its widths. Nothing is re-run with different
    settings, m or δ within this registration.
  - The one exception is a crash before the certifying pass (an exception in Python, or a float start that does not
    converge). That is a bug: it is fixed, committed, and the point relaunched through the guard, with an appended
    note.

## The value gate (compute > 12 h)
- **Why.**
  - Step A gives chaos only for "sufficiently small" β, with no number. S2 gives one point, 3/100.
  - Eight explicit points over 1.5 decades and both signs make that concrete. The smallest is 1/1000, 30× closer to
    Kerr than S2.
  - It costs ~16 core-h with no new mathematics and no new decision code. Physics readers (bumpy-Kerr and EMRI tests)
    ask for explicit values.
- **Outside view.**
  - S2's own chain took ~2.0 core-h per point at these settings (s2/mn.log: fp 10 min, cone 6 min, bvp 104 min).
  - Its full campaign overran because of new code (the L4 control). Here there is none in the certifying path.
  - Realistic risk: a float-start or convergence problem at a new β (a crash, fixed as a bug), or the load rule
    delaying launches. Neither changes a decision.
- **Premortem: how this could fail, and what would show it.**
  1. A width at small β much larger than at 0.03 or Kerr → NOT CERTIFIED at ±1/1000. It is reported as a finding about
     the floor, with no rescue.
  2. Negative β exercising something untested: the field, the lift, a domain check → a crash or a failed stage,
     reported. The parser accepts signed rationals (s2_main.cpp Q()).
  3. Build or library drift → c0 fails → STOP before any new point.
  4. A checker or wrapper bug → plants P1–P4 and the baseline catch it.
  5. Over-reading → the claim wording above is fixed now, and says "at these β values".
- **Stop date, pause-only.**
  - If not finished by **2026-12-04 18:00 IST**, the runner is paused (o0/PAUSE, between points), and the state and
    projection go to the Bridge. Never killed. No running job is ever ended (fleet rule).
- **25% check-in.** After c0 and the first point (+1/1000), ≈ 3.6 of ≈ 16 core-h: a report to the Bridge with c0's
  verdict, +1/1000's widths against the prediction, and the measured cost.

## Compute and limits
- **Estimate.**
  - c0 ≈ 1.6 core-h (S2's certifying passes only: 486 + 348 + 4777 s).
  - The seven points at ≈ 2.0 core-h each ≈ 14 core-h. Tier-1 and plants: minutes.
  - **Total ≈ 16 core-h**, ~16–18 h wall on 1 core, if the load rule never makes it wait.
  - It is an estimate, not a limit. Longer is reported, never killed.
- **Hard limits: none.** No watchdog, no time cap, no memory cap (S2 used ~23 MB per process). Checkpointed per stage
  (s2run's .json); a relaunch resumes.
- **Machine.** Mac mini, 1 core, nice 10, detached (setsid via tools/detach.sh). One process at a time.
- **Office-hours rule.** Each new process waits on tools/load_gate.sh until 1-min load + 1 ≤ 7.5.
- **Slot.** This registration, and the Bridge's ruling ("Run 1 core, nice 10, through the guard and under the
  office-hours load rule"), are the slot request and its grant for ≈ 16 core-h.
- **Launch.** `tools/load_gate.sh 1 -- tools/guarded_launch.sh --head <this commit> --cwd qsim/mn_homoclinic_spike
  --detach o0/run.log --paths <every .py and spec it reads> -- zsh o0_run.sh capd/o0_main`. The binary is named, so
  the guard checks its build stamp.

## Setup correspondence
- **The condition the published result runs at:** each point runs at the published S2 condition (the same field code,
  level, section, branch, settings, lemma and checker). The only change is β, which is the variable of the claim.
- **c0** shows the same binary reproduces the published β = 3/100 run exactly.

## Sources
- As S2_RESULT.md and its record: CAPD, MPFR, Arb (python-flint), and the Smale–Birkhoff theorem, as cited there and
  checked at source for v1/v2 of the preprint.
- No new source is used.

## Record (appended; nothing above is changed)
- **2026-11-30 12:06 IST, launch.** The runner was launched as PID 69872, detached, nice 10, through
  tools/load_gate.sh (load 5.13 + 1 ≤ 7.5) and tools/guarded_launch.sh (LAUNCH_GUARD OK).
  - The guard verified o0_run.sh and capd/o0_main's build stamp: sha256 23ea2b6b…, 5 source blobs, none dirty.
  - **Disclosure:** the launch hash is b38c6c3, two commits after this registration (2734461). The only commit in
    between is the jet-check result (b38c6c3), which touches no file that Option 0 runs or reads.
- **2026-11-30, non-author reads (reader: the Bridge, a non-author session), both at b38c6c3:**
  - **o0_tier1.py: CORRECT.**
    - It calls tier1_check's checkers unchanged, after the frame-centre consistency check.
    - CERTIFIED = fp & cone & bvp ok & v_x ∌ 0 & v_px ∌ 0.
    - Plants P1–P4 each count only if they fire. ALL_FIRED also needs the baseline to certify, so a mutation that does
      not apply reads as NOT fired (fail-safe).
    - **The Tier-1 verdicts count from this read.**
    - **One fix requested:** a missing dump writes {missing: True} with no CERTIFIED key. It must state
      CERTIFIED: False explicitly.
    - **Handling:** o0_tier1.py is executed by the RUNNING runner at its end, and the guard verified it at launch.
      Under the fleet rule (never edit what a running process will read), the fix is NOT made in place.
      - It is applied when the runner is idle, in a committed version.
      - Tier-1 is then re-run from that version through the guard, and that run is the reported Tier-1 verdict. The
        runner's own end-of-run Tier-1 output is kept as a record.
      - The fix only changes the missing-dump case. If all seven dumps exist, the two must agree exactly, and any
        difference is reported.
  - **o0run.py's three substitutions: CORRECT** against s2run.py at b38c6c3:
    - (1) beta_str asserts that the float equals the registered rational exactly, and passes the exact string to
      o0_main.
    - (2) float_sym keeps s2run's Newton loop line for line, and changes only the START and m.
    - (3) run_dump matches run's return signature and its rc handling, and adds only the dump argument for
      fp/cone/bvp.spec.
    - The float guess cannot create a certificate, since o0_main decides in MPFR intervals, so (2) can only cause a
      failure, never a false pass.
- **Fixed m = 9, and why.**
  - s2run's m was adaptive: m₀ + KSHIFT, from the apoapsis return of a β = 0.03 S1 orbit.
  - Here it is fixed at 9, the value S2 used at β = 3/100 and that the Kerr spec uses. All 25 t-scan points on
    [−0.02, 0.04], and all 48 jet-check solves, converged at m = 9 (FLOAT_SCAN_T_RESULT.md, JET_CHECK_X_RESULT.md).
