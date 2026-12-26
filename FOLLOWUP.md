# Follow-up — Erdős #854 (2026-12-26)

Reviewer verdict on the original submission: PARTIAL. The 16 witnesses
passed, but the bounds F(46) ≥ 636 and F(47) ≥ 658 rested on the published
F(45) ≥ 634, which this package had not re-verified.

## What was added

A complete, self-contained base chain:

- **Every even gap g = 2, 4, …, 632 at k = 46 (199#)** now has an explicit
  witness (residues mod the odd primes ≤ 199, CRT starting point x) in
  `witnesses.json`. 44 of these came from an explicit sieve of integers
  ≤ 2·10⁷ coprime to 199# (the sieve starting point is recorded in the
  witness's `source` field); the remaining 272 were found with the existing
  heuristic `search.c` (seed and parameters recorded in each `source`
  field; e.g. gap 632: seed 632005, then seed 632082 after a first attempt
  left 1 uncovered offset).
- **Explicit lifts to k = 47 (211#)** of all 316 base witnesses (lift
  parameter t recorded in `source`), so every even gap ≤ 632 also has a
  directly checked witness at k = 47.
- Together with the original witnesses (634, 638, 640, 644 at k = 46;
  634–656 at k = 47) the package now contains **648 witnesses**: every even
  gap ≤ 634 at k = 46 and every even gap ≤ 656 at k = 47.

Therefore F(46) ≥ 636 and F(47) ≥ 658 now follow from this package alone,
with no external input. The earlier conditional phrasing has been removed
from README.md, SUBMISSION.md, ADVERSARIAL.md and results.json.

## Verification

- `verify.py` now first asserts **completeness** (every even gap ≤ 634 at
  k = 46, ≤ 656 at k = 47, no duplicates), then checks every witness by CRT
  rebuild + gcd of both endpoints and every interior point. New negative
  controls: dropping the (46, 632), (47, 656) or (46, 2) witness is
  rejected by the completeness check; corrupting the gap-632 base witness
  is rejected. The previous controls (residue 0 mod 3, missing largest
  prime, wrong stored x, k = 6 gap 22 accepted / gap 20 rejected) are kept.
- `alt_verify.c` (independent C residue-covering check, no CRT) verifies
  all 648 witnesses from `witnesses.txt`.
- Clean-copy run: see the commit message / results.json (package copied
  without `.git`, `./run.sh` and `sha256sum -c SHA256SUMS` run there).

## Limits (unchanged)

Finite partial result only. Erdős #854 remains open; no complete solution
and no prize claim. No exact F(k) value is claimed; gaps 636/642 at k = 46
and 658/660 at k = 47 were not found by heuristic search, which is not
evidence that they do not occur.

Submitter: David Balsa <davidbp87@gmail.com>. Consent: yes.
AI disclosure: produced by Muse (Meta) Spark 1.3 under David Balsa's
authorization; David did not personally check the mathematics.
Not peer reviewed.
