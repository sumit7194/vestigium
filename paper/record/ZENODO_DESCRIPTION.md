# Zenodo preprint record, version 3: metadata (working file)

> **Working file.** This heading and this note are NOT part of the upload. Upload only the fields below, from
> "Resource type" through "Related identifiers".

**Resource type:** Publication / Preprint
**Title:** Chaotic geodesics in the Manko–Novikov spacetime: a computer-assisted proof and a Melnikov theorem (AI-assisted)
**Creator:** Pal, Sumit (Independent researcher; ORCID 0009-0000-9541-2793)
**Version:** v3 (2026-12-01). v1: 2026-11-28; v2: doi:10.5281/zenodo.24659743, 2026-11-29.
**Concept DOI (all versions):** 10.5281/zenodo.24623275
**License:** as v2 (unchanged). The software record is MIT.
**Files:** mn_chaos.pdf (preview), SUMMARY.pdf, REFEREE_GUIDE.md, README.md, SHA256SUMS.txt

## Description (abstract with sections)

**Result.**
- We prove that timelike geodesics of the Manko–Novikov spacetime, the Kerr black hole deformed by an anomalous mass
  quadrupole β, are chaotic on an energy level near an unstable spherical orbit.
- For mass M = 5, spin a = 3 and β = 3/100, the stable and unstable manifolds of a hyperbolic periodic orbit intersect
  transversally. So the return map has a Smale horseshoe, and the geodesic flow on that level has positive topological
  entropy.
- By a Melnikov-type argument resting on an interval-certified Fourier coefficient, the same conclusion holds for every
  0 < |β| < β₀ of either sign, with β₀ > 0 not computed.
- **New in version 3:** by the same computer-assisted proof, the conclusion also holds at each of the eight explicit
  values β = ±1/1000, ±3/1000, ±1/100 and ±3/100 (Theorem 3).
  - This is a statement at these eight values only. It does not imply chaos for other β, or for every β in an
    interval.
  - The rebuilt program reproduced the β = 3/100 enclosures bit for bit before the new values were run.

**Method.**
- The first result is a computer-assisted proof in interval arithmetic (CAPD, 128-bit MPFR).
- It uses a Newton–Krawczyk argument for a reversibility-symmetric boundary-value problem, and a cone lemma for the local
  unstable manifold. The criterion "the unstable tangent at the symmetric point is neither horizontal nor vertical" is
  certified: the tangent's horizontal component is about 3×10⁻⁵ of its length, roughly 500 times the enclosure error.

**Verification.**
- The same code applied to Kerr (β = 0) correctly finds no transversality.
- A field with one β² term removed gives a different certificate.
- The validator reproduces a published computer-assisted homoclinic proof in the restricted three-body problem.
- Every decision of Theorems 1 and 3 and of controls (i)–(iii) was re-evaluated from exact dumps in a second arithmetic
  library (Arb). This covers the decisions made after integration; the integration itself rests on CAPD.
  Planted errors were rejected.
- The field was re-derived from the published metric by a separate implementation, and agrees to about 6×10⁻⁴⁶
  relative (at the 160-bit working precision) at β = 0 and at all eight values of Theorem 3.
- The decision rules and expected outcomes were fixed before each computation.

**Limits.**
- No entropy value is claimed. One level, one spin and one orbit family are treated, and β₀ is not explicit.
  Theorem 3 says nothing between or beyond its eight values, where only the small-β theorem applies, on its
  non-explicit range.
- The flow enclosures rest on one validated integrator.

**AI assistance.**
- This work was carried out with substantial assistance from AI systems, Claude (Anthropic) and Gemini (Google).
- All checks described as independent were done by separate AI sessions or systems, not by human peer review. No
  external expert has yet read the proofs.

**Code and certificates:** vestigium v2026.12.01, doi:10.5281/zenodo.24706058 (all versions 10.5281/zenodo.24602463).
Version 2's runs are in v2026.11.28, doi:10.5281/zenodo.24602464.

## Keywords
computer-assisted proof; interval arithmetic; Manko–Novikov spacetime; bumpy black hole; geodesic chaos; transversal
homoclinic orbit; Smale horseshoe; topological entropy; Melnikov method; AI-assisted

## Related identifiers
| Relation | Identifier | Resource |
|---|---|---|
| isSupplementedBy | 10.5281/zenodo.24706058 | Software (vestigium v2026.12.01) |
| isNewVersionOf | 10.5281/zenodo.24659743 | This preprint, version 2 |
| cites | 10.1103/PhysRevD.77.024035 | Gair, Li & Mandel 2008 (MN metric form) |
| cites | 10.1103/PhysRev.174.1559 | Carter 1968 (the Carter constant) |
| cites | 10.1088/0264-9381/9/11/013 | Manko & Novikov 1992 (the MN metric) |
| cites | 10.1090/conm/198/02519 | Robinson 1996 (Melnikov method for autonomous Hamiltonians) |
| cites | arXiv:2205.03922 | Capiński, Kepley & Mireles James, "Computer assisted proofs for transverse collision and near collision orbits in the restricted three body problem" (the validator control) |
| cites | 10.1016/j.cnsns.2020.105578 | Kapela, Mrozek, Wilczak & Zgliczyński, CAPD::DynSys, Commun. Nonlinear Sci. Numer. Simul. 101 (2021) 105578 (the journal DOI, as in the published record) |
| cites | 10.1007/BF02096667 | Moeckel 1992 |
| cites | 10.1088/0264-9381/9/12/004 | Bombelli & Calzetta 1992 |
| cites | 10.1088/0951-7715/9/1/001 | Delshams & Ramírez-Ros 1996 |
| cites | 10.1016/j.jde.2023.03.053 | Capiński, Kepley & Mireles James, J. Differential Equations 366 (2023) 132–191 (the journal version of arXiv:2205.03922) |
| cites | 10.1103/PhysRevD.67.084027 | Mino 2003 (Mino time) |
| cites | 10.1007/s102080010025 | Zgliczyński 2002 (the C¹-Lohner algorithm) |
| cites | 10.1103/PhysRevD.81.124005 | Lukes-Gerakopoulos, Apostolatos & Contopoulos 2010 |
| cites | 10.1142/S0218127411029768 | Contopoulos, Lukes-Gerakopoulos & Apostolatos 2011 |
| cites | 10.1088/0264-9381/14/5/026 | Letelier & Vieira 1997 |
