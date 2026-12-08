#!/bin/zsh
# Lane-limit test for the split runners (the Bridge, 2026-12-08 22:30). A dry list of 10 jobs, each a ~5 s sleep, lane limit 3.
# A monitor counts the live dry jobs every 0.5 s (by their unique sleep argument) and reports the maximum.
#   must pass: split_run3.sh (the runner to be used) reports max concurrent = 3;
#   must fail: the old split_run.sh (lane check `jobs -r` inside $( )), run as a dry copy in a temp folder with its two
#              program lines replaced by the same kind of sleep, must report max concurrent > 3.
# Prints LANE TEST PASS only if both hold. Usage (from capd/): zsh runner_lane_test.sh
emulate -L zsh
cd ${0:A:h} || exit 7
mon() { local pat=$1 pid=$2 mx=0 n; while kill -0 $pid 2>/dev/null; do n=$(pgrep -fx "sleep $pat" | wc -l | tr -d ' '); (( n > mx )) && mx=$n; sleep 0.5; done; echo $mx; }
# new runner: its own DRY mode, 10 pieces (K = 10)
DRY=1 DRY_SLEEP=5.03 zsh split_run3.sh 3 10 > /dev/null 2>&1 & p=$!; new=$(mon 5.03 $p); wait $p
# old runner, dry copy
T=$(mktemp -d); sed -e 's#\./wrap_dbl c0pped2 \$SPEC 2 split \$K \$J > \$p.part 2>&1; mv \$p.part \$p#sleep 5.01; echo RESULT > $p#' \
  -e 's#\./o1_stretch cloudp A \$K \$J > \$c.part 2>&1; mv \$c.part \$c#echo 375.6345 > $c#' split_run.sh > $T/split_run_dry.sh
grep -q 'sleep 5.01' $T/split_run_dry.sh || { echo "LANE TEST INVALID: the dry copy of split_run.sh was not made"; exit 2; }
zsh $T/split_run_dry.sh 3 10 > /dev/null 2>&1 & p=$!; old=$(mon 5.01 $p); wait $p; rm -rf $T
echo "new runner split_run3.sh: max concurrent $new (must be 3)"
echo "old runner split_run.sh (dry copy): max concurrent $old (must be > 3)"
(( new == 3 && old > 3 )) && echo "LANE TEST PASS" || { echo "LANE TEST FAIL"; exit 1; }
