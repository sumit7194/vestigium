#!/bin/zsh
# Route 3 D1 (ROUTE3_D0_PREREG.md, amendment D1): the diagnosis passes, SEQUENTIAL on 1 core, then the float (iv) and the
# reader. DIAGNOSTIC ONLY. Outputs in capd/dev_out/d1/. No watchdog, no caps: a pass ends only at its registered diagT
# (or its own error). Before each pass a load gate WAITS (never kills) until summed niced CPU % + 100 <= 900.
# Launch ONLY through tools/guarded_launch.sh, naming the stamped binary:  zsh d1_run.sh capd/d0_main [W4] [ZS]
#   optional words: W4 runs (iii) at w = 1e-4 (last); ZS runs (v) the zero-seed pass. Each only on the Bridge's word.
emulate -L zsh
S=${0:A:h}
[[ ${1:A} == $S/capd/d0_main ]] || { echo "usage: d1_run.sh capd/d0_main [W4] [ZS]"; exit 7; }
shift; want_w4=0; want_zs=0; for a in $@; do [[ $a == W4 ]] && want_w4=1; [[ $a == ZS ]] && want_zs=1; done
cd $S/capd; O=dev_out/d1; mkdir -p $O; PY=${S:h:h}/sims/.venv/bin/python3
gate() {   # summed niced CPU % (ps, ni > 0) + 100 <= 900; wait, never kill
  local s; while :; do s=$(ps -A -o %cpu=,nice= | awk '$2 > 0 {s += $1} END {printf "%.0f", s}')
    (( s + 100 <= 900 )) && { echo "GATE $(date '+%F %T') niced ${s}% + 100 <= 900 : GO"; return; }
    echo "GATE $(date '+%F %T') niced ${s}% + 100 > 900 : WAIT 60 s"; sleep 60; done
}
pass() { local name=$1 mode=$2 spec=$3; gate; echo "== $name $(date '+%F %T') d0_main $mode $spec"
  ./d0_main $mode $spec > $O/d1_$name.out 2>&1; echo "rc $name $? $(date '+%F %T')"; }
pass det  diag  d0_specs/d1_det.spec
pass c0   diag0 d0_specs/d1_c0.spec
pass n1   diag  d0_specs/d1_n1.spec
pass w3   diag  d0_specs/d1_w1e-3.spec
(( want_zs )) && pass zs diag d0_specs/d1_zs.spec
(( want_w4 )) && pass w4 diag d0_specs/d1_w1e-4.spec
B=dev_out/d0_stageA1_diag.out; outs=($B $O/d1_w3.out $O/d1_c0.out $O/d1_n1.out); (( want_w4 )) && outs+=($O/d1_w4.out); (( want_zs )) && outs+=($O/d1_zs.out)
gate; echo "== float $(date '+%F %T')"
$PY -I $S/d1_float.py $O/d1_float.json $outs > $O/d1_float.log 2>&1; echo "rc float $? $(date '+%F %T')"
$PY -I $S/d1_read.py $O/d1_float.json $B $O/d1_det.out $O/d1_c0.out $O/d1_n1.out $O/d1_w3.out \
  $( (( want_w4 )) && echo $O/d1_w4.out || echo - ) $( (( want_zs )) && echo $O/d1_zs.out || echo - ) > $O/d1_read.out 2>&1
echo "rc read $? $(date '+%F %T')"; cat $O/d1_float.log $O/d1_read.out
echo "D1 DONE $(date '+%F %T')"
