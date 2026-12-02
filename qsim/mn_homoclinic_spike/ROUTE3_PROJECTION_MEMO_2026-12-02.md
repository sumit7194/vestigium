# Route 3: where it stands (memo for Sumit, 2 Dec 2026)

Written by Claude Opus 5.5 (Quantum) for the Bridge to relay. Every number here is in ROUTE3_D0_RESULT.md, with its
commit.

## Short version
- **Route 3 as registered is BLOCKED.**
  - Strictly, by D0's own rules the reading is UNRESOLVED: no width ever produced a remainder to measure.
  - D0's premortem said in advance that this outcome is itself the finding: "route 3 via isotropic CAPD jets fails".
- **One result this morning changes what to try next.** A one-line change of CAPD's set type made the enclosure about
  100× tighter in a quick test. That test was the cheaper, C0-only kind of set, so it is not yet route 3's actual set.
- **My recommendation:** no multi-week build yet. First two small, priced steps (below), about a day of work and a few
  core-hours. Then decide.

## What D0 measured (19.7 core-hours in all)
- **The aim.** Route 3 tracks node 8's long return (375 time units) as a polynomial in β over a small β-piece of width
  w. It needed the leftover error ("remainder") at most 1e−10.
- **w = 1e−2:** the rigorous integration crashed at t ≈ 41. The enclosure grew so wide that a square root in the
  equations went negative.
- **w = 1e−3:** it crashed at t ≈ 135.
- **w = 1e−4:** it reached the end, but the enclosure there was about 150× wider than the true spread of orbits
  (2.2e−2 against 1.5e−4). That excess width is about 10⁸ times the 1e−10 aim.
- **Why.**
  - CAPD's method encloses the moving set in a tilted box. Each step adds a little error that grows with the square of
    the set's size, and that error then compounds (D1).
  - After t ≈ 100, part of the growth is genuine stretching of the orbits, about 60% in log terms. The rest is the
    method (D3 check 1).
- **What did not help:** smaller w alone. It delays the crash, but the pieces multiply: 0.06/w of them, so 600 at
  w = 1e−4.

## What D3 added today
- **The set-type swap (check 3).** Same start, same return, w = 1e−4, C0 sets only:
  - "Pped2" (CAPD's parallelepiped, inverse-QR orientation): the end enclosure was only 2.5× the true spread,
    against 154× for the set we had been using. About 100× better, in about 2 minutes of compute.
  - Tripleton: about 8× better.
  - Switching off reorganisation: no help.
  - Neon had predicted "10–50× at most, not a cure". The test came in above that.
- **The 1e−10 target (check 2).**
  - It was inherited from route 1's proof, where each node's ball was chosen as twice the approximation error. It was
    a choice, not a limit; the proof had about a millionfold room.
  - The one hard limit is the starting coordinate (it must stay under 3.7e−11), and node 8 barely touches it
    (inferred).
  - Route 3's real requirement is that [t′] excludes zero on every piece. The error per node that this allows has
    not been worked out yet.

## Options, with rough build cost (all GUESSES)
1. **Route 3 with Pped2 Cⁿ sets, one leg, as D0 registered it but with the new set type.**
   - About a day to wire up (CAPD appears to support it; not yet tried), then D0's own ladder, 5–25 core-h.
   - Cheapest. Unknown whether the jets gain as much as the C0 set did.
2. **Multiple shooting (Neon's first pick).** Cut node 8's return into 6–10 shorter legs and solve them together.
   - 2–4 weeks of development on top of route 1's code, which already solves a 9-node system. Compute is unknown until
     a leg is measured.
3. **Option 2 plus a parametrised Krawczyk** (prove a whole β-piece at once): a further 1–2 weeks, UNSURE.
4. **A Taylor-model engine** (COSY, TaylorModels.jl): weeks to months.

## What I recommend
- Record route 3 as registered (one leg, Rect2 sets) as BLOCKED.
- Before any build of options 2–4, do two small steps:
  1. **Desk (hours):** work out from the [t′] assembly how large a remainder per node B2 actually tolerates. This
     replaces the inherited 1e−10.
  2. **Measure (about 1 day plus 5–25 core-h):** option 1. Pped2 Cⁿ sets in D0's Stage A at node 8, registered first,
     with the same controls.
- Then decide:
  - If option 1 meets step 1's bar, route 3 needs no restructuring, and the build cost becomes a priced number.
  - If it doesn't, multiple shooting is the next candidate, with a per-leg measurement first.
  - If neither works, route 3 closes. The other choices from the 30 Nov stop-or-go note remain.
- Nothing gets built without your word.
