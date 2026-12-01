# Preprint version 3: revision notes (DRAFT; local branch preprint-v3-packet; NOT published)

Drafted 2026-12-01 by Claude Opus 5.5 (office "Quantum"). Revised the same day after two reads: Neon's
(TheBridge/fleet/reads/neon_quantum_v3_referee_2026-12-01.md) and a cold read by a fresh Opus agent, summarised by the
Bridge. Both read MINOR FIXES.
- **A new Zenodo version is a public record.** Nothing here is published until Sumit approves the final text.
- **The order at publication:**
  1. the new vestigium software release;
  2. its DOI filled into the placeholders below;
  3. this paper.
- **Files in paper/v3_draft/:** mn_chaos.tex/.pdf (8 pages; v2 was 6), SUMMARY.tex/.pdf (1 page), fig_splitting.pdf,
  this note, and record/ (README.md, REFEREE_GUIDE.md, ZENODO_DESCRIPTION.md).

## What is new in version 3
1. **Theorem 3:** transversality, hence a horseshoe and positive topological entropy, at each
   β ∈ B₈ = {±1/1000, ±3/1000, ±1/100, ±3/100}.
   - The statement says "a hyperbolic fixed point w_β near r ≈ 16", not "the continuation".
   - The dynamical conclusions are stated directly.
   - A Remark says that away from the listed values only Theorem 2 applies, and only on 0 < |β| < β₀ with β₀ not
     computed. It also says why eight values and not an interval.
2. **Section 5, "Proof of Theorem 3":**
   - what is unchanged (the program, its settings, Lemmas 1–2), and what differs: m = 9 fixed, and the float
     starting data recomputed per β;
   - the certificate ranges over the seven new values:
     - fixed point: Y ≤ 1.3e−21, Z ≤ 1.8e−8;
     - cone: μ ≥ 26.82, ν ≤ 0.83, L_c ∈ [1.03, 1.11]e−2, δ\* ∈ [3.70, 3.73]e−11;
     - BVP: Y ≤ 7.1e−16, Z ≤ 3.2e−4, r ≤ 1.1e−14;
   - the domain and energy-shell checks at every step, and v_px ∈ [−3.846, −3.679]e11;
   - **Table 2 (new):** per β, x_w with |w_β − (x_w, 0)|∞ ≤ 1.1e−19, L_c, δ\*, and BVP Y, Z, r;
   - **Table 3:** per β, v_x, v_px, x_p and the relative width of t.
   - Every printed value is rounded in the safe direction: enclosures outward, upper bounds up, δ\* down.
3. **The cone lemma's proof is now in the paper**, with its step (3) repaired after the cold re-read.
   - Γ is now the component of W^u(p\*) ∩ A in the intrinsic topology, not of the local W ∩ A. That is because P maps W
     into W^u(p\*), not into W.
   - The same-side clause is stated explicitly.
   - The same gap is in the record (A11 and A12.3), now with an appended erratum in PREREG.md; no constant or result
     changes.
   - It sits after Lemma 2, transcribed from PREREG.md A11 with the wording fix adopted at A11's non-author read (A12):
     "the contrapositive of (1)" replaces "M⁻¹ maps K^c into K^c".
4. **Abstract:** one sentence on Theorem 3, and "the decision arithmetic of the first and third proofs".
5. **Verification:**
   - The Arb re-check now covers Theorem 3. It is stated that it covers every decision made after integration on
     CAPD's dumped enclosures, while the integration itself rests on CAPD.
   - The field comparison uses "the same 97 points along the reference orbit, for each β ∈ {0} ∪ B₈".
   - The resolved reading of GLM eq. (3h) is printed.
6. **Limits:** "says nothing between or beyond its eight values, where only Theorem 2 applies, on its non-explicit
   range".
7. **Reproducibility:** "about 1.7–1.9 core-hours per new value".
8. **References:**
   - New: Mino 2003, LGAC 2010, Zgliczyński 2002.
   - LV gains pages 1249–1257. CLA gains pages 2261–2277 and its DOI. CKMJ gains its journal version.
   - Each is listed below with how it was verified.

## Corrections to version 2 (published), made here
- **Theorem 1's fixed point.**
  - v2 printed |w − (2.784144616590083788, 0)|∞ ≤ 10⁻¹⁹. But the certified centre is 2.784144616590083788338…, so the
    printed point is 3.4e−19 from it, and the true bound for that printed point is ≈ 4.4e−19, not 1e−19.
  - v3 prints 2.78414461659008378834 with bound 1.1e−19.
- **Table 1, values printed in the unsafe direction**, now rounded safely:

  | entry | v2 | v3 |
  |---|---|---|
  | MN v_x | [1.1245, 1.1300]e7 | [1.1244, 1.1301]e7 |
  | Kerr v_x (also in Verification (i)) | [−2.24, 2.24]e4 | [−2.244, 2.244]e4 |
  | sab v_x | [1.1243, 1.1298]e7 | [1.1242, 1.1298]e7 |
  | sab fixed-point Z | 2.4e−8 | 2.5e−8 |
  | sab L | 1.202e−2 | 1.203e−2 |
  | Kerr δ\* | 3.721e−11 | 3.720e−11 (it was overstated) |
  | half-BVP Y | 7.8 / 6.6 / 7.8 e−16 | 7.9 / 6.7 / 7.9 e−16 |
  | half-BVP Z | 3.4 / 3.0 / 3.4 e−4 | 3.5 / 3.0 / 3.5 e−4 |
  | Kerr r | 1.0e−14 | 1.1e−14 |

  - The caption states the convention.
