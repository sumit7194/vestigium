#!/bin/zsh
# Route 3 D2-W4 (ROUTE3_D0_PREREG.md, amendment D2-W4): the W4 pass (w = 1e-4) to the FULL T_stop, then the reading.
# DIAGNOSTIC ONLY, 1 core. Output capd/dev_out/d2/d2_w4.*. No watchdog, no caps: the pass ends only at T_stop or its own
# error. Before it, a load gate WAITS (never kills) until summed niced CPU % + 100 <= 900.
# SPEND (inform only, never a stop): every 30 min a "TALLY" line (tally before W4 18.96 + W4's wall so far, 1 core);
# when W4's wall passes 2 x its registered estimate (EST_H = 6.0 h, so 12.0 h) ONE "INFORM" line, and it carries on.
# The harness cannot message the Bridge itself: a watcher (tools/watch_new.sh on this log) relays the INFORM line.
# Launch ONLY through tools/guarded_launch.sh, naming the stamped binary:  zsh d2w4_run.sh capd/d0_main
emulate -L zsh
zmodload zsh/datetime
S=${0:A:h}
[[ ${1:A} == $S/capd/d0_main ]] || { echo "usage: d2w4_run.sh capd/d0_main"; exit 7; }
cd $S/capd; O=dev_out/d2; mkdir -p $O; PY=${S:h:h}/sims/.venv/bin/python3; T=375.63445076275184
TALLY0=18.96; EST_H=6.0; EVERY=1800
gate() {   # summed niced CPU % (ps, ni > 0) + 100 <= 900; wait, never kill
  local s; while :; do s=$(ps -A -o %cpu=,nice= | awk '$2 > 0 {s += $1} END {printf "%.0f", s}')
    (( s + 100 <= 900 )) && { echo "GATE $(date '+%F %T') niced ${s}% + 100 <= 900 : GO"; return; }
    echo "GATE $(date '+%F %T') niced ${s}% + 100 > 900 : WAIT 60 s"; sleep 60; done
}
tally() { awk -v a=$TALLY0 -v b=$t0 -v c=$EPOCHREALTIME 'BEGIN{printf "%.2f", a + (c - b) / 3600}'; }
hours() { awk -v b=$t0 -v c=$EPOCHREALTIME 'BEGIN{printf "%.2f", (c - b) / 3600}'; }
gate; t0=$EPOCHREALTIME; rm -f $O/d2_w4.rc
echo "== w4 $(date '+%F %T') d0_main diag d0_specs/d2_w1e-4.spec ; registered estimate $EST_H h, inform at 2x"
( ./d0_main diag d0_specs/d2_w1e-4.spec > $O/d2_w4.out 2>&1; echo $? > $O/d2_w4.rc ) &
child=$!; echo "w4 child PID $child"
last=$EPOCHSECONDS; informed=0
while kill -0 $child 2>/dev/null; do   # signal 0 = existence probe only; nothing is ever sent to the run
  sleep 60
  if (( EPOCHSECONDS - last >= EVERY )); then last=$EPOCHSECONDS
    echo "TALLY $(date '+%F %T') W4 wall $(hours) h ; CORE-H TALLY D0+D1+D2 = $(tally)"; fi
  if (( ! informed )) && awk -v h=$(hours) -v e=$EST_H 'BEGIN{exit !(h > 2 * e)}'; then informed=1
    echo "INFORM $(date '+%F %T') W4 wall $(hours) h passed 2x its registered estimate ($EST_H h); CORE-H TALLY $(tally); carrying on (inform only, never a stop)"; fi
done
wait $child 2>/dev/null; rc=$(cat $O/d2_w4.rc 2>/dev/null || echo "?")
echo "rc w4 $rc $(date '+%F %T') wall $(awk -v b=$t0 -v c=$EPOCHREALTIME 'BEGIN{printf "%.0f", c - b}') s ; CORE-H TALLY D0+D1+D2 = $(tally)"
$PY -I $S/d2w4_read.py $O/d2_w4.out $T | tee $O/d2_w4.read
echo "D2-W4 DONE $(date '+%F %T') ; CORE-H TALLY D0+D1+D2 = $(tally)"
