#!/bin/zsh
# Route 3 D0, amendment A2: ALL controls rerun on the rebuilt (instrumented) d0_main, plus K7 / K7p (checkpoint round-trip
# and its plant) and K8 (dense-output diag pass changes nothing). One core, sequential; outputs in capd/dev_out/d0v3/.
# Launch ONLY through tools/guarded_launch.sh, naming both stamped binaries:  zsh d0_controls_v3.sh capd/r1_dev capd/d0_main
emulate -L zsh
S=${0:A:h}; PY=/Users/sumit/Github/quantum/sims/.venv/bin/python
[[ ${1:A} == $S/capd/r1_dev && ${2:A} == $S/capd/d0_main ]] || { echo "usage: d0_controls_v3.sh capd/r1_dev capd/d0_main"; exit 7; }
cd $S/capd; O=dev_out/d0v3; mkdir -p $O
run() { echo "== $1 $(date '+%F %T')"; shift; "$@"; echo "rc $?"; }
run K1  ./d0_main kepler     d0_specs/k1_kepler_w1e-2.spec    > $O/d0_k1.out 2>&1
run K1p ./d0_main kepler     d0_specs/k1p_kepler_w1e-2.spec   > $O/d0_k1p.out 2>&1
run K3p ./d0_main nanplant   d0_specs/k1_kepler_w1e-2.spec    > $O/d0_k3p.out 2>&1
run K2  ./d0_main coverplant d0_specs/k2_coverplant_w1e-2.spec > $O/d0_k2.out 2>&1
run K5  ./d0_main covercheck d0_specs/k5_cover_linear.spec    > $O/d0_k5.out 2>&1
run K6  ./d0_main covercheck d0_specs/k6_cover_planted.spec   > $O/d0_k6.out 2>&1
run StageA1-coverage ./d0_main covercheck d0_specs/stageA1_w1e-2.spec > $O/d0_stageA1_cover.out 2>&1
run K7a ./d0_main kepler d0_specs/k7a_dump.spec > $O/d0_k7a.out 2>&1
run K7b ./d0_main kepler d0_specs/k7b_load.spec > $O/d0_k7b.out 2>&1
awk 'BEGIN{d=0} /^C 1 0 1 / && !d {print "C 1 0 1 0x1p+0 0x1p+0"; d=1; next} {print}' $O/k7a_thin3.jet > $O/k7p_thin3.jet
run K7p ./d0_main kepler d0_specs/k7p_load_planted.spec > $O/d0_k7p.out 2>&1
strip() { grep -vE '^(RUN|PASS|LOADED|DUMPED) ' $1; }
if cmp -s <(strip $O/d0_k7a.out) <(strip $O/d0_k7b.out) && [[ $(grep -c '^LOADED ' $O/d0_k7b.out) == 4 ]]; then echo "K7 PASS (identical, 4 passes loaded)"; else echo "K7 FAIL"; fi > $O/d0_k7_compare.out
if cmp -s <(strip $O/d0_k7a.out) <(strip $O/d0_k7p.out); then echo "K7p FAIL (planted load did not change the output)"; else echo "K7p PASS (output differs)"; fi >> $O/d0_k7_compare.out
run K4a-r1dev ./r1_dev ret 106 69/25 1/100 1/100 15 1e-14 > $O/d0_k4a_r1dev.out 2>&1
run K4a-d0 ./d0_main k4 d0_specs/k4a_thin_D1point.spec   > $O/d0_k4a_d0.out 2>&1
run K4b-d0 ./d0_main k4 d0_specs/k4b_set_D5cnode1.spec   > $O/d0_k4b_d0.out 2>&1
run compare $PY -I $S/d0_k4_compare.py d0v3 > $O/d0_k4_compare.out 2>&1
run K8-diag ./d0_main diag d0_specs/k4b_set_D5cnode1.spec > $O/d0_k8_diag.out 2>&1
n8=$(grep -c '^SETDER n 3 ' $O/d0_k8_diag.out)
if [[ $n8 -gt 0 ]] && cmp -s <(grep '^SETDER n 3 ' $O/d0_k4b_d0.out) <(grep '^SETDER n 3 ' $O/d0_k8_diag.out); then echo "K8 PASS ($n8 SETDER lines identical)"; else echo "K8 FAIL ($n8 lines)"; fi > $O/d0_k8_compare.out
for f in $O/d0_k*.out $O/d0_stageA1_cover.out; do echo "$f: $(grep -h '^RESULT\|^K1 q\|^K[478]p\? \(PASS\|FAIL\)\|^COVERAGE' $f | tr '\n' ' ' | cut -c1-300)"; done
echo "CONTROLS v3 DONE $(date '+%F %T')"