- **Theorem 1's text:**
  - the fixed-point radius is printed as the certified value 1.000…01e−19 (also in Theorem 3's proof), and the BVP radius
    as the certified 1.197452…e−14, with uniqueness in that ball (it was "r = 1.20e−14: a unique solution");
  - Z = 3.42e−4 → 3.43e−4;
  - v_x ∈ [1.12449, 1.13004]e7 → [1.12448, 1.13004]e7;
  - v_px [−3.58821, −3.58821]e11 → [−3.58822, −3.58821]e11;
  - "v_x/|v| ≈ 3.13e−5" (the midpoint is 3.1416e−5) is replaced by "t = v_x/v_px ∈ [−3.1494, −3.1338]e−5 agrees to 0.5%
    with a floating-point value (−3.1258e−5)", with the reason.
- **The proof of Theorem 2:**
  - The float slopes t/β were printed without their minus signs (−1.0119e−3, −1.0419e−3).
  - The ~0.5% offset of the second from the rigorous enclosure is now explained: single float runs carry an absolute
    noise of ≈ 4e−7 in t (measured by repeated runs, FLOAT_SCAN_T_RESULT.md), about 1% of |t| at β = 3e−2. The second
    value lies 0.26% beyond the edge of the rigorous enclosure (0.5% from its midpoint).
- **SUMMARY:** Kerr "finds no chaos" → "finds no certified transversality".

## References added or completed (cite-everything rule): how each was verified
- **Mino 2003**, Phys. Rev. D 67, 084027, doi:10.1103/PhysRevD.67.084027.
  - Metadata: Crossref.
  - **Read at source** (arXiv gr-qc/0302075 v1, p. 3): "we use λ as an orbital parameter related with the proper time τ
    by τ = ∫₀^λ dλ ρ²", with ρ² = r² + a² cos²θ. This is our Σ, so dτ = Σ dλ as cited.
- **Zgliczyński 2002**, "C¹ Lohner algorithm", Found. Comput. Math. 2(4) 429–465, doi:10.1007/s102080010025.
  - Metadata: Crossref.
  - Cited only for the name and source of the C¹-Lohner set representation CAPD uses (the title).
- **Lukes-Gerakopoulos, Apostolatos & Contopoulos 2010**, Phys. Rev. D 81, 124005, doi:10.1103/PhysRevD.81.124005.
  - Metadata: Crossref.
  - Abstract read (arXiv 1003.3120): resonance plateaus in the frequency ratio for a perturbed Kerr metric. Cited
    beside GLM and ALC for exactly that sentence.
- **LV**, pages 1249–1257 (Crossref). **CLA**, IJBC 21(8) 2261–2277, doi:10.1142/S0218127411029768 (Crossref).
- **CKMJ**, journal version J. Differential Equations 366 (2023) 132–191, doi:10.1016/j.jde.2023.03.053 (Crossref).
  - The theorem numbers we cite were checked in the arXiv version. The entry says so; the journal numbering is not
    checked.
- **Not added, with the reason:**
  - **Lohner 1987** (the book chapter): its metadata could not be verified (zbMATH's API did not find it; no DOI).
  - **Zgliczyński 2009 (cone conditions):** the paper is not used. Our cone lemma is self-contained and was written
    because that paper could not be read at source.
  - **Levin & Perez-Giz 2009:** its exact separatrix is for EQUATORIAL Kerr orbits (abstract). Ours is inclined, so the
    text does not rely on it.
  - **Dubeibe et al. 2007:** not about Manko–Novikov, and not relied on.
  - **Devaney 1976 and Bowen–Walters 1972:** the proofs do not use them. Lemma 1 is proved in the text, and the
    flow-entropy step is the standard bounded-return-time argument.
  - **GMP 6.3.0:** gmplib.org was unreachable (HTTP 000) on 2026-12-01, as on 2026-11-29, so its citation request could
    not be checked. The version stays listed without a citation, as in v2.

## Placeholders (state at the software release v2026.12.01)
- **Merged to main and tagged v2026.12.01** (Sumit's go, 2026-12-01). A release cannot contain its own DOI, so inside
  this folder the software DOI reads "[software DOI: filled in the paper record]" in these places:
  - mn_chaos.tex (the Software bibitem);
  - SUMMARY.tex, where it reads "(DOI in the paper record)" to keep the page count at one;
  - record/README.md, record/ZENODO_DESCRIPTION.md and record/REFEREE_GUIDE.md.
- **The paper record (preprint v3) carries the filled DOI.** Its version lines ("Version 3 (DRAFT)") and
  SHA256SUMS.txt are finalised there too.

## Packet status
- **(b) REFEREE_GUIDE:** a §1b "Theorem 3" section, with the measured pass timings (fp 6.5–7.8 min, cone 4.7–5.8 min,
  bvp 68.7–80.1 min; 1.34–1.52 h per value), plus Theorem 3 items in §3 (Arb) and §4 (field).
- **(c) The paper record:** record/README.md and record/ZENODO_DESCRIPTION.md. The Arb sentence is scoped to Theorems 1
  and 3 and controls (i)–(iii), and the scope says "between or beyond".
- **(c) The software record:** .zenodo.json, RELEASE_NOTES_NEXT_DRAFT.md ("two inside, five below"; Arb scoped), and
  CITATION.cff's abstract.
- **On this branch, qsim/mn_homoclinic_spike/OPTION0_RESULT.md:**
  - the v_x column is rounded outward and the widths up;
  - the Tier-1 JSON paths are made explicit;
  - "three inside, four below" is corrected to two and five;
  - the L, δ\* and Y ranges are corrected.
  - main gets this at merge.
