# Route 1: stop or go (note for Sumit, via the Bridge; 2026-11-30)

Development only, no claims. The details are in ROUTE1_DEV_LOG.md, entries D5c and D5d.

**What route 1 is for.** Step A proves t′(0) ≠ 0, so the result holds for all *sufficiently small* β (both signs), but
gives no number. Route 1 would replace "sufficiently small" with a stated β₀. One pass at w = 1e−8 would give
β₀ = 1e−8: a number, but a tiny one.

**Best measured result (w = 1e−8, the Kerr end).**
- Every certificate in the pass holds: the frame fixed point, the half BVP, the reach (64% margin) and det(D_k) ∋ 1.
- But [t′] = −1.002e−3 with a width of 0.295, so its rel_width is 295 and 0 lies inside it.
- The midpoint agrees with Step A to 0.1%.
- 3 h on 1 core.

**Why it is so wide.** Two enclosure losses, both found and measured:
1. **D² over the node sets.** The current C² form reaches 1e−2 relative. A C³ form measured at one node reaches
   1.4e−6 (about 8000× better).
2. **The β-slope of the BVP solution (X′).** It is enclosed about 4000× wider than its true variation. Float X″ ≈ 1.5
   shows this. The loss comes from evaluating −DF⁻¹F_β over a set; it is not in the dynamics.

**Best realistic width (inferred, not measured).**
- Fixing only (1) gives rel_width ≈ 12–60. That is still uninformative.
- Fixing both gives an order of 1e−3 to 1e−2. That is *around* the registered 1% bar, and I cannot say which side.
- The true t″ is unmeasured, and may be a third floor.

**Growth and cost.**
- The widths grow linearly with w: at 1e−6 about 100× wider (rel 0.1–1), at 1e−4 about 10⁴× (uninformative).
- One pass with both fixes is about 7 h on 1 core (an estimate, not a limit). Covering [0, β₀] takes β₀/w passes.

**The two bars, kept apart.**
- The registered 1% bar (A1) decides whether route 1 is *informative* for the scaling projection. It is not relaxed
  here.
- The proof only needs 0 ∉ [t′] (rel_width < 2). Even that fails today. Both fixes would probably meet it at 1e−8, and
  perhaps at 1e−6.

**Recommendation: (b).**
- Record route 1 as *not informative at the registered 1% bar with the registered (C²) enclosures*. Measured:
  rel_width 295.
- Move to Route 3 (Taylor models). Taylor models carry the β-dependence natively, which is exactly the dependency loss
  found here.
- The alternative (a′): one amendment registering both new forms (C³ D² and a mean-value X′), then one ~7 h
  development pass at 1e−8, to *measure* where the width lands. That would be a measurement for the record, with the
  bar unchanged. I'd take (a′) only if the record is wanted. The explicit β₀ it could buy (≲ 1e−6) is small.
