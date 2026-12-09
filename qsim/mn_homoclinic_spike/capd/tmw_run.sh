#!/bin/zsh
# Three-lever demo ladder runner (TM_WALL_DEMO_PREREG.md, amendment 2). Own-PID lanes and a free-memory gate, as split_run3.sh.
# Usage (from capd/): zsh tmw_run.sh LANES "N K J [opts]" ...  -> dev_out/tmw/r_N_K_J[_opts].out ; resumable (skips files with TMWEND/TMWFAIL).
emulate -L zsh
cd ${0:A:h} || exit 7
O=dev_out/tmw; mkdir -p $O; L=$1; shift; MEMFLOOR=${MEMFLOOR:-25}
echo "TMWRUN start $(date '+%F %T') lanes $L jobs $#"
one() { local a=("$@"); local f=$O/r_${(j:_:)a}.out
  if [[ -n $DRY ]]; then sleep ${DRY_SLEEP:-2}; return; fi
  grep -qE '^(TMWEND|TMWFAIL)' $f 2>/dev/null || { ./tm_wall "$@" > $f.part 2>&1; mv $f.part $f; }
  echo "JOBDONE $(date '+%F %T') $* : $(grep -E '^(TMWEND|TMWFAIL)' $f | cut -c1-120)"; }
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
echo "TMWRUN done $(date '+%F %T') peak concurrency $peak (limit $L)"
