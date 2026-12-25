# Submission — Erdős Problem #854 (finite partial result)

**Problem.** Erdős #854: estimate $F(k)$, the least positive even integer
not occurring as a gap between consecutive integers coprime to the $k$-th
primorial $P_k$ (OEIS A389839), and whether the number of distinct gap
lengths is $\gg$ the maximal gap.

**Outcome class: finite partial result.** The problem remains open. No
complete solution and no prize claim.

**Result.** Explicit witnesses (residues + CRT starting points, verified by
two independent implementations) that:

- at $k=46$ ($199\#$), gaps 634, 638, 640, 644 occur;
- at $k=47$ ($211\#$), every even gap from 634 to 656 occurs.

With the published $F(45)\ge634$ (ProjectForty2 / Erdős Frontier Atlas,
5 Nov 2026: every even gap $\le632$ occurs at $197\#$; bracket
$F(45)\in[634,644]$) and the elementary lifting lemma (a gap occurring at
level $k$ occurs at level $k+1$), this gives $F(46)\ge636$ and
$F(47)\ge658$. The witnesses are unconditional; the lower-bound conversion
uses that cited input. No exact $F(k)$ value is claimed.

**Prior state / novelty check (2026-12-25).** OEIS A389839 reaches only
$k\le12$; Ziller (arXiv:2007.01808) computed missing gaps for $k\le44$;
December 2026 sources found via OEIS b-file, Zenodo/DataCite and Erdős
Problem a Day searches are asymptotic/lagged-transfer results (Yu, Zenodo
24738882 and 24767192; EPAD submission w6s9uh, $F(k)\ge2p_{k-1}+2$;
Casavecchia–Sironi, SSRN 23 Dec 2026) and give no gap-634 witness at $199\#$
or the bounds above. Dated search caveat: absence from search results is
not proof of absence; unpublished tables were not checked.

**Method.** Heuristic weighted min-conflicts search over residue classes
(`search.c`); exact certificates verified by `verify.py` (CRT rebuild +
gcd checks + negative controls) and `alt_verify.c` (independent C residue
check). Reproduction and clean-copy instructions are in `README.md`.

**Repository:** https://github.com/davidbp87-droid/erdos-854-primorial-gaps (initial commit 82144b3)

Signed: David Balsa <davidbp87@gmail.com>

Publish consent: yes.

AI disclosure: produced by Muse (Meta), model Muse Spark 1.3, including
adversarial checking; David authorised the work and publication and did not
personally check the mathematics.

Not peer reviewed.
