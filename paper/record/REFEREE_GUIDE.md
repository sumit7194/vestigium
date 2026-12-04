# Referee guide: which file proves which claim, in what order, and what you should see

**Version 4 (4 December 2026).** For: S. Pal, "Chaotic geodesics in the Manko–Novikov spacetime: a computer-assisted proof and
a Melnikov theorem (AI-assisted)".

All paths are relative to the software record vestigium v2026.12.04 (doi:10.5281/zenodo.24817536, the GitHub tag v2026.12.04). The certificates of Theorems 1 and 3 are unchanged from version 3 (vestigium v2026.12.01, doi:10.5281/zenodo.24706058); version 4 adds the first-return check (§1c) and the Melnikov certificate at the printed decimals (§5), and corrects the paper (its section "Corrections to versions 1 to 3"). Unless stated otherwise, they live under `qsim/mn_homoclinic_spike/` (written below as `S/`).

**A reading note.** In these files, "registered" or "PREREG" means *decision rules and expected outcomes written and
committed before the computation*. "Non-author read" means *a check by a separate AI session*, **not** human peer
review.

## 0. Environment
- **Library versions:**
  - CAPD, git commit 2f06098 (built with MPFR 4.2.2 and GMP 6.3.0);
  - python-flint 0.9.0, mpmath 1.3.0, Python 3.13;
  - macOS on Apple silicon (the original runs).
- **Build** the proof program with the guard (no non-MPFR interval types are allowed):
  `CXXEXTRA="-I qsim/capd/horseshoe" qsim/capd/tests/guard_build.sh S/capd/s2_main.cpp s2_main`
  (add `-DSABFIELD` to CXXEXTRA for the control-(iii) field).
  - The field header is `qsim/capd/horseshoe/gen/mn_field.h`, sha256 4c1c7b57….

## 1. Theorem 1 (β = 3/100), in order
| Step | Claim | Run | Input spec | Expected output line (in `S/s2v4/mn/*.out`) | Time |
|---|---|---|---|---|---|
| 1 | hyperbolic fixed point, radius 1e−19 | `s2_main fp` | `S/s2/mn/fp.spec` | `RESULT fp CERTIFIED`; `KRAWCZYK Y 1.546…e-21 Z 2.887…e-08` | ~8 min |
| 2 | local unstable manifold (cone lemma A11) | `s2_main cone` | `S/s2/mn/cone.spec` | `RESULT cone CERTIFIED L 1.2029…e-02 … deltastar 3.7354…e-11` | ~6 min |
| 3 | symmetric homoclinic point and transversality | `s2_main bvp` | `S/s2/mn/bvp.spec` | `KRAWCZYK Y 7.835…e-16 Z 3.422…e-04`; `v[0] [1.12448…e+07,1.13003…e+07]`; `SIGNTEST v_x EXCLUDES 0 ; v_px EXCLUDES 0` | ~80 min |

- Each run takes a third argument, a dump file, which writes the exact enclosures used in the decisions.
- `S/s2v4/run_chain.sh` runs steps 1–3 in order.
- **Lemmas used:**
  - A1 (reversible transversality): `S/PREREG.md`, amendment A1;
  - A11 (the cone lemma, with proof): `S/PREREG.md`, amendment A11.
- **The result write-up:** `S/S2_RESULT.md`.

## 1b. Theorem 3 (eight explicit β), in order
- **Fixed before the computation:** the decision rules, the per-value predicted widths, the controls and the claim's
  wording are in `S/OPTION0_PREREG.md`, committed before any of these runs. Its appended record holds the launch,
  the non-author reads of the driver and checker, and the fixed m = 9.
- **The program is Theorem 1's.** Build it exactly as in §0, from the same `S/capd/s2_main.cpp`, under any name (the
  runs used `o0_main`).
