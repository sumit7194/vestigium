#!/bin/zsh
# Must-fail tests of tools/guarded_launch.sh + tools/launch_guard.py, in a throwaway git repo (never a production tree).
# Cases A-I follow ansatz's suite (conjecture_machine 293c5b0). J-R are this repo's: compiled programs and build
# stamps, input files, the import path, and --detach. Each case states the exit code it MUST give. When allowed, the
# command writes a marker file. Exits 0 iff every case holds.
#   usage: tools/launch_guard_test.sh SCRATCH_DIR
G=${0:A:h}/guarded_launch.sh; LG=${0:A:h}/launch_guard.py
T=${1:A}/lgtest; rm -rf $T; mkdir -p $T/tools $T/src $T/run; cd $T || exit 1
git init -q . && git config user.email t@t && git config user.name t
print -r -- 'touch ran.marker' > tools/run.sh; print -r -- 'x = 1' > tools/lib.py
print -r -- '#include "dep.h"
#include <stdio.h>
int main(){FILE*f=fopen("ran.marker","w");fprintf(f,"%d\n",V);fclose(f);return 0;}' > src/prog.c
print -r -- '#define V 1' > src/dep.h
print -r -- 'open("ran.marker","w").write("py")' > src/job.py; print -r -- 'k 1' > run/in.spec
print -r -- 'scratch/' > .gitignore
git add . && git commit -qm init
H=$(git rev-parse --short=7 HEAD); fails=0; PFX=(nice -n 10)   # cases A-S launch as the fleet rule requires
build() { /usr/bin/python3 -I $LG build --repo $T --prog src/prog --files src/prog.c,src/dep.h -- cc -o src/prog src/prog.c > /dev/null 2>&1; }
check() {   # name required_rc command... ; LH is the launch hash
  local name=$1 req=$2; shift 2
  rm -f ran.marker run/ran.marker
  zsh $G --repo $T --head $LH --cwd $T -- $PFX "$@" > /dev/null 2>&1; local rc=$?
  local ran=no; [[ -f ran.marker || -f run/ran.marker ]] && ran=yes
  local good=0; [[ $rc == $req ]] && { [[ $req == 0 && $ran == yes ]] || [[ $req != 0 && $ran == no ]]; } && good=1
  echo "$name: rc $rc (required $req), command ran: $ran -> $([[ $good == 1 ]] && echo ok || echo NOT AS REQUIRED)"
  [[ $good == 1 ]] || fails=1
}
LH=$H; check "A clean, right hash" 0 zsh tools/run.sh
LH=0000000; check "B wrong hash" 7 zsh tools/run.sh
LH=${H[1,5]}; check "C hash shorter than 7" 7 zsh tools/run.sh
LH=$H; print -r -- 'touch ran.marker  # edited' > tools/run.sh; check "D unstaged change to the launched script" 7 zsh tools/run.sh
git add tools/run.sh; check "E staged-only change" 7 zsh tools/run.sh
git reset -q --hard
print -r -- 'y = 2' > tools/lib.py; check "F unstaged change in a code dir" 7 zsh tools/run.sh
git checkout -q -- tools/lib.py
print -r -- 'z = 3' > tools/new.py; check "G untracked code file in a code dir" 7 zsh tools/run.sh
rm tools/new.py
git commit -q --allow-empty -m next; check "H HEAD moved past the launch hash" 7 zsh tools/run.sh
H=$(git rev-parse --short=7 HEAD); LH=$H; check "I clean again, new hash" 0 zsh tools/run.sh
cc -o src/prog src/prog.c; rm -f src/prog.buildstamp
check "J compiled program without a build stamp" 7 ./src/prog
build; check "K stamped build from committed sources" 0 ./src/prog
print -r -- '#define V 2' > src/dep.h; build; check "L stamped build from a DIRTY header" 7 ./src/prog
git checkout -q -- src/dep.h; check "M binary stale vs the restored header (still built from dirty)" 7 ./src/prog
build; check "N rebuilt from committed sources" 0 ./src/prog
print -n x >> src/prog; check "O program modified after stamping" 7 ./src/prog
build; print -r -- 'k 2' > run/in.spec; check "P input file argument changed" 7 ./src/prog run/in.spec
git checkout -q -- run/in.spec; print -r -- 'k 3' > run/new.spec; check "Q untracked input file argument" 7 ./src/prog run/new.spec
rm run/new.spec
print -r -- 'import os' > src/helper.py; check "R untracked .py beside a launched script" 7 /usr/bin/python3 -I src/job.py
rm src/helper.py; check "S python script, clean" 0 /usr/bin/python3 -I src/job.py
# --detach: allowed -> PID printed and the job runs; refused -> no PID, nothing runs
rm -f ran.marker; out=$(zsh $G --repo $T --head $LH --cwd $T --detach $T/scratch/job.log -- nice -n 10 zsh tools/run.sh); rc=$?
for i in {1..50}; do [[ -f ran.marker ]] && break; sleep 0.1; done
[[ $rc == 0 && -f ran.marker && ${out##*$'\n'} == <-> ]] && r=ok || { r="NOT AS REQUIRED"; fails=1; }
echo "T detach, allowed: rc $rc (required 0), PID printed and job ran -> $r"
rm -f ran.marker; zsh $G --repo $T --head 0000000 --cwd $T --detach $T/scratch/job.log -- nice -n 10 zsh tools/run.sh > /dev/null 2>&1; rc=$?
sleep 1; [[ $rc == 7 && ! -f ran.marker ]] && r=ok || { r="NOT AS REQUIRED"; fails=1; }
echo "U detach, refused: rc $rc (required 7), job did not run -> $r"
# nice rule (2026-12-02): the command must begin "nice -n N", N >= 10
PFX=(); check "V no nice prefix" 7 zsh tools/run.sh
check "W nice -n 5 (below 10)" 7 nice -n 5 zsh tools/run.sh
check "X nice -n 9 (just below)" 7 nice -n 9 zsh tools/run.sh
check "Y nice without -n" 7 nice zsh tools/run.sh
check "Z nice -n with a non-integer" 7 nice -n ten zsh tools/run.sh
check "AA nice -n 10 and nothing to run" 7 nice -n 10
check "AB nice -n 10, clean: accepted" 0 nice -n 10 zsh tools/run.sh
check "AC nice -n 15, clean: accepted" 0 nice -n 15 zsh tools/run.sh
PFX=(nice -n 10); print -r -- 'touch ran.marker  # edited' > tools/run.sh; check "AD nice -n 10 but the script is dirty" 7 zsh tools/run.sh
git checkout -q -- tools/run.sh
echo "guard log lines: $(wc -l < scratch/launch_guard.log)"
[[ $fails == 0 ]] && echo "LAUNCH GUARD TESTS: ALL AS REQUIRED" || echo "LAUNCH GUARD TESTS: NOT AS REQUIRED"
exit $fails
