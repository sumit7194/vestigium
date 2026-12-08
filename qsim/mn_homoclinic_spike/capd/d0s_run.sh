#!/bin/zsh
# D0 amendment S, step 1 runner (ROUTE3_D0_PREREG.md, 9b3fdb8): Cn Pped2 order-4 double pieces, split_run3.sh's lane and
# memory pattern (own child PIDs; MEMFLOOR % free before each piece; pause only). Usage (from capd/):
#   zsh d0s_run.sh LANES "K J" ["K J" ...]
# Each piece: ./wrap_dbl cnpped2 (Stage A spec) 4 split K J -> dev_out/d0s/cn4_K_J.out ; its float cloud
# (./o1_stretch cloudp A K J) -> dev_out/d0s/cl_K_J.tsv. Resumable: finished files are skipped. No caps, no timeouts.
emulate -L zsh
cd ${0:A:h} || exit 7
O=dev_out/d0s; mkdir -p $O; SPEC=d0_specs/o1_A_w1e-2.spec
L=$1; shift; MEMFLOOR=${MEMFLOOR:-25}
echo "D0SRUN start $(date '+%F %T') lanes $L pieces $#"
one() { local K=$1 J=$2 p=$O/cn4_$1_$2.out c=$O/cl_$1_$2.tsv
  if [[ -n $DRY ]]; then sleep ${DRY_SLEEP:-2}; echo "DRYDONE K $K J $J"; return; fi
  if ! grep -q '^RESULT' $p 2>/dev/null; then ./wrap_dbl cnpped2 $SPEC 4 split $K $J > $p.part 2>&1; mv $p.part $p; fi
  if ! tail -1 $c 2>/dev/null | grep -q '^375.6345'; then ./o1_stretch cloudp A $K $J > $c.part 2>&1; mv $c.part $c; fi
  echo "PIECEDONE $(date '+%F %T') K $K J $J $(grep -E '^(WRAPEND|WRAPFAIL)' $p | head -1)"; }
pids=(); peak=0
live() { local q; local -a keep; for q in $pids; do kill -0 $q 2>/dev/null && keep+=($q); done; pids=($keep); }
for jb in "$@"; do
  live; while (( ${#pids} >= L )); do sleep 1; live; done
  while :; do fm=$(memory_pressure 2>/dev/null | awk -F': ' '/free percentage/{gsub("%","",$2); print $2}'); [[ $fm == <-> ]] || fm=0
    (( fm >= MEMFLOOR )) && break; echo "MEMWAIT $(date '+%F %T') free ${fm}% < ${MEMFLOOR}% before $jb (wait 30 s; pause only)"; sleep 30; done
  one ${=jb} &
  pids+=($!); (( ${#pids} > peak )) && peak=${#pids}
done
wait
echo "D0SRUN done $(date '+%F %T') peak concurrency $peak (limit $L)"
