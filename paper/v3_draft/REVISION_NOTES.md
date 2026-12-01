# Preprint version 3: DRAFT revision notes (local; NOT published; for the Bridge's read, then Sumit)

Drafted 2026-12-01 by Claude Opus 5.5 (office "Quantum"), on the Bridge's request.
- A new Zenodo version is a public record. Nothing here is published, committed or uploaded until Sumit approves the
  final text.
- Files in paper/v3_draft/: mn_chaos.tex/.pdf (7 pages; v2 was 6), SUMMARY.tex/.pdf (1 page), and this note.

## What changes from version 2
1. **Theorem 3 (new)**, stated with an explicit scope remark: transversality, hence a horseshoe, at each β ∈ B₈ =
   {±1/1000, ±3/1000, ±1/100, ±3/100}.
   - It is a statement at these eight values only. It does not imply anything for other β or for an interval.
   - β = 3/100 is Theorem 1.
2. **A new section, "Proof of Theorem 3"**, with Table 2: v_x, x_p and the relative width of t per β, rounded outward
   from o0/*/bvp.json.
   - It covers: the rebuilt program reproduced Theorem 1's dumps bit for bit; the widths were predicted beforehand;
     the signs follow t′(0) < 0; and at ±1/1000, t/β ∈ [−1.07, −0.94]·10⁻³ ∋ t′(0).
3. **The abstract** gains one sentence on Theorem 3, with "at these values only".
4. **Verification:**
   - the second-library checker covers Theorem 3, with the same verdicts;
   - the independent field comparison now covers β ∈ {0} ∪ B₈. Its worst relative difference is 5.4e−46, written
     "to 6·10⁻⁴⁶" (v2 said 4·10⁻⁴⁶ for {0, ±3/100});
   - "both proofs" becomes "all three proofs".
5. **Limits:** "Theorem 3 says nothing between its eight values."
6. **Reproducibility:** Theorem 3 costs ≈ 1.7–1.9 core-h per value.
7. **SUMMARY.tex:**
   - a third bullet ("by the same method at eight bumps … (those values only)");
   - in "Not claimed": "the eight-value result covers only those values";
   - **layout only:** top and bottom margins of 0.85 in and a compact bullet list, so it stays one page;
   - "the full paper … the software is archived at" shortened to "the paper … archived at".
8. **Version lines** read "Version 3 (DRAFT)". They become the real date and DOI at publication.

## Blocking items before any publication (each is Sumit's decision or needs a value)
- **A new software release.**
  - The Software citation (v2026.11.28, doi:10.5281/zenodo.24602464) does not contain Theorem 3's code or runs.
  - A new tagged release, i.e. a new Zenodo version of vestigium, is needed first, and its DOI goes into
    mn_chaos.tex's `Software` bibitem and SUMMARY.tex. Both are marked "NEW" in the draft.
- **REFEREE_GUIDE.md:** a "Theorem 3" section is needed:
  - files: OPTION0_PREREG.md, o0run.py, o0_run.sh, o0_tier1.py, o0/, OPTION0_RESULT.md, tier2a/compare_o0.py;
  - the run commands, and the expected lines (`RESULT bvp krawczyk CERTIFIED v_x excludes0 v_px excludes0` per point;
    `c0 REPRODUCED: True`; `ALL_FIRED: true`).
  - Drafted on request; not yet written.
- **ZENODO_DESCRIPTION.md and .zenodo.json:** the description and version for the new record.
- **Citations (cite-everything rule):** no new paper or software is used beyond v2's list. Kepler appears only in the
  route-3 D0 registration, not in the paper.

## Packet status (branch preprint-v3-packet, 2026-12-01)
- **(b) REFEREE_GUIDE:** drafted in paper/v3_draft/record/REFEREE_GUIDE.md. It adds a new §1b "Theorem 3" (the
  per-value commands, expected lines and v_x table, the reproduction control and the write-up), and Theorem 3 items in
  §3 (Arb) and §4 (field).
- **(c) The paper record:** paper/v3_draft/record/ZENODO_DESCRIPTION.md and README.md (version 3 draft).
- **(c) The software record:** on this branch, .zenodo.json carries the eight-value result, its files and its checks.
  RELEASE_NOTES_NEXT_DRAFT.md drafts the new version's notes, and CITATION.cff's abstract adds the eight values.
- **Still placeholders, filled at release:** the new software version tag, its DOI and its date. They go into
  CITATION.cff (version, doi, date-released), mn_chaos.tex's Software bibitem, SUMMARY.tex, the record README and
  ZENODO_DESCRIPTION, and the release-notes filename. The paper record's SHA256SUMS.txt is recomputed at publication.
- **Nothing goes to Zenodo before Sumit's word.**
