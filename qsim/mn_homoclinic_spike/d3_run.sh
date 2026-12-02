#!/bin/zsh
# Route 3 D3 check 3 (ROUTE3_D0_PREREG.md, amendment D3): the C0 swap test at w = 1e-4, four variants V0 rect2 (baseline),
# V1 norg, V2 pped2, V3 trip, SEQUENTIAL on 1 core, each to the full T_stop; then the reading (d3_read.py). DIAGNOSTIC ONLY.
# Outputs capd/dev_out/d3/d3_c0_<v>.{out,rc}. No watchdog, no caps. Before each pass a load gate WAITS (never kills) until
# summed niced CPU % + 100 <= 900. SPEND (inform only, never a stop): a TALLY line every 30 min and at each pass end (tally
# before check 3 = 19.48 + check 3's wall, 1 core); ONE "INFORM" line when check 3's wall passes 2 x its registered
# estimate (0.7 h, so 1.4 h), then it carries on. A watcher in Quantum's session relays INFORM to the Bridge.
# Launch ONLY through tools/guarded_launch.sh, naming the stamped binary:  zsh d3_run.sh capd/d0_main
emulate -L zsh
zmodload zsh/datetime
S=${0:A:h}
[[ ${1:A} == $S/capd/d0_main ]] || { echo "usage: d3_run.sh capd/d0_main"; exit 7; }
cd $S/capd; O=dev_out/d3; mkdir -p $O; PY=${S:h:h}/sims/.venv/bin/python3; T=375.63445076275184
TALLY0=19.48; EST_H=0.7; EVERY=1800; T0=$EPOCHREALTIME; last=$EPOCHSECONDS; informed=0
gate() {   # summed niced CPU % (ps, ni > 0) + 100 <= 900; wait, never kill
  local s; while :; do s=$(ps -A -o %cpu=,nice= | awk '$2 > 0 {s += $1} END {printf "%.0f", s}')
    (( s + 100 <= 900 )) && { echo "GATE $(date '+%F %T') niced ${s}% + 100 <= 900 : GO"; return; }
    echo "GATE $(date '+%F %T') niced ${s}% + 100 > 900 : WAIT 60 s"; sleep 60; done
}
hours() { awk -v b=$T0 -v c=$EPOCHREALTIME 'BEGIN{printf "%.2f", (c - b) / 3600}'; }
tally() { awk -v a=$TALLY0 -v h=$(hours) 'BEGIN{printf "%.2f", a + h}'; }
pass() { local v=$1; gate; rm -f $O/d3_c0_$v.rc; echo "== $v $(date '+%F %T') d0_main diag0 d0_specs/d3_c0_$v.spec"
  ( ./d0_main diag0 d0_specs/d3_c0_$v.spec > $O/d3_c0_$v.out 2>&1; echo $? > $O/d3_c0_$v.rc ) &
  local child=$!; echo "$v child PID $child"
  while kill -0 $child 2>/dev/null; do   # signal 0 = existence probe only
    sleep 20
    if (( EPOCHSECONDS - last >= EVERY )); then last=$EPOCHSECONDS; echo "TALLY $(date '+%F %T') check-3 wall $(hours) h ; CORE-H TALLY = $(tally)"; fi
    if (( ! informed )) && awk -v h=$(hours) -v e=$EST_H 'BEGIN{exit !(h > 2 * e)}'; then informed=1
      echo "INFORM $(date '+%F %T') check-3 wall $(hours) h passed 2x its registered estimate ($EST_H h); CORE-H TALLY $(tally); carrying on (inform only, never a stop)"; fi
  done
  wait $child 2>/dev/null; echo "rc $v $(cat $O/d3_c0_$v.rc 2>/dev/null || echo '?') $(date '+%F %T') ; check-3 wall $(hours) h ; CORE-H TALLY = $(tally)"; }
for v in rect2 norg pped2 trip; do pass $v; done
$PY -I $S/d3_read.py dev_out/d2/d2_w4.out $T $O/d3_c0_rect2.out $O/d3_c0_norg.out $O/d3_c0_pped2.out $O/d3_c0_trip.out | tee $O/d3_c3.read
echo "D3-C3 DONE $(date '+%F %T') ; CORE-H TALLY = $(tally)"
