#!/bin/zsh
# Route 3 option 1 (ROUTE3_D0_PREREG.md, amendment O1): controls, K-v8, Stage A (w 1e-2), then ONE Stage B branch, all
# SEQUENTIAL on 1 core; readings by o1_read.py. Outputs capd/dev_out/o1/. No watchdog, no caps: a pass ends only on its
# own. START GATE before each pass (waits, never kills): summed niced CPU % (the fleet without O1) <= L (O1 is a priority
# slot and may put the fleet ~100 over L; the Bridge, 2026-12-02 10:25), with L read AT EACH CHECK from the
# untracked file <repo>/scratch/fleet_core_limit (one integer, CPU %). A missing or non-integer file means WAIT. Quantum
# writes the value the Bridge relays (the Bridge, 2026-12-02: no clock rule in the harness).
# SPEND / FLEET (inform only, never a stop): a TALLY + FLEET line every 30 min and at each pass end (tally = 19.94 before
# O1 + O1's wall, 1 core); ONE "INFORM" line when O1's wall passes 2 x its registered estimate (19 h, so 38 h); ONE
# "INFORM" line per value of L if the fleet's niced total exceeds L while an O1 pass runs. A watcher relays INFORM lines.
# A control FAIL or a K-v8 FAIL prints PAUSE and starts no further pass (the Bridge is asked).
# RESUME (the Bridge's gate change, 10:25): zsh o1_run.sh capd/d0_main --resume-v8 PRIOR_H skips Stage 0 only if
# dev_out/o1/o1_controls.read holds "O1 CONTROLS PASS"; PRIOR_H (the earlier harness's wall, h) is added to O1 wall, so the
# tally and the 2x INFORM count all of O1.
# Launch ONLY through tools/guarded_launch.sh, naming the stamped binary:  zsh o1_run.sh capd/d0_main
emulate -L zsh
zmodload zsh/datetime
S=${0:A:h}
[[ ${1:A} == $S/capd/d0_main ]] || { echo "usage: o1_run.sh capd/d0_main [--resume-v8 PRIOR_H]"; exit 7; }
RESUME=0; PRIOR_H=0
if [[ $2 == --resume-v8 ]]; then [[ $3 == <->.<-> || $3 == <-> ]] || { echo "PRIOR_H must be a number"; exit 7; }; RESUME=1; PRIOR_H=$3; fi
cd $S/capd; O=dev_out/o1; mkdir -p $O; PY=${S:h:h}/sims/.venv/bin/python3
TALLY0=19.94; EST_H=19.0; EVERY=1800; T0=$EPOCHREALTIME; last=$EPOCHSECONDS; informed=0; finformed=0
LIMF=${S:h:h}/scratch/fleet_core_limit
lim() { local v=""; [[ -r $LIMF ]] && v=$(tr -d ' \t\r\n' < $LIMF); [[ $v == <-> ]] && echo $v || echo NONE; }
niced() { ps -A -o %cpu=,nice= | awk '$2 > 0 {s += $1} END {printf "%.0f", s}'; }
gate() { local s L; while :; do s=$(niced); L=$(lim)
    [[ $L == NONE ]] && { echo "GATE $(date '+%F %T') L unreadable ($LIMF missing or not an integer) : WAIT 60 s"; sleep 60; continue; }
    (( s <= L )) && { echo "GATE $(date '+%F %T') niced ${s}% <= $L : GO"; return; }
    echo "GATE $(date '+%F %T') niced ${s}% > $L : WAIT 60 s"; sleep 60; done; }
