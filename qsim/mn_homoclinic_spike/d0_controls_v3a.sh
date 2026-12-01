#!/bin/zsh
# Route 3 D0, amendment A2a (ROUTE3_D0_PREREG.md): the compare SELF-TEST, then K7 re-read (stripped), then K7p-thin and
# K7p-set (plants on coefficients K1's reading uses; the reading lines themselves must differ). Outputs in capd/dev_out/d0v3a/.
# Inputs: the committed d0v3 outputs and dumps (3ccd4ee). One core, sequential, seconds.
# Launch ONLY through tools/guarded_launch.sh, naming the stamped binary:  zsh d0_controls_v3a.sh capd/d0_main
emulate -L zsh
S=${0:A:h}
[[ ${1:A} == $S/capd/d0_main ]] || { echo "usage: d0_controls_v3a.sh capd/d0_main"; exit 7; }
cd $S/capd; I=dev_out/d0v3; O=dev_out/d0v3a; mkdir -p $O
run() { echo "== $1 $(date '+%F %T')"; shift; "$@"; echo "rc $?"; }

# --- the compare (every future compare in this line uses these and runs selftest first) ---
# strip: removes the HARNESS lines ("== <name> <time>", "rc <n>", written by run() above, never by d0_main) and the
# registered d0_main progress lines (RUN, PASS, LOADED, DUMPED; A2's K7 rule). d0_main prints no line starting "== " or "rc ".
strip() { grep -vE '^(== |rc |RUN |PASS |LOADED |DUMPED )' $1; }
same() { cmp -s <(strip $1) <(strip $2); }
# reading lines: the lines matching the pattern must exist in both files and differ.
lines_differ() { local a b; a=$(grep -E "$3" $1); b=$(grep -E "$3" $2); [[ -n $a && -n $b && $a != $b ]]; }
selftest() {   # known pairs: must be IDENTICAL / must DIFFER; any wrong answer stops the harness before any compare
  local f=$I/d0_k7b.out t=$O/selftest_altered.out ok=1
  awk 'BEGIN{d=0} /^K1COEF / && !d {sub(/meets$/, "meetS"); d=1} {print}' $f > $t
  echo "selftest altered copy: $(diff $f $t | grep -c '^>') line(s) changed, $(cmp -l $f $t | wc -l | tr -d ' ') byte(s)"
  diff $f $t | sed 's/^/  /'
  if same $f $f; then echo "selftest same(self) IDENTICAL (must be IDENTICAL): ok"; else echo "selftest same(self): WRONG"; ok=0; fi
  if same $f $t; then echo "selftest same(altered) IDENTICAL (must DIFFER): WRONG"; ok=0; else echo "selftest same(altered) DIFFER (must DIFFER): ok"; fi
  if lines_differ $f $f '^K1COEF q 1 row 0 k 0 '; then echo "selftest lines(self): WRONG"; ok=0; else echo "selftest lines(self) not differ (must not): ok"; fi
  if lines_differ $f $t '^K1COEF q 1 row 0 k 0 '; then echo "selftest lines(altered) differ (must differ): ok"; else echo "selftest lines(altered): WRONG"; ok=0; fi
  (( ok )) && echo "SELFTEST PASS" || { echo "SELFTEST FAIL"; return 1; }
}
selftest > $O/d0_cmp_selftest.out 2>&1 || { cat $O/d0_cmp_selftest.out; echo "STOP: compare self-test failed; nothing compared or run"; exit 9; }

# --- (1) K7 re-read, stripped (a reading made AFTER the d0v3 outputs were seen) ---
if same $I/d0_k7a.out $I/d0_k7b.out && [[ $(grep -c '^LOADED ' $I/d0_k7b.out) == 4 ]]; then echo "K7 PASS (stripped: identical; 4 passes loaded)"; else echo "K7 FAIL"; fi > $O/d0_k7_reread.out

# --- (2) the plants: exactly one line each, on coefficients K1's reading uses ---
awk 'BEGIN{d=0} /^C 1 2 3 / && !d {print "C 1 2 3 0x1p+0 0x1p+0"; d=1; next} {print}' $I/k7a_thin3.jet > $O/k7p_thin3_beta.jet
awk 'BEGIN{d=0} /^C 2 22 3 / && !d {print "C 2 22 3 0x4p+8 0x4p+8"; d=1; next} {print}' $I/k7a_set2.jet > $O/k7p_set2_beta.jet
{ echo "thin plant:"; diff $I/k7a_thin3.jet $O/k7p_thin3_beta.jet; echo "set plant:"; diff $I/k7a_set2.jet $O/k7p_set2_beta.jet; } > $O/d0_k7p_plants.diff
n1=$(diff $I/k7a_thin3.jet $O/k7p_thin3_beta.jet | grep -c '^>'); n2=$(diff $I/k7a_set2.jet $O/k7p_set2_beta.jet | grep -c '^>')
[[ $n1 == 1 && $n2 == 1 ]] || { echo "STOP: plant changed $n1 / $n2 lines, not 1 / 1"; exit 8; }

run K7p-thin ./d0_main kepler d0_specs/k7p2_thin.spec > $O/d0_k7p_thin.out 2>&1
run K7p-set  ./d0_main kepler d0_specs/k7p2_set.spec  > $O/d0_k7p_set.out 2>&1

# --- (3) K7p verdicts, against K7b (the same load path, unplanted) ---
B=$I/d0_k7b.out
{
  if ! same $B $O/d0_k7p_thin.out && lines_differ $B $O/d0_k7p_thin.out '^TCOEF q 1 row 1 k 1 ' && lines_differ $B $O/d0_k7p_thin.out '^K1COEF q 1 row 1 k 1 '; then
    echo "K7p-thin PASS (output differs; TCOEF q 1 row 1 k 1 and K1COEF q 1 row 1 k 1 differ)"; else echo "K7p-thin FAIL"; fi
  if ! same $B $O/d0_k7p_set.out && lines_differ $B $O/d0_k7p_set.out '^REM q 1 row 1 ' && lines_differ $B $O/d0_k7p_set.out '^K1 q 1 row 1 '; then
    echo "K7p-set PASS (output differs; REM q 1 row 1 and K1 q 1 row 1 differ)"; else echo "K7p-set FAIL"; fi
  for p in '^TCOEF q 1 row 1 k 1 ' '^K1COEF q 1 row 1 k 1 '; do echo "thin  K7b : $(grep -E "$p" $B)"; echo "thin  K7p : $(grep -E "$p" $O/d0_k7p_thin.out)"; done
  for p in '^REM q 1 row 1 ' '^K1 q 1 row 1 '; do echo "set   K7b : $(grep -E "$p" $B)"; echo "set   K7p : $(grep -E "$p" $O/d0_k7p_set.out)"; done
} > $O/d0_k7p_compare.out
cat $O/d0_cmp_selftest.out $O/d0_k7_reread.out $O/d0_k7p_compare.out
echo "CONTROLS v3a DONE $(date '+%F %T')"
