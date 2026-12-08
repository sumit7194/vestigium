#!/bin/zsh
# O1 split ladder runner (O1_SPLIT_LADDER_PREREG.md, 363ab85). Usage (from capd/): zsh split_run.sh LANES K1 [K2 ...]
# Every piece J of every K: ./wrap_dbl c0pped2 (Stage A spec, w 1e-2) split K J  -> dev_out/o1_split/p_K_J.out
#                           ./o1_stretch cloudp A K J                             -> dev_out/o1_split/cl_K_J.tsv
# Resumable: a piece whose .out already has a RESULT line (and whose cloud file ends with the T_stop row) is skipped.
# Up to LANES pieces at once; each writes its own files when it finishes. No caps, no timeouts. Inherits the launcher's nice.
emulate -L zsh
cd ${0:A:h} || exit 7
O=dev_out/o1_split; mkdir -p $O; SPEC=d0_specs/o1_A_w1e-2.spec
L=$1; shift; jobs_=()
for K in "$@"; do for (( J = 0; J < K; ++J )); do jobs_+=("$K $J"); done; done
echo "SPLITRUN start $(date '+%F %T') lanes $L pieces ${#jobs_}"
one() { local K=$1 J=$2 p=$O/p_$1_$2.out c=$O/cl_$1_$2.tsv
  if ! grep -q '^RESULT' $p 2>/dev/null; then ./wrap_dbl c0pped2 $SPEC 2 split $K $J > $p.part 2>&1; mv $p.part $p; fi
  if ! tail -1 $c 2>/dev/null | grep -q '^375.6345'; then ./o1_stretch cloudp A $K $J > $c.part 2>&1; mv $c.part $c; fi
  echo "PIECEDONE $(date '+%F %T') K $K J $J $(grep -E '^(WRAPEND|WRAPFAIL)' $p | head -1)"; }
for jb in "${jobs_[@]}"; do
  while (( $(jobs -r | wc -l) >= L )); do sleep 1; done
  one ${=jb} &
done
wait
echo "SPLITRUN done $(date '+%F %T')"
