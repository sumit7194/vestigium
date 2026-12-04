#!/bin/zsh
# RERUN COPY of mel_runP.sh for readers of the public release (added at release time; the run used mel_runP.sh, byte-identical to its
# registration). Only two absolute paths differ: PY (default python3; set PY to a Python with python-flint 0.9.0, mpmath 1.3.0)
# and LIMF, the load-gate file (default <repo>/scratch/fleet_core_limit). The gate WAITS while that file is missing: create it with
# one integer, e.g.  mkdir -p scratch && echo 1000 > scratch/fleet_core_limit  , or set LIMF to such a file.
# Printed-level Melnikov certificate (PREREG_PRINTED_LEVEL.md). SEQUENTIAL, 1 core, outputs in printed/. No caps, no watchdog: a pass ends only on its own.
# START GATE before each pass (waits, never kills): summed niced CPU % + 100 <= the integer in scratch/fleet_core_limit; missing or non-integer = WAIT.
# Resume: a pass whose printed/NAME.rc is 0 is skipped on a relaunch; an interrupted pass reruns whole.
# printed/PAUSE holds the harness before its next pass. INFORM once at 2 x the registered estimate (never a stop).
# STOPPED (no further pass, waits for the Bridge): self-test, P1 or K-old not as registered, or the P2 plant not fired.
# Launch ONLY through tools/guarded_launch.sh:   zsh mel_runP.sh run
emulate -L zsh
zmodload zsh/datetime
setopt no_bg_nice
S=${0:A:h}; [[ $1 == run ]] || { echo "usage: mel_runP.sh run"; exit 7; }
cd $S; O=printed; mkdir -p $O; PY=${PY:-python3}; LIMF=${LIMF:-$S/../../scratch/fleet_core_limit}
EST_H=7.3; T0=$EPOCHREALTIME; informed=0
hours() { awk -v b=$T0 -v c=$EPOCHREALTIME 'BEGIN{printf "%.3f", (c - b) / 3600}'; }
lim() { local v=""; [[ -r $LIMF ]] && v=$(tr -d ' \t\r\n' < $LIMF); [[ $v == <-> ]] && echo $v || echo NONE; }
niced() { ps -A -o %cpu=,nice= | awk '$2 > 0 {s += $1} END {printf "%.0f", s}'; }
gate() { local s L; while :; do [[ -f $O/PAUSE ]] && { echo "PAUSED $(date '+%F %T') ($O/PAUSE exists) : WAIT 60 s"; sleep 60; continue; }; s=$(niced); L=$(lim)
    [[ $L == NONE ]] && { echo "GATE $(date '+%F %T') limit unreadable : WAIT 60 s"; sleep 60; continue; }
    (( s + 100 <= L )) && { echo "GATE $(date '+%F %T') niced ${s}% + 100 <= $L : GO"; return; }
    echo "GATE $(date '+%F %T') niced ${s}% + 100 > $L : WAIT 60 s"; sleep 60; done; }
pass() { local name=$1 r rss=0; shift; [[ -f $O/$name.rc && $(<$O/$name.rc) == 0 ]] && { echo "SKIP $name (rc 0 on file, an earlier launch)"; return 0; }; gate; echo "== $name $(date '+%F %T')"
  ( $PY -u "$@" > $O/$name.out 2>&1 ) & local c=$!; echo "$name PID $c"
  while kill -0 $c 2>/dev/null; do sleep 5; r=$(ps -o rss= -p $c 2>/dev/null | tr -d ' '); [[ $r == <-> ]] && (( r > rss )) && rss=$r   # signal 0: existence probe only
    if (( ! informed )) && awk -v h=$(hours) -v e=$EST_H 'BEGIN{exit !(h > 2 * e)}'; then informed=1; echo "INFORM $(date '+%F %T') wall $(hours) h passed 2x the registered estimate ($EST_H h); carrying on (inform only)"; fi; done
  wait $c; rc=$?; echo $rc > $O/$name.rc; echo "rc $name $rc $(date '+%F %T') wall $(hours) h maxrss ${rss} KB"; return $rc; }
stop() { echo "STOPPED $(date '+%F %T'): $1; no further pass; waits for the Bridge"; exit 0; }
pass selftest -I mel_testP.py || stop "self-test"
grep -q 'SELFTEST PASS' $O/selftest.out || stop "self-test text"
# P1: the old constants at the printed decimals must be refused by the gate
pass p1 mel_certP.py --only gates --level p1 --out $O/CHECKS_p1.json || stop "p1 rc"
$PY -I mel_readP.py p1 $O/CHECKS_p1.json | tee $O/p1.read; [[ ${pipestatus[1]} == 0 ]] || stop "P1 not refused as named"
# K-old: the new code in exact mode must reproduce CHECKS.json
pass kold_L2 mel_certP.py --only L2only --level exact --out $O/CHECKS_kold.json || stop "K-old L2 rc"
pass kold_L4 mel_certP.py --only L4 --level exact --out $O/CHECKS_kold.json || stop "K-old L4 rc"
$PY -I mel_readP.py kold $O/CHECKS_kold.json CHECKS.json | tee $O/kold.read; [[ ${pipestatus[1]} == 0 ]] || stop "K-old does not reproduce CHECKS.json"
# P2, P2b: shifted levels, L2 only; P2 must fire the comparison
pass p2 mel_certP.py --only L2only --level p2 --out $O/CHECKS_p2.json || stop "p2 rc"
$PY -I mel_readP.py plant $O/CHECKS_p2.json CHECKS.json | tee $O/p2.read; [[ ${pipestatus[1]} == 0 ]] || stop "P2 not fired"
pass p2b mel_certP.py --only L2only --level p2b --out $O/CHECKS_p2b.json || stop "p2b rc"
# the counted run
pass L2 mel_certP.py --only L2 --level printed --out $O/CHECKS_printed.json || stop "L2 rc"
grep -q '"gates_ok": false' $O/CHECKS_printed.json && stop "a level gate failed in the counted run"
pass controls mel_certP.py --only controls --level printed --out $O/CHECKS_printed.json || stop "controls rc"
pass L4 mel_certP.py --only L4 --level printed --out $O/CHECKS_printed.json || stop "L4 rc"
pass g5full g5_fullP.py $O/CHECKS_printed.json || stop "g5full rc"
pass T3 t3_certP.py --set one --level printed --checks $O/CHECKS_printed.json --out $O/T3_printed.json || stop "T3 rc"
$PY -I mel_readP.py slope $O/CHECKS_printed.json $O/CHECKS_p2.json $O/CHECKS_p2b.json CHECKS.json | tee $O/slope.read
$PY -I mel_readP.py counted $O/CHECKS_printed.json $O/T3_printed.json CHECKS.json T3.json | tee $O/counted.read
echo "MEL DONE $(date '+%F %T') wall $(hours) h"
