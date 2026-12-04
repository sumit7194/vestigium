#!/bin/zsh
# RERUN COPY of fr7_run.sh for readers of the public release (added at release time; the run used fr7_run.sh, byte-identical to its
# registration). Only two absolute paths differ: PY (default python3; set PY to a Python with python-flint 0.9.0, mpmath 1.3.0)
# and LIMF, the load-gate file (default <repo>/scratch/fleet_core_limit). The gate WAITS while that file is missing: create it with
# one integer, e.g.  mkdir -p scratch && echo 1000 > scratch/fleet_core_limit  , or set LIMF to such a file.
# First-return check, the seven other beta (FIRST_RETURN_PREREG.md section 9): per beta P1, its reading, then nine boxes; SEQUENTIAL, 1 core. No caps.
# START GATE before each box (waits, never kills): summed niced CPU % + 100 <= the integer in the fleet's scratch/fleet_core_limit;
# missing or non-integer = WAIT. INFORM once at 6.0 h wall (never a stop). Launch ONLY through tools/guarded_launch.sh:
#   zsh fr7_run.sh ../capd/first_return
emulate -L zsh
zmodload zsh/datetime
S=${0:A:h}; [[ ${1:A} == ${S:h}/capd/first_return ]] || { echo "usage: fr7_run.sh ../capd/first_return"; exit 7; }
BIN=${1:A}; PY=${PY:-python3}; LIMF=${LIMF:-${0:A:h}/../../../scratch/fleet_core_limit}
cd $S; O=out7; mkdir -p $O; T0=$EPOCHREALTIME; informed=0
hours() { awk -v b=$T0 -v c=$EPOCHREALTIME 'BEGIN{printf "%.3f", (c - b) / 3600}'; }
lim() { local v=""; [[ -r $LIMF ]] && v=$(tr -d ' \t\r\n' < $LIMF); [[ $v == <-> ]] && echo $v || echo NONE; }
niced() { ps -A -o %cpu=,nice= | awk '$2 > 0 {s += $1} END {printf "%.0f", s}'; }
gate() { local s L; while [[ -f $O/PAUSE ]]; do echo "PAUSED $(date '+%F %T') (out7/PAUSE exists) : WAIT 60 s"; sleep 60; done
  while :; do [[ -f $O/PAUSE ]] && { echo "PAUSED $(date '+%F %T') (out7/PAUSE exists) : WAIT 60 s"; sleep 60; continue; }; s=$(niced); L=$(lim)
    [[ $L == NONE ]] && { echo "GATE $(date '+%F %T') limit unreadable : WAIT 60 s"; sleep 60; continue; }
    (( s + 100 <= L )) && { echo "GATE $(date '+%F %T') niced ${s}% + 100 <= $L : GO"; return; }
    echo "GATE $(date '+%F %T') niced ${s}% + 100 > $L : WAIT 60 s"; sleep 60; done; }
run() { local lab=$1 n=$2 rss=0 r; gate; mkdir -p $O/$lab; echo "== $lab $n $(date '+%F %T')"
  ( $BIN specs7/$lab/$n.spec > $O/$lab/$n.out 2>&1 ) & local c=$!; echo "$lab $n PID $c"
  while kill -0 $c 2>/dev/null; do sleep 5; r=$(ps -o rss= -p $c 2>/dev/null | tr -d ' '); [[ $r == <-> ]] && (( r > rss )) && rss=$r   # signal 0: existence probe only
    if (( ! informed )) && awk -v h=$(hours) 'BEGIN{exit !(h > 6.0)}'; then informed=1; echo "INFORM $(date '+%F %T') wall $(hours) h passed 6.0 h; carrying on (inform only)"; fi; done
  wait $c; echo "rc $lab $n $? $(date '+%F %T') wall $(hours) h maxrss ${rss} KB"; }
stop() { echo "STOPPED $(date '+%F %T'): $1; no further run; waits for the Bridge"; exit 0; }
for lab in p1e-3 m1e-3 p3e-3 m3e-3 p1e-2 m1e-2 m3e-2; do
  run $lab p1; $PY -I fr7_read.py plant $lab $O/$lab/p1.out || stop "$lab p1 not refused as named"
  for n in cone ball1 ball2 ball3 ball4 ball5 ball6 ball7 ball8; do run $lab $n; $PY -I fr7_read.py box $lab $n $O/$lab/$n.out || stop "$lab $n not CLEAR"; done
  $PY -I fr7_read.py lab $lab $O > $O/$lab.read; tail -1 $O/$lab.read; grep -q 'READING PASS' $O/$lab.read || stop "$lab reading not PASS"
done
$PY -I fr7_read.py all $O > $O/all.read; tail -1 $O/all.read
echo "FR7 DONE $(date '+%F %T') wall $(hours) h"
