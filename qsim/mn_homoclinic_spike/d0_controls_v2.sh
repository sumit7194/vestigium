#!/bin/zsh
# Route 3 D0: ALL controls rerun on the rebuilt d0_main after the coverage-gate fix (the Bridge's conditions, 2026-12-01),
# plus the Stage A coverage re-measure. One core, sequential; outputs in capd/dev_out/d0v2/.
#   K1 / K1p (Kepler known answer / shifted plant), K3p (NaN plant), K2 (beta-radius coverage plant),
#   K5 (linear centre: coverage must ACCEPT), K6 (planted nonlinear centre: coverage must REFUSE),
#   K4a (thin D, D2 vs r1_dev ret), K4b (order-3 set D3 vs the committed D5c c3cmp), then the comparison;
#   the Stage A-1 spec through the coverage gate alone (the re-measured sup|t|).
# Launch ONLY through tools/guarded_launch.sh, naming both stamped binaries:  zsh d0_controls_v2.sh capd/r1_dev capd/d0_main
emulate -L zsh
S=${0:A:h}; PY=/Users/sumit/Github/quantum/sims/.venv/bin/python
[[ ${1:A} == $S/capd/r1_dev && ${2:A} == $S/capd/d0_main ]] || { echo "usage: d0_controls_v2.sh capd/r1_dev capd/d0_main"; exit 7; }
cd $S/capd; O=dev_out/d0v2; mkdir -p $O
run() { echo "== $1 $(date '+%F %T')"; shift; "$@"; echo "rc $?"; }
run K1  ./d0_main kepler     d0_specs/k1_kepler_w1e-2.spec    > $O/d0_k1.out 2>&1
run K1p ./d0_main kepler     d0_specs/k1p_kepler_w1e-2.spec   > $O/d0_k1p.out 2>&1
run K3p ./d0_main nanplant   d0_specs/k1_kepler_w1e-2.spec    > $O/d0_k3p.out 2>&1
run K2  ./d0_main coverplant d0_specs/k2_coverplant_w1e-2.spec > $O/d0_k2.out 2>&1
run K5  ./d0_main covercheck d0_specs/k5_cover_linear.spec    > $O/d0_k5.out 2>&1
run K6  ./d0_main covercheck d0_specs/k6_cover_planted.spec   > $O/d0_k6.out 2>&1
run StageA1-coverage ./d0_main covercheck d0_specs/stageA1_w1e-2.spec > $O/d0_stageA1_cover.out 2>&1
run K4a-r1dev ./r1_dev ret 106 69/25 1/100 1/100 15 1e-14 > $O/d0_k4a_r1dev.out 2>&1
run K4a-d0 ./d0_main k4 d0_specs/k4a_thin_D1point.spec   > $O/d0_k4a_d0.out 2>&1
run K4b-d0 ./d0_main k4 d0_specs/k4b_set_D5cnode1.spec   > $O/d0_k4b_d0.out 2>&1
run compare $PY -I $S/d0_k4_compare.py d0v2 > $O/d0_k4_compare.out 2>&1
for f in $O/d0_k*.out $O/d0_stageA1_cover.out; do echo "$f: $(grep -h '^RESULT\|^K1 q\|^K4 \(PASS\|FAIL\)\|^COVERAGE' $f | tr '\n' ' ' | cut -c1-300)"; done
echo "CONTROLS v2 DONE $(date '+%F %T')"
