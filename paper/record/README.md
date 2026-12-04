# Chaotic geodesics in the Manko–Novikov spacetime: a computer-assisted proof and a Melnikov theorem (AI-assisted)

**Version 4 (4 December 2026).** Preprint by Sumit Pal (Independent researcher, ORCID 0009-0000-9541-2793). All versions: doi:10.5281/zenodo.24623275.

**Version 4 corrects versions 1 to 3.** Its section "Corrections to versions 1 to 3" says what was wrong, what is
unaffected and what is weaker. In short: Theorem 2's key coefficient is now certified at exactly the printed energy
and angular momentum (before, at a level differing from them by less than 9.21e−22 and 3.14e−19); the step that the
map is the first return is now certified at the eight values of Theorem 3 and argued for small β; and the entropy is
stated for the reduced flow on a compact invariant set.

## Files in this record
| File | What it is |
|---|---|
| `mn_chaos.pdf` | The paper (12 pages): the theorems, the method, the verification, the limits and the corrections. |
| `SUMMARY.pdf` | A short plain-language summary for non-specialists. |
| `REFEREE_GUIDE.md` | Which file in the software record proves which claim, the order to check them, the expected output lines and the run times. |
| `SHA256SUMS.txt` | SHA-256 checksums of the files above. |

## The code and certificates
The code, specifications, outputs and checkers are in the software record **vestigium v2026.12.04**, doi:10.5281/zenodo.24817536 (all
versions: doi:10.5281/zenodo.24602463). That record supplements this one. One gate of the recomputed Melnikov
certificate (G3) compares with an outside implementation that is not in the record, so it cannot be rerun from the
record; the release notes explain this.

## The claims in one paragraph
- For the Manko–Novikov metric with M = 5, a = 3, at the stated energy level, and with β = 3/100, the first-return map
  of timelike geodesics has a transversal homoclinic point. This is a computer-assisted proof in interval arithmetic.
  Hence an iterate of the map has a horseshoe, and the reduced flow has positive topological entropy on a compact
  invariant set.
- The same holds for every 0 < |β| < β₀, with β₀ not computed. This is a Melnikov theorem with an interval-certified
  coefficient, computed at the same level.
- By the same computer-assisted proof, the same holds at each of the eight values β = ±1/1000, ±3/1000, ±1/100 and
  ±3/100. This is a statement at these eight values only. It does not imply anything for other β, or for an interval.
- No entropy value is claimed, and nothing is claimed between or beyond the eight values: away from them only the
  small-β theorem applies, on its non-explicit range 0 < |β| < β₀. The flow enclosures rest on one validated
  integrator (CAPD).

## AI assistance
- This work was carried out with substantial assistance from AI systems, Claude (Anthropic) and Gemini (Google), under
  the author's direction.
- All checks described as independent were done by separate AI sessions or systems; none is human peer review.
- No external expert has yet read the proofs.
