#!/bin/zsh
# RERUN COPY of fr_run.sh for readers of the public release (added at release time; the run used fr_run.sh, byte-identical to its
# registration). Only two absolute paths differ: PY (default python3; set PY to a Python with python-flint 0.9.0, mpmath 1.3.0)
# and LIMF, the load-gate file (default <repo>/scratch/fleet_core_limit). The gate WAITS while that file is missing: create it with
# one integer, e.g.  mkdir -p scratch && echo 1000 > scratch/fleet_core_limit  , or set LIMF to such a file.
# First-return check (FIRST_RETURN_PREREG.md): plants, their reading, then the nine boxes, SEQUENTIAL on 1 core. No watchdog, no caps.
# START GATE before each box (waits, never kills): summed niced CPU % + 100 <= the integer in the fleet's scratch/fleet_core_limit;
# missing or non-integer = WAIT. INFORM once at 1.0 h wall (never a stop). Launch ONLY through tools/guarded_launch.sh:
#   zsh fr_run.sh ../capd/first_return
emulate -L zsh
zmodload zsh/datetime
S=${0:A:h}; [[ ${1:A} == ${S:h}/capd/first_return ]] || { echo "usage: fr_run.sh ../capd/first_return"; exit 7; }
BIN=${1:A}; PY=${PY:-python3}; LIMF=${LIMF:-${0:A:h}/../../../scratch/fleet_core_limit}
cd $S; O=out; mkdir -p $O; T0=$EPOCHREALTIME; informed=0
hours() { awk -v b=$T0 -v c=$EPOCHREALTIME 'BEGIN{printf "%.3f", (c - b) / 3600}'; }
lim() { local v=""; [[ -r $LIMF ]] && v=$(tr -d ' \t\r\n' < $LIMF); [[ $v == <-> ]] && echo $v || echo NONE; }
niced() { ps -A -o %cpu=,nice= | awk '$2 > 0 {s += $1} END {printf "%.0f", s}'; }
gate() { local s L; while :; do s=$(niced); L=$(lim)
    [[ $L == NONE ]] && { echo "GATE $(date '+%F %T') limit unreadable : WAIT 60 s"; sleep 60; continue; }
    (( s + 100 <= L )) && { echo "GATE $(date '+%F %T') niced ${s}% + 100 <= $L : GO"; return; }
    echo "GATE $(date '+%F %T') niced ${s}% + 100 > $L : WAIT 60 s"; sleep 60; done; }
run() { local n=$1 rss=0 r; gate; echo "== $n $(date '+%F %T')"
  ( $BIN specs/$n.spec > $O/$n.out 2>&1 ) & local c=$!; echo "$n PID $c"
  while kill -0 $c 2>/dev/null; do sleep 5; r=$(ps -o rss= -p $c 2>/dev/null | tr -d ' '); [[ $r == <-> ]] && (( r > rss )) && rss=$r   # signal 0: existence probe only
    if (( ! informed )) && awk -v h=$(hours) 'BEGIN{exit !(h > 1.0)}'; then informed=1; echo "INFORM $(date '+%F %T') wall $(hours) h passed 1.0 h; carrying on (inform only)"; fi; done
  wait $c; echo "rc $n $? $(date '+%F %T') wall $(hours) h maxrss ${rss} KB"; }
for n in p1 p2; do run $n; done
$PY -I fr_read.py plants $O/p1.out $O/p2.out | tee $O/plants.read
grep -q '^FR PLANTS PASS' $O/plants.read || { echo "PAUSE $(date '+%F %T'): a plant was not refused as named; no target runs; waits for the Bridge"; exit 0; }
for n in cone ball1 ball2 ball3 ball4 ball5 ball6 ball7 ball8; do run $n; $PY -I fr_read.py box $n $O/$n.out; done
$PY -I fr_read.py all $O | tee $O/all.read
echo "FR DONE $(date '+%F %T') wall $(hours) h"
