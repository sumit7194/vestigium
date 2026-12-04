# Zenodo preprint record, version 4: metadata (working file)

> **Working file.** This heading and this note are NOT part of the upload. Upload only the fields below, from
> "Resource type" through "Related identifiers".
>
> **Published** 2026-12-04 as version 4, doi:10.5281/zenodo.24817698 (all versions doi:10.5281/zenodo.24623275), with the five
> files of SHA256SUMS.txt (md5s at the Zenodo API equal to these files).

**Resource type:** Publication / Preprint
**Title:** Chaotic geodesics in the Manko–Novikov spacetime: a computer-assisted proof and a Melnikov theorem (AI-assisted)
**Creator:** Pal, Sumit (Independent researcher; ORCID 0009-0000-9541-2793)
**Version:** v4 (2026-12-04). v1: doi:10.5281/zenodo.24623276, 2026-11-28; v2: doi:10.5281/zenodo.24659743, 2026-11-29; v3: doi:10.5281/zenodo.24706112, 2026-12-01.
**Concept DOI (all versions):** 10.5281/zenodo.24623275
**License:** as v3 (unchanged). The software record is MIT.
**Files:** mn_chaos.pdf (preview), SUMMARY.pdf, REFEREE_GUIDE.md, README.md, SHA256SUMS.txt

## Description (abstract with sections)

**Result.**
- We prove that timelike geodesics of the Manko–Novikov spacetime, the Kerr black hole deformed by an anomalous mass
  quadrupole β, are chaotic on an energy level near an unstable spherical orbit.
- For mass M = 5, spin a = 3 and β = 3/100, the stable and unstable manifolds of a hyperbolic periodic orbit intersect
  transversally. So an iterate of the first-return map has a Smale horseshoe, and the reduced flow has positive
  topological entropy on a compact invariant set of that level.
- By a Melnikov-type argument resting on interval-certified Fourier coefficients at the same level, the same conclusion
  holds for every 0 < |β| < β₀ of either sign, with β₀ > 0 not computed.
- By the same computer-assisted proof, the conclusion also holds at each of the eight explicit values β = ±1/1000,
  ±3/1000, ±1/100 and ±3/100 (Theorem 3). This is a statement at these eight values only.
- **Version 4 corrects versions 1 to 3** (its section "Corrections to versions 1 to 3"):
  - Theorem 2's certificate had been computed at the level where r = 16 is exactly a double root, which differs from
    the printed decimals by less than 9.21·10⁻²² in E and 3.14·10⁻¹⁹ in L. It is recomputed at exactly the printed
    decimals, and passes with the same printed digits.
  - "First-return map" had not been certified; it now is, at the eight values (a separate computation), and for
    small β (an argument in Appendix A).
  - The entropy is stated for the reduced flow on a compact invariant set, and the horseshoe for an iterate; two
    lemmas gain a hypothesis the data satisfy.
  - No certified inequality of Theorems 1 and 3 changes.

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
- The flow enclosures rest on one validated integrator. The recomputed Melnikov certificate is compared with the
  earlier one only to 10⁻¹⁷, and one of its gates (G3) cannot be rerun from the software record.

**AI assistance.**
- This work was carried out with substantial assistance from AI systems, Claude (Anthropic) and Gemini (Google).
- All checks described as independent were done by separate AI sessions or systems, not by human peer review. No
  external expert has yet read the proofs.

**Code and certificates:** vestigium v2026.12.04, doi:10.5281/zenodo.24817536 (all versions 10.5281/zenodo.24602463). Versions 2 and 3's
runs are in v2026.11.28 (doi:10.5281/zenodo.24602464) and v2026.12.01 (doi:10.5281/zenodo.24706058).

## Keywords
computer-assisted proof; interval arithmetic; Manko–Novikov spacetime; bumpy black hole; geodesic chaos; transversal
homoclinic orbit; Smale horseshoe; topological entropy; Melnikov method; AI-assisted

## Related identifiers
| Relation | Identifier | Resource |
|---|---|---|
| isSupplementedBy | 10.5281/zenodo.24817536 | Software (vestigium v2026.12.04) |
| isSupplementedBy | 10.5281/zenodo.24706058 | Software (vestigium v2026.12.01; the runs of Theorems 1 and 3) |
| isNewVersionOf | 10.5281/zenodo.24706112 | This preprint, version 3 |
| cites | 10.1017/S0143385700009500 | Robinson 1988, Ergodic Theory Dynam. Systems 8 (cited, not read; as in the paper) |
| cites | 10.1515/9781400874842-006 | Smale 1965 (attribution only; not read; as in the paper) |
| cites | 10.1109/TC.2017.2690633 | Johansson 2017, Arb |
| cites | 10.1145/1236463.1236468 | Fousse et al. 2007, MPFR |
| references | https://www.imo.universite-paris-saclay.fr/~nonnenma/publis/Nonnen-notesSD.pdf | Nonnenmacher, Notes of the course on chaotic dynamical systems (lecture notes, version of 5 November 2009; Thm 6.17 read) |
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

| cites | 10.1103/PhysRevLett.103.111101 | Apostolatos, Lukes-Gerakopoulos & Contopoulos 2009 |
| cites | 10.1103/PhysRevD.100.103013 | Polcar & Semerák 2019 |
| cites | arXiv:0708.0628 | Gair, Li & Mandel (arXiv version of 10.1103/PhysRevD.77.024035) |
| cites | arXiv:1108.5057 | Contopoulos, Lukes-Gerakopoulos & Apostolatos (arXiv version) |
| cites | arXiv:1003.3120 | Lukes-Gerakopoulos, Apostolatos & Contopoulos (arXiv version) |
| references | 10.1038/s41586-020-2649-2 | NumPy (Harris et al. 2020); software used |
| references | 10.1038/s41592-019-0686-2 | SciPy 1.0 (Virtanen et al. 2020); software used |
| references | 10.7717/peerj-cs.103 | SymPy (Meurer et al. 2017); software used |
| references | https://flintlib.org | FLINT; software used |
| references | https://github.com/flintlib/python-flint | python-flint 0.9.0; software used |
| references | http://mpmath.org/ | mpmath 1.3.0; software used |

Every DOI above was resolved at Crossref, every arXiv id at arXiv and every URL fetched on 2026-12-04 (titles match the
bibliography); the two Zenodo identifiers of this project are its own records.
