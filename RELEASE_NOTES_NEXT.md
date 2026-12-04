# vestigium [TAG]: the Manko–Novikov paper, version 4 (corrections; computer-assisted proofs; AI-assisted)

**DOI:** this version's DOI is shown on its Zenodo record (a release cannot contain its own DOI). Concept DOI, all
versions: [10.5281/zenodo.24602463](https://doi.org/10.5281/zenodo.24602463). The previous version is v2026.12.01,
doi:10.5281/zenodo.24706058; its notes (RELEASE_NOTES_v2026.12.01.md) and those of v2026.11.28 still apply.
This file is renamed RELEASE_NOTES_[TAG].md when the tag is made.

## What this release is for
It holds the code and outputs behind version 4 of the paper (paper/mn_chaos.tex and .pdf). Version 4 corrects
versions 1 to 3; its section "Corrections to versions 1 to 3" lists what was wrong, what is unaffected and what is
weaker. Two computations are new in this release.

### 1. The return map is the first return (paper, Section 6)
- At the eight values β = 1/1000, −1/1000, 3/1000, −3/1000, 1/100, −1/100, 3/100, −3/100, and at no other value: for
  each of the nine boxes of the proof, no orbit has a zero of y with ẏ ≥ 0 before the stated time. All 72 boxes clear.
- Files: qsim/mn_homoclinic_spike/first_return/ (FIRST_RETURN_PREREG.md, the registration; RESULT.md; the readers
  fr_read.py, fr7_read.py and their self-tests; specs, specs7; out/, out7/), and the program
  qsim/mn_homoclinic_spike/capd/first_return.cpp.
- Rerun: build first_return.cpp as in the referee guide (§0), then `zsh fr_run_rerun.sh ../capd/first_return`
  (β = 3/100) and `zsh fr7_run_rerun.sh ../capd/first_return` (the seven others). See "Paths" below.

### 2. The Melnikov certificate at the printed decimals (paper, Section 7 and Appendix A)
- The earlier certificate (qsim/mn_melnikov/RESULT.md) was at the level where r = 16 is exactly a double root, which
  differs from the decimals printed in the paper by less than 9.21e−22 in E and 3.14e−19 in L. It is recomputed at
  exactly the printed decimals. Reading: CERTIFIED-NONDEGENERATE, margin |L₂| − 4|L₄| − T₃ ≥ 1.52422e−5.
- Files: qsim/mn_melnikov/PREREG_PRINTED_LEVEL.md (the registration), mel_certP.py, t3_certP.py, g5_fullP.py, the
  reader mel_readP.py and its self-test mel_testP.py, the harness mel_runP.sh, the outputs printed/, and
  RESULT_PRINTED_LEVEL.md (sections 6 and 7 are later appended corrections; nothing was edited).
- lam0_printed.py (with lam0_printed.out): λ₀, κ², F_t and t′(0) at both levels, from the certified balls (Appendix A,
  item 4).
- Rerun: `zsh mel_runP_rerun.sh run`, from qsim/mn_melnikov/.

## Gate G3 cannot be rerun from this release, and why
mel_certP.py (like mel_cert.py of the earlier release) has a gate G3 that compares its field values with a separate
floating-point implementation kept outside this repository, loaded from an absolute path. That implementation imports
further code of the same outside project, which is not part of this release. So **a rerun from this release fails G3,
and the registered reading then says NOT CERTIFIED**. Every other gate, and every number, can be rerun and compared
with printed/. G3's recorded result is in printed/CHECKS_printed.json (worst relative difference 5.702011077416562e−14,
PASS), and at the shifted plant levels it fails, as it must. The file mel_certP.py is kept as run (its hash is in the
registration).

## Paths
The run scripts mel_runP.sh, fr_run.sh and fr7_run.sh are kept byte-identical to what ran (their hashes are in the
registrations). They contain two absolute paths of the author's machine (the Python interpreter and a load-gate file).
The copies *_rerun.sh differ only in those two lines and say how to set them. The certificate code reads the paper's
decimals from paper/mn_chaos.tex at run time; version 4 keeps that display exactly as in version 3.

## Glossary of internal names in the records
The registrations, results and commit messages are kept unedited. They use these names:
- **the Bridge**: the AI session that coordinated the work and relayed the author's decisions ("the Bridge's GO",
  "read by the Bridge"). It is not a person.
- **Quantum**: the AI session that wrote and ran this code (in commit messages and file headers).
- **DeepStrain**: another AI session, working on a different project, that shared the computer; "giving way to
  DeepStrain" means a pause to free CPU.
- **Claude Opus 5.5** and other model names in commit messages: the AI model of the session that made the commit.
  Documents for readers name model families only: Claude (Anthropic) and Gemini (Google).
- **non-author read, cold read, reader**: a check by a separate AI session, not human peer review.
- **registered, PREREG**: decision rules and expected outcomes written and committed before the computation.
- **plant, P1, P2, P2b**: a deliberately wrong input that a gate must refuse, run before the real computation.
- **K-old**: a run of the new code at the earlier level, which must reproduce the earlier certificate.
- **INFORM, PAUSE, GATE, core-h, the fleet**: operational lines of the harnesses (load gate on a shared computer;
  informational notes that never stop a run); they carry no mathematical content.

## Not in this release
Unrelated exploratory work in the repository, and work in progress on other questions, is not part of these
results; the paper's referee guide lists the files that are.

## AI assistance
This work was carried out with substantial assistance from AI systems, Claude (Anthropic) and Gemini (Google), under
the repository owner's direction. All checks described as independent were done by separate AI sessions or systems,
not by human peer review. No external expert has yet read the proofs.
