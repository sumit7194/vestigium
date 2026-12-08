#!/bin/zsh
# O1 split ladder runner, v3 = v2 plus a free-memory start gate per piece (the Bridge, 2026-12-08 22:30); v2 replaced split_run.sh, whose lane limit used `jobs -r` inside $( ): in zsh that sees no
# jobs, so on 2026-12-08 22:09 all 63 pieces ran at once). Here the lanes are this script's own child PIDs, checked with
# kill -0 (signal 0: an existence probe only, nothing is sent). Usage (from capd/): zsh split_run2.sh LANES K1 [K2 ...]
# DRY=1 runs a stand-in (sleep 2) per piece and prints the peak concurrency, for the self-test.
# Same outputs and resumability as split_run.sh. No caps, no timeouts. Inherits the launcher's nice.
emulate -L zsh
cd ${0:A:h} || exit 7
O=dev_out/o1_split; mkdir -p $O; SPEC=d0_specs/o1_A_w1e-2.spec
L=$1; shift; jobs_=(); MEMFLOOR=${MEMFLOOR:-25}   # start a piece only if system-wide free memory >= MEMFLOOR %
for K in "$@"; do for (( J = 0; J < K; ++J )); do jobs_+=("$K $J"); done; done
echo "SPLITRUN3 start $(date '+%F %T') lanes $L pieces ${#jobs_}"
one() { local K=$1 J=$2 p=$O/p_$1_$2.out c=$O/cl_$1_$2.tsv
  if [[ -n $DRY ]]; then sleep ${DRY_SLEEP:-2}; echo "DRYDONE K $K J $J"; return; fi
  if ! grep -q '^RESULT' $p 2>/dev/null; then ./wrap_dbl c0pped2 $SPEC 2 split $K $J > $p.part 2>&1; mv $p.part $p; fi
  if ! tail -1 $c 2>/dev/null | grep -q '^375.6345'; then ./o1_stretch cloudp A $K $J > $c.part 2>&1; mv $c.part $c; fi
  echo "PIECEDONE $(date '+%F %T') K $K J $J $(grep -E '^(WRAPEND|WRAPFAIL)' $p | head -1)"; }
pids=(); peak=0
live() { local q; local -a keep; for q in $pids; do kill -0 $q 2>/dev/null && keep+=($q); done; pids=($keep); }
for jb in "${jobs_[@]}"; do
  live; while (( ${#pids} >= L )); do sleep 1; live; done
  while :; do fm=$(memory_pressure 2>/dev/null | awk -F': ' '/free percentage/{gsub("%","",$2); print $2}'); [[ $fm == <-> ]] || fm=0
    (( fm >= MEMFLOOR )) && break; echo "MEMWAIT $(date '+%F %T') free ${fm}% < ${MEMFLOOR}% before K ${jb% *} J ${jb#* } (wait 30 s; pause only)"; sleep 30; done
  one ${=jb} &
  pids+=($!); (( ${#pids} > peak )) && peak=${#pids}
done
wait
echo "SPLITRUN3 done $(date '+%F %T') peak concurrency $peak (limit $L)"
