#!/bin/zsh
# Option 0 runner (OPTION0_PREREG.md). One core, sequential: c0 reproduction, then the 7 registered points in the
# registered order, then the Tier-1 re-check and the plants. Launch ONLY through tools/guarded_launch.sh (detached,
# nice 10), naming the binary so the guard verifies its build stamp:
#   tools/guarded_launch.sh --head H --cwd qsim/mn_homoclinic_spike --detach ... -- zsh o0_run.sh capd/o0_main
# Each new process waits on tools/load_gate.sh (the office-hours rule). No watchdog, no caps. Pause-only:
# `touch o0/PAUSE` holds the runner before its next point; removing the file resumes it. Never edit this file while
# it runs (fleet rule): copy, edit and relaunch instead. Claude Opus 5.5 (Quantum), 2026-11-30.
emulate -L zsh
S=${0:A:h}; PY=/Users/sumit/Github/quantum/sims/.venv/bin/python; LG=${S:h:h}/tools/load_gate.sh
[[ ${1:A} == $S/capd/o0_main ]] || { echo "o0_run.sh: the binary argument must be capd/o0_main"; exit 7; }
cd $S; mkdir -p o0
hold() { if [[ -f o0/PAUSE ]]; then echo "PAUSED before $1 $(date '+%F %T')"; while [[ -f o0/PAUSE ]]; do sleep 60; done; echo "RESUMED $(date '+%F %T')"; fi; }
echo "== c0 $(date '+%F %T')"
zsh $LG 1 -- $PY -I o0run.py repro || { echo "c0 NOT REPRODUCED: STOP, as registered $(date '+%F %T')"; exit 4; }
for lab in p1e-3 m1e-3 p3e-3 m3e-3 p1e-2 m1e-2 m3e-2; do
  hold $lab
  echo "== $lab $(date '+%F %T')"
  zsh $LG 1 -- $PY -I o0run.py point $lab
done
echo "== tier1 $(date '+%F %T')"
$PY -I o0_tier1.py run > o0/tier1_run.out 2>&1; echo "tier1 run rc $?"
$PY -I o0_tier1.py mustfail > o0/tier1_mustfail.out 2>&1; echo "tier1 mustfail rc $?"
echo "ALL DONE $(date '+%F %T')"
