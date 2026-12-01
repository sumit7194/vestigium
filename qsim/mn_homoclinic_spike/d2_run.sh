#!/bin/zsh
# Route 3 D2 (ROUTE3_D0_PREREG.md, amendment D2): W3 (w = 1e-3) diag pass to the FULL T_stop; if it FAILS, W4 (w = 1e-4)
# next, automatically. DIAGNOSTIC ONLY, 1 core, sequential. Outputs in capd/dev_out/d2/. No watchdog, no caps: a pass
# ends only at T_stop or its own error. Before each pass a load gate WAITS (never kills) until summed niced CPU % + 100
# <= 900. A running core-h tally (D0 + D1 = 13.11 before D2, plus each pass's wall from its timestamps) is printed at
# each pass end; W4 does not START if the tally is >= 16.0 (the Bridge's spend line), it waits for the Bridge's word.
# Launch ONLY through tools/guarded_launch.sh, naming the stamped binary:  zsh d2_run.sh capd/d0_main
emulate -L zsh
zmodload zsh/datetime
S=${0:A:h}
[[ ${1:A} == $S/capd/d0_main ]] || { echo "usage: d2_run.sh capd/d0_main"; exit 7; }
cd $S/capd; O=dev_out/d2; mkdir -p $O; PY=${S:h:h}/sims/.venv/bin/python3; T=375.63445076275184
TALLY=13.11
gate() {   # summed niced CPU % (ps, ni > 0) + 100 <= 900; wait, never kill
  local s; while :; do s=$(ps -A -o %cpu=,nice= | awk '$2 > 0 {s += $1} END {printf "%.0f", s}')
    (( s + 100 <= 900 )) && { echo "GATE $(date '+%F %T') niced ${s}% + 100 <= 900 : GO"; return; }
    echo "GATE $(date '+%F %T') niced ${s}% + 100 > 900 : WAIT 60 s"; sleep 60; done
}
pass() { local name=$1 spec=$2 t0 t1; gate; t0=$EPOCHREALTIME; echo "== $name $(date '+%F %T') d0_main diag $spec"
  ./d0_main diag $spec > $O/d2_$name.out 2>&1; local rc=$?; t1=$EPOCHREALTIME
  TALLY=$(awk -v a=$TALLY -v b=$t0 -v c=$t1 'BEGIN{printf "%.2f", a + (c - b) / 3600}')
  echo "rc $name $rc $(date '+%F %T') wall $(awk -v b=$t0 -v c=$t1 'BEGIN{printf "%.0f", c - b}') s ; CORE-H TALLY D0+D1+D2 = $TALLY"
  $PY -I $S/d2_read.py $O/d2_$name.out $T | tee $O/d2_$name.read; }
pass w3 d0_specs/d2_w1e-3.spec
if grep -q '^D2 READING FAILS' $O/d2_w3.read; then
  if awk -v a=$TALLY 'BEGIN{exit !(a >= 16.0)}'; then echo "PAUSE: tally $TALLY >= 16.0 core-h; W4 NOT started; it waits for the Bridge's word"
  else pass w4 d0_specs/d2_w1e-4.spec; fi
else echo "W4 not run (W3 did not FAIL)"; fi
echo "D2 DONE $(date '+%F %T') ; CORE-H TALLY D0+D1+D2 = $TALLY"