hours() { awk -v b=$T0 -v c=$EPOCHREALTIME -v p=$PRIOR_H 'BEGIN{printf "%.2f", p + (c - b) / 3600}'; }
tally() { awk -v a=$TALLY0 -v h=$(hours) 'BEGIN{printf "%.2f", a + h}'; }
pass() { local name=$1 mode=$2 spec=$3; gate; rm -f $O/o1_$name.rc; echo "== $name $(date '+%F %T') d0_main $mode $spec"
  ( ./d0_main $mode $spec > $O/o1_$name.out 2>&1; echo $? > $O/o1_$name.rc ) &
  local child=$!; echo "$name child PID $child"
  while kill -0 $child 2>/dev/null; do   # signal 0 = existence probe only; nothing is ever sent to a run
    sleep 30
    if (( EPOCHSECONDS - last >= EVERY )); then last=$EPOCHSECONDS
      echo "TALLY $(date '+%F %T') O1 wall $(hours) h ; CORE-H TALLY = $(tally) ; FLEET niced $(niced)% limit $(lim)"; fi
    if (( ! informed )) && awk -v h=$(hours) -v e=$EST_H 'BEGIN{exit !(h > 2 * e)}'; then informed=1
      echo "INFORM $(date '+%F %T') O1 wall $(hours) h passed 2x its registered estimate ($EST_H h); CORE-H TALLY $(tally); carrying on (inform only, never a stop)"; fi
    local L=$(lim) n=$(niced)
    if [[ $L != NONE && $L != $finformed ]] && (( n > L )); then finformed=$L
      echo "INFORM $(date '+%F %T') FLEET niced ${n}% > L $L while O1 pass $name runs (inform only; the pass is not stopped)"; fi
  done
  wait $child 2>/dev/null; echo "rc $name $(cat $O/o1_$name.rc 2>/dev/null || echo '?') $(date '+%F %T') ; O1 wall $(hours) h ; CORE-H TALLY = $(tally)"; }
# ---- Stage 0: controls
if (( RESUME )); then
  grep -q '^O1 CONTROLS PASS' $O/o1_controls.read 2>/dev/null || { echo "RESUME refused: $O/o1_controls.read has no O1 CONTROLS PASS"; exit 7; }
  echo "RESUME $(date '+%F %T') from K-v8 (controls PASS in $O/o1_controls.read); prior O1 wall $PRIOR_H h ; CORE-H TALLY = $(tally)"
else
pass kp diag0 d0_specs/d3_c0_pped2.spec
pass k1 kepler d0_specs/o1_k1.spec
pass k1p kepler d0_specs/o1_k1p.spec
pass k2 coverplant d0_specs/k2_coverplant_w1e-2.spec
pass k3p nanplant d0_specs/o1_k3p.spec
pass kr diag d0_specs/d2_w1e-4.spec
$PY -I $S/o1_read.py controls $O dev_out/d3/d3_c0_pped2.out dev_out/d2/d2_w4.out | tee $O/o1_controls.read
grep -q '^O1 CONTROLS PASS' $O/o1_controls.read || { echo "PAUSE $(date '+%F %T'): a control FAILED; no further pass; waits for the Bridge ; CORE-H TALLY = $(tally)"; exit 0; }
fi
# ---- Stage 1: K-v8
pass v8 v8 d0_specs/o1_v8.spec
grep '^KV8' $O/o1_v8.out
grep -q '^KV8 READING PASS' $O/o1_v8.out || { echo "PAUSE $(date '+%F %T'): K-v8 FAILED; no further pass; waits for the Bridge ; CORE-H TALLY = $(tally)"; exit 0; }
# ---- Stage A (w 1e-2)
pass A mn d0_specs/o1_A_w1e-2.spec
$PY -I $S/o1_read.py stage $O/o1_A.out $O/o1_v8.out $O/o1_kr.out 1e-2 | tee $O/o1_A.read
echo "CHECKIN $(date '+%F %T') Stage A done ; CORE-H TALLY = $(tally)"
# ---- Stage B: exactly one branch
if grep -q 'MEETS' $O/o1_A.read; then B=B1; spec=d0_specs/o1_B1_w3e-2.spec; wB=3e-2
else B=B2; spec=d0_specs/o1_B2_w1e-3.spec; wB=1e-3; fi
echo "BRANCH $B (Stage A: $(cut -c1-60 $O/o1_A.read))"
pass $B mn $spec
$PY -I $S/o1_read.py stage $O/o1_$B.out $O/o1_v8.out $O/o1_kr.out $wB | tee $O/o1_$B.read
echo "O1 DONE $(date '+%F %T') ; O1 wall $(hours) h ; CORE-H TALLY = $(tally)"