- **Per value** β ∈ {−3/100, −1/100, −3/1000, −1/1000, 1/1000, 3/1000, 1/100}, with label
  ℓ ∈ {m3e-2, m1e-2, m3e-3, m1e-3, p1e-3, p3e-3, p1e-2}, run the three certifying passes on the committed refined specs:
  `o0_main {fp|cone|bvp} S/o0/ℓ/{fp|cone|bvp}.spec <dump>`.
  - Expected: `RESULT fp CERTIFIED`, then `RESULT cone CERTIFIED L … deltastar …`, then
    `RESULT bvp krawczyk CERTIFIED v_x excludes0 v_px excludes0`.
  - The `v[0]` lines (v_x) are given below. The full outputs are in `S/o0/ℓ/*.out`.
  - Time: 1.34–1.52 h per value on one core for the three certifying passes (fp 6.5–7.8 min, cone 4.7–5.8 min, bvp
    68.7–80.1 min).
    The original runs took 1.7–1.9 h, including the float set-up and the point passes.

| ℓ | β | cone L | v_x (`v[0]` line, leading digits) |
|---|---|---|---|
| m3e-2 | −3/100 | 1.10580e−02 | [−1.08812e+07, −1.08297e+07] |
| m1e-2 | −1/100 | 1.06246e−02 | [−3.73084e+06, −3.68373e+06] |
| m3e-3 | −3/1000 | 1.04379e−02 | [−1.14108e+06, −1.09544e+06] |
| m1e-3 | −1/1000 | 1.03860e−02 | [−3.95774e+05, −3.50693e+05] |
| p1e-3 | 1/1000 | 1.04072e−02 | [3.51080e+05, 3.96269e+05] |
| p3e-3 | 3/1000 | 1.05141e−02 | [1.09930e+06, 1.14514e+06] |
| p1e-2 | 1/100 | 1.08990e−02 | [3.72748e+06, 3.77566e+06] |

- **The reproduction control (run first in the original):** `python -I S/o0run.py repro` reruns Theorem 1's three
  passes with the rebuilt program. Expected: `c0 REPRODUCED: True`, meaning every dump is byte-identical to `S/s2v4/mn/`.
