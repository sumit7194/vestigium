# RESULT: the certified Melnikov computation at the PRINTED level, run 2026-12-03/04
Registration PREREG_PRINTED_LEVEL.md (87979c6, section 7 with the code in 8cfe947). Run from 8cfe947 on a clean tree by tools/guarded_launch.sh, 1 core, nice 10, 2026-12-03 19:33:32 to 2026-12-04 03:20:29, not interrupted, no pass skipped. LOCAL branch, not pushed. AI-assisted (Claude).

## 1. Reading (printed/counted.read, verbatim)
"MEL READING PRINTED LEVEL: CERTIFIED-NONDEGENERATE (margin [1.5242205e-5 +/- 3.47e-13])"

All 23 gate lines read PASS (printed/counted.read). Before the counted run, in order (printed/mel_run.log):
- "P1 REFUSED AS NAMED (failed clauses ['Z_contains_0', 'dR_contains_0', 'deflation_remainders_contain_0'])"
- "KOLD PASS (G1, G2, G3, G5, L2_beta, L4_beta reproduce CHECKS.json, timings aside)"
- "P2 comparison FIRED (|L2_plant - L2_old| > 1e-17 for every pair) ; |diff| [6.45945e-12 +/- 2.02e-18]"
- P2b: rc 0 (reported, not gated). Its level gate reads False, as P2's does.

## 2. What it certifies
At (M, a) = (5, 3) and exactly E_p = 0.93528150456799871854, L_p = 12.972532035607280691 (the strings in paper/mn_chaos.tex):
- the unstable spherical orbit in the Krawczyk box: r_u − 16 = −2.5548795375488073e-19, z_m − 1/2 = −3.9276455189885891e-20, Q = 56.37733827951502220790..., R'' = 123.654... > 0;
- L2 in [-4.77482114974644e-5 ± 6.81e-20], L4 in [-5.31274262510e-10 ± 7.42e-22], T3 ≤ 3.2503881055e-5 (rounded up);
- |L2| − 4|L4| − T3 ≥ 1.52422e-5 (rounded down) > 0: the nondegeneracy of Theorem 2 at the printed level, to first order in β.
It says nothing at finite β, and nothing about any other level.

| | exact level (published) | printed level |
|---|---|---|
| L2 | [-4.77482114974644e-5 ± 6.81e-20] | [-4.77482114974644e-5 ± 6.81e-20] |
| L4 | [-5.31274262510e-10 ± 7.42e-22] | [-5.31274262510e-10 ± 7.42e-22] |
| T3 (0.13, 0.6) | 3.25038810119e-5 | 3.25038810541e-5 |
| margin | 1.524220539e-5 | 1.524220535e-5 |

## 3. Limits, stated plainly
- **The comparison gate is loose.** Its bar is 1e-17; the two levels differ by 9.2e-22 in E and 3.1e-19 in L. P2 shows that the gate refuses a shift of 9.4e-10 in E. By the slope below it would refuse E shifts above about 1.45e-15 (INFERRED, linear). It does not test the mismatch itself.
- **The slope line is uninformative.** Predicted L2 shift [-4.8865e-24 ± 2.49e-29]; observed [± 1.37e-19]. "agrees within the radii" holds because the enclosure is about 28,000 times wider than the shift. It is not evidence that the shift is −4.9e-24. Slopes: S_E = −0.00690643 ± 4.77e-9, S_L = 4.6891e-6 ± 5.75e-11, finite differences at relative step 1e-9, second-order error not enclosed.
- **What pins the level is G1p**, not the comparison: the TeX strings, the Krawczyk step and the |r_u − 16|, |z_m − 1/2| clauses.
- **T3 moved by 1.3e-9 relative** between the two levels, much more than the level shift. T3 is an upper bound from adaptive complex integration (its core integral is enclosed only to about 1%), so a small change of input balls can move it this much. I have not investigated the cause (INFERRED). The bar was 1e-6.
- **"No copy of the decimals is in the code" is true of mel_certP.py only.** The slope reader in mel_readP.py has E_p and L_p typed as exact rationals. That path is reported only and gates nothing.
- **One T3 point.** (0.13, 0.6) was fixed in the registration as the one point of the old 16-point grid that closed; one counted point is enough under the published pass rule. No other point was run at the printed level.
- The gates and the T3 bound are the published ones; a fault common to both levels' code would pass here. K-old shows that the new code reproduces the published numbers in exact mode, for G1, G2, G3, G5, L2 and L4 only; L1 and the Kerr and sabotage controls were not repeated in exact mode.
- An independent root find (mpmath at 60 digits, not part of the run) gives r_u − 16 = −2.5548795375488073e-19, z_m − 1/2 = −3.92764551898858911e-20 and Q = 56.37733827951502220790073, agreeing with the certified values. It checks the level only, not L2, L4 or T3.
- No one but the author has read the run's code at the bytes run, beyond the Bridge's read of the registration and the code diff.

