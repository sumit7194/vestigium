#!/bin/zsh
# Launch ONLY through the launch guard (tools/launch_guard.py check). It refuses, and starts nothing, unless HEAD is the
# launch hash and every file the command runs or reads is committed (a compiled program only through its build stamp).
# The fleet rule (the Bridge, 2026-11-30): never rely on a shell chain like `commit && ... ; launch`.
#   usage: tools/guarded_launch.sh --head HASH [--cwd DIR] [--detach LOG] [--repo R] [--paths a,b] [--code-dirs d1,d2]
#                                  [--log GUARDLOG] -- command ...
#   On OK:  with --detach, the command starts via tools/detach.sh (its own session; output appended to LOG) and its
#           PID is printed. Without --detach, the command is exec'ed in DIR (so its PID is this process's).
#   The command must begin "nice -n N", N >= 10, or it is refused before the guard runs.
#   On refusal: exit 7, nothing started. Either way the guard's one line is printed and logged.
emulate -L zsh
G=${0:A:h}
CWD=$PWD; DET=""; REPO=""; opts=()
while (( $# )) && [[ $1 != -- ]]; do
  case $1 in
    --cwd) CWD=${2:A}; shift 2 ;;
    --detach) DET=$2; shift 2 ;;
    --repo) REPO=$2; opts+=(--repo $2); shift 2 ;;
    --head|--paths|--code-dirs|--log) opts+=($1 $2); shift 2 ;;
    *) echo "guarded_launch.sh: unknown option $1" >&2; exit 7 ;;
  esac
done
[[ $1 == -- ]] && shift
(( $# )) || { echo "guarded_launch.sh: no command" >&2; exit 7; }
# Fleet rule (the Bridge, 2026-12-02, after the O1 relaunch ran at nice 0): the command must begin "nice -n N", N >= 10.
[[ $1 == nice && $2 == -n && $3 == <-> ]] && (( $3 >= 10 )) && (( $# >= 4 )) || {
  echo "guarded_launch.sh: REFUSED, nothing started: the command must begin 'nice -n N' with N >= 10 (got: $*)" >&2; exit 7; }
/usr/bin/python3 -I $G/launch_guard.py check $opts --cwd $CWD -- "$@" || exit 7
if [[ -n $DET ]]; then
  exec /bin/bash $G/detach.sh $DET $CWD "$@"
fi
cd $CWD || exit 7
exec "$@"