- **The whole sequence as it was run:** `S/o0_run.sh` (the runner), with the float set-up in `S/o0run.py` (which reuses
  `S/s2run.py`'s stages).
- **The result write-up:** `S/OPTION0_RESULT.md`.

## 1c. First return (paper, Section 6), at the eight values only
- **Fixed before the computation:** `S/first_return/FIRST_RETURN_PREREG.md` (section 9 for the seven other values).
- **Program:** `S/capd/first_return.cpp`, built as in §0.
- **Run:** from `S/first_return/`, `zsh fr_run_rerun.sh ../capd/first_return` (β = 3/100) and
  `zsh fr7_run_rerun.sh ../capd/first_return` (the seven others). The `*_rerun.sh` copies differ from the scripts that
  ran only in two paths (see the release notes).
- **Expected:** every box CLEAR, the plants refused as named, and `FR READING PASS` (3/100, `out/all.read`) and
  `FR7 … READING PASS` for each of the seven (`out7/*.read`). Write-up: `S/first_return/RESULT.md`.
- **Time:** 0.53 core-h for β = 3/100; 2.76 core-h for the seven others together (one core).

## 2. Controls (the same program)
| Control | Spec | Expected | Time |
|---|---|---|---|
| (i) Kerr, β = 0: must NOT certify transversality | `S/s2/kerr_i/{fp,cone,bvp}.spec` | `SIGNTEST v_x CONTAINS 0` | ~60 min |
| (ii) Kerr homoclinics form an arc | `s2_main meet S/s2/meet_ii/meet.spec` | `RESULT meet krawczyk CERTIFIED klemma OK` | ~100 min |
| (iii) the β² term removed (build with `-DSABFIELD`) | `S/s2/sab_iii/*.spec` | x of p disjoint from MN's (compare the bvp outputs) | ~90 min |
| (iv) the validator reproduces CKMJ's L4 homoclinic | `S/capd/s2_l4.cpp`, `S/s2/l4_iv/bvp2.spec.gz` (gunzip) | `S/s2/l4_iv/bvp2_v4.out`: certified, with distance to CKMJ's p̄ < their r | ~few min (+ float set-up, `S/l4run.py`) |

- Control (ii)'s exact Carter bracket: `python S/carter_check.py` gives `S/carter_check.json`.

## 3. The second arithmetic library (seconds)
- `python S/tier1_check.py run` re-evaluates every decision of steps 1–3 and controls (i)–(iii) from the dumps in
  `S/s2v4/`, using Arb. Expected: `"VERDICT": {"MN": true, "control_i": true, "control_ii": true, "control_iii": true}`.
- `python S/tier1_check.py mustfail` runs the corrupted-input cases. Each must be refused; see `S/PREREG.md` A13.1–A13.2
  for the record, including one mis-designed case that was disclosed.

- **For Theorem 3:**
  - `python -I S/o0_tier1.py run` re-evaluates every decision at the seven new values, plus the reproduced
    β = 3/100, with the same checker functions. Expected: `"CERTIFIED": true` for every label.
  - `python -I S/o0_tier1.py mustfail` runs four planted errors at β = 1/1000: a sign flip, a 2r image shift, Kerr's
    dumps, and a NaN. Expected: `"ALL_FIRED": true`.

## 4. The independent field (seconds)
- `python S/tier2a/compare.py` compares the separately written `S/tier2a/indep/mn_indep.py` (from Gair–Li–Mandel,
  frozen by sha256 before the comparison) with the header and with the Melnikov module.
- Expected: `"VERDICT": "AGREE"`. The must-fail cases fire. See `S/tier2a/TIER2A_RESULT.md`.
- **For Theorem 3's values:** `python -I S/tier2a/compare_o0.py` runs the same comparison at the six new values.
  - It also reproduces the original three values exactly, and checks the harness binaries against
    `HARNESS_SHA.txt`.
  - Expected: `"VERDICT": "AGREE"`, with a worst relative difference ≤ 5.4e−46. The must-fails mfb and mf1 fire.

## 5. Theorem 2 (every small β)
- **The argument, with every hypothesis and step:** `S/STEP_A_MELNIKOV_GLUE.md`.
  - It cites Robinson (Contemp. Math. 198, 1996), Thm 3.4 and Rem. 3.10. Its hypotheses were checked at source; see (H4)
    in that file.
- **The certified Melnikov coefficients:** `qsim/mn_melnikov/`.
  - `mel_cert.py` (via `mel_launch.sh`) gives L₂ and the gates and controls: `CHECKS.json` and `run.out`. About 2.5 h.
  - `t3_cert.py --set full` (via `mel_launch_s2.sh`) gives L₄ and the tail bound T₃: `T3.json`. About 24 h.
  - The result is in `RESULT.md`. Expected: L₂ = −4.77482114974644e−5 ± 6.81e−20, and the margin
    |L₂| − 4|L₄| − T₃ = +1.5242e−5 at (σ, τ) = (0.13, 0.6).
  - **These are at r = 16 exactly, which is not the level of the printed decimals (paper version 4, Corrections).**
- **The certificate used by Theorem 2 from version 4,** at exactly the printed decimals: `qsim/mn_melnikov/`
  `PREREG_PRINTED_LEVEL.md` (fixed before the run), code `mel_certP.py`, `t3_certP.py`, `g5_fullP.py`, reader
  `mel_readP.py` (self-test `mel_testP.py`). Run `zsh mel_runP_rerun.sh run` from that folder (about 7.8 h on one
  core). Expected last lines: `MEL READING PRINTED LEVEL: CERTIFIED-NONDEGENERATE (margin [1.5242205e-5 +/- 3.47e-13])`
  and every `GATE …: PASS` in `printed/counted.read`. **Gate G3 cannot be rerun from the record** (it needs an outside
  float implementation; release notes), so a rerun reads NOT CERTIFIED on G3 alone; compare everything else with
  `printed/`. Write-up: `RESULT_PRINTED_LEVEL.md`.
- **λ₀, κ², F_t, t′(0) (Appendix A, item 4):** `python -I qsim/mn_melnikov/lam0_printed.py`, seconds; expected
  output `lam0_printed.out`.
- **The small-β argument (Appendix A) and the entropy step (Appendix B)** are in the paper itself; Step A's (H2)
  line about r_u = 16 is corrected by an appended note in `S/STEP_A_MELNIKOV_GLUE.md`.

## 6. What to look at first if you doubt something
- **The integrator:** CAPD is the single validated integrator here (no second integrator has been run).
- **The section crossing rule** and the domain checks: `S/capd/s2_main.cpp`, functions `pass` and `mn_domain`.
- **The NaN rule** (every enclosure checked finite): A12.9 in `S/PREREG.md`, and the v4 rerun, which is identical.
- **The thin Melnikov margin:** T₃ uses 68% of |L₂| at the one closing point.
