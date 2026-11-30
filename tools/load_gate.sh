#!/bin/zsh
# Office-hours load rule (the Bridge, 2026-11-30): start a NEW Mac launch only if 1-min load + its cores <= LIMIT.
# Otherwise WAIT (queue), re-checking every 60 s; never start anyway. Then exec the command (normally
# tools/guarded_launch.sh ...), which does its own HEAD/clean checks at that moment.
#   usage: tools/load_gate.sh CORES [--limit 7.5] [--log FILE] -- command ...
# Each check is one line on stdout and in the log (default <repo>/scratch/load_gate.log).
emulate -L zsh
CORES=$1; shift; LIMIT=7.5; LOG=${0:A:h:h}/scratch/load_gate.log
while (( $# )) && [[ $1 != -- ]]; do
  case $1 in --limit) LIMIT=$2; shift 2 ;; --log) LOG=$2; shift 2 ;; *) echo "load_gate.sh: unknown option $1" >&2; exit 7 ;; esac
done
[[ $1 == -- ]] && shift; (( $# )) || { echo "load_gate.sh: no command" >&2; exit 7; }
mkdir -p ${LOG:h}
while true; do
  L=$(sysctl -n vm.loadavg | awk '{print $2}')
  if awk -v l=$L -v c=$CORES -v m=$LIMIT 'BEGIN{exit !(l + c <= m)}'; then
    echo "$(date '+%F %T') LOAD_GATE GO load $L + $CORES <= $LIMIT cmd $*" | tee -a $LOG; break
  fi
  echo "$(date '+%F %T') LOAD_GATE WAIT load $L + $CORES > $LIMIT" | tee -a $LOG; sleep 60
done
exec "$@"
