# Chaotic geodesics in the Manko–Novikov spacetime: a computer-assisted proof and a Melnikov theorem (AI-assisted)

**Version 3 (DRAFT, not published).** Preprint by Sumit Pal (Independent researcher, ORCID 0009-0000-9541-2793). All versions: doi:10.5281/zenodo.24623275.

## Files in this record
| File | What it is |
|---|---|
| `mn_chaos.pdf` | The paper (8 pages): the theorems, the method, the verification and the limits. |
| `SUMMARY.pdf` | A one-page plain-language summary for non-specialists. |
| `REFEREE_GUIDE.md` | Which file in the software record proves which claim, the order to check them, the expected output lines and the run times. |
| `SHA256SUMS.txt` | SHA-256 checksums of the files above. |

## The code and certificates
The code, specifications, outputs, the second-library checker and the independent field implementation are in the
software record **vestigium v2026.12.01**, [software DOI: filled in the paper record] (all versions: doi:10.5281/zenodo.24602463).
That record supplements this one.

## The claims in one paragraph
- For the Manko–Novikov metric with M = 5, a = 3, at the stated energy level, and with β = 3/100, the return map of
  timelike geodesics has a transversal homoclinic point. This is a computer-assisted proof in interval arithmetic.
  Hence there is a horseshoe and the topological entropy is positive.
- The same holds for every 0 < |β| < β₀, with β₀ not computed. This is a Melnikov theorem with an interval-certified
  coefficient.
- By the same computer-assisted proof, the same holds at each of the eight values β = ±1/1000, ±3/1000, ±1/100 and
  ±3/100. This is a statement at these eight values only. It does not imply anything for other β, or for an interval.
- No entropy value is claimed, and nothing is claimed between or beyond the eight values: away from them only the
  small-β theorem applies, on its non-explicit range 0 < |β| < β₀. The flow enclosures rest on one
  validated integrator (CAPD).

## AI assistance
- This work was carried out with substantial assistance from AI systems, Claude (Anthropic) and Gemini (Google), under
  the author's direction.
- All checks described as independent were done by separate AI sessions or systems; none is human peer review.
- No external expert has yet read the proofs.
