#!/bin/zsh
# Route 3 D0, control K4 (ROUTE3_D0_PREREG.md; the Bridge's slot, 2026-12-01). One core, sequential.
#   K4a: r1_dev ret at the D1 point (x 2.76, px 1/100, beta 1/100, Tstop 106) vs d0_main thin order 2 at the same point.
#   K4b: d0_main order-3 set derivatives over D5c node 1's parallelepiped vs the committed capd/dev_out/d5c_c3cmp_node1.out.
# Launch ONLY through tools/guarded_launch.sh, naming both stamped binaries:  zsh d0_k4.sh capd/r1_dev capd/d0_main
emulate -L zsh
S=${0:A:h}; PY=/Users/sumit/Github/quantum/sims/.venv/bin/python
[[ ${1:A} == $S/capd/r1_dev && ${2:A} == $S/capd/d0_main ]] || { echo "usage: d0_k4.sh capd/r1_dev capd/d0_main"; exit 7; }
cd $S/capd
echo "== K4a r1_dev $(date '+%F %T')"; ./r1_dev ret 106 69/25 1/100 1/100 15 1e-14 > dev_out/d0_k4a_r1dev.out 2>&1; echo "rc $?"
echo "== K4a d0 $(date '+%F %T')"; ./d0_main k4 d0_specs/k4a_thin_D1point.spec > dev_out/d0_k4a_d0.out 2>&1; echo "rc $?"
echo "== K4b d0 $(date '+%F %T')"; ./d0_main k4 d0_specs/k4b_set_D5cnode1.spec > dev_out/d0_k4b_d0.out 2>&1; echo "rc $?"
echo "== compare $(date '+%F %T')"; $PY -I $S/d0_k4_compare.py > dev_out/d0_k4_compare.out 2>&1; echo "rc $?"; cat dev_out/d0_k4_compare.out | tail -4
echo "K4 DONE $(date '+%F %T')"