## 4. Checks after the run
Tree at 8cfe947 with only printed/ untracked; registration and code hashes as registered (PREREG 9e4575312c91, mel_certP 483352ae19ae, t3_certP 613c22ae0be4, g5_fullP 3b2595eec2ab, mel_readP 33bb60319b56, mel_testP debc98444f9b, mel_runP 08cb00f5e701, mel_gen f0dd82282329). All 11 rc files are 0. Reader modes p1, kold, plant, slope and counted re-run on the files: each output byte-identical to the run's. Margin recomputed from the printed balls in mpmath: 1.5242205346e-5 (lower).
Elapsed time of the passes, from their own totals (wall, not CPU): 7.77 h on 1 core, against 7.3 planned (the machine was shared); harness wall 7.782 h. The INFORM at 14.6 h was not reached.

## 5. What this leaves
The text for the two outcomes (draft 5) and any publication decision. Nothing here is pushed or sent out.

## 6. Addendum, 2026-12-04: the cause of the T3 shift (arithmetic on the two T3 records; nothing run)
Section 3 says the cause was not investigated. It has now been traced, from T3.json and printed/T3_printed.json alone.
- T3 moves only through C (q changes by 7.7e-21 relative). C² = (2/κ)(I_core.upper + I_tail.upper), and C moved by 1.29783e-9 relative (T3 by the same).
- The tail moved by 5.9194188e-9 relative, which equals (Fmax ratio)² − 1. Fmax went from 966.65671443939208984375 to 966.65671730041503906250, a step of exactly 3 · 2⁻²⁰. Both are integers below 2³⁰ times 2⁻²⁰ (1013613031 and 1013613034), that is, values of a 30-bit magnitude, which is the precision Arb gives its ball radii.
- The core upper bound, solved back from C, moved by 2.8312e-7 = 38.00 · 2⁻²⁷. The tail gives 89.0% of the change in I_core + I_tail, the core 11.0%.
- So both parts sit on the grid of Arb's 30-bit radii. INFERRED: the level change of 3e-19 changed some low bits, and the upward rounding of wide-box radii moved the upper bounds by a few units. The intermediate boxes are not in the logs, so this step is not proved.
- It is not a sign of an error in the level: an upper bound is valid at any of these values. The dominant fact is that T3 is a rounded-up bound, with a grain of about 1e-9.
- The sentence in section 3, "I have not investigated the cause (INFERRED)", is superseded by this section.

## 7. Correction, 2026-12-04 (append-only)
Section 3 says T3 "is an upper bound from adaptive complex integration" and that a small change of input balls "can move it this much", as the reason for its shift. That reason is not supported: the T3 integration used the same number of evaluations at both levels (48344048), so the subdivision did not change. The cause traced in section 6 stands, and section 3's sentence is withdrawn. Nothing else changes.
