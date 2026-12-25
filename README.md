# Erdős #854 — explicit primorial gaps 634 at 199# and 634–656 at 211# (finite partial)

**Outcome class: finite partial result. Erdős Problem #854 remains open; this
package does not solve it and claims no prize.**

## Problem

Let $P_k$ be the product of the first $k$ primes and let $F(k)$ be the least
positive even integer that does **not** occur as a gap between consecutive
integers coprime to $P_k$ (OEIS A389839). Erdős asked for an estimate of
$F(k)$ and whether the number of distinct gap lengths is $\gg$ the maximal
gap. Both asymptotic questions remain open.

## Result

Explicit witnesses (residue classes, with CRT-rebuilt starting points $x$ in
`witnesses.json`) show:

- **$k=46$ ($199\#$):** gaps **634, 638, 640, 644** occur between consecutive
  integers coprime to $P_{46}$.
- **$k=47$ ($211\#$):** every even gap **634, 636, 638, …, 656** occurs
  between consecutive integers coprime to $P_{47}$.

Combined with the previously published bound $F(45)\ge 634$ (every even gap
$\le 632$ occurs at $197\#$; ProjectForty2 / Erdős Frontier Atlas, 5 Nov 2026)
and the elementary lifting lemma below, this gives

$$F(46)\ge 636,\qquad F(47)\ge 658.$$

The witnesses themselves are unconditional; only the conversion to lower
bounds on $F(46),F(47)$ uses the cited $F(45)\ge634$ input, which is not
re-verified here. No exact value of $F(45)$, $F(46)$ or $F(47)$ is claimed:
the published bracket for $F(45)$ was $[634,644]$, and gaps 636/642 at
$k=46$ and 658/660 at $k=47$ were **not** found by our searches (that is not
evidence that they do not occur).

**Lifting lemma.** If an even gap $g$ occurs at level $k$ (witness $x$), it
occurs at level $k+1$: choose $t\bmod p_{k+1}$ avoiding the two classes with
$x+tP_k\equiv0$ or $x+g+tP_k\equiv0\pmod{p_{k+1}}$ (possible since
$p_{k+1}>2$); interior points still share a prime factor $\le p_k$ with
$P_{k+1}$. Hence $F(k)$ is non-decreasing and gaps $\le632$ occurring at
$k=45$ also occur at $k=46,47$.

## Prior state and novelty check (2026-12-25)

- OEIS A389839 lists $F(k)=6,8,12,16,20,28,32,42,48,60,68$ for
  $2\le k\le12$ (no $a(45)$ term; b-file does not reach these indices).
- Ziller (arXiv:2007.01808) computed missing gaps exhaustively for $k\le44$.
- ProjectForty2 (5 Nov 2026) raised the $k=45$ lower bound to $F(45)\ge634$
  with witnesses for gaps up to 632 at $197\#$; the Erdős Frontier Atlas
  records $F(45)\in[634,644]$ as "the first cell beyond public data", gaps
  634–640 without example at $k=45$, gap 642 occurring, maximal gap 642.
- December 2026 work found in searches on 2026-12-25 (Zenodo/DataCite,
  Erdős Problem a Day problem/report/submission pages, aiXiv) is asymptotic
  or lagged-transfer material (e.g. Yu, Zenodo 24738882 / 24767192, 2–3 Dec
  2026; a verified explicit bound $F(k)\ge2p_{k-1}+2$ for all $k$, EPAD
  submission w6s9uh, Dec 2026; Casavecchia–Sironi, SSRN, 23 Dec 2026). None
  of the sources found gives a gap-634 witness at $199\#$ or lower bounds
  $F(46)\ge636$ / $F(47)\ge658$. This is a dated search result, not a proof
  of absence; unpublished tables (e.g. Gerbicz/Ziller) were not checked.

## Method

For a target gap $g$ and prime limit $p_k$, choose residues $x\bmod p$ for
odd primes $p\le p_k$ with $x,x+g\not\equiv0\pmod p$ maximising coverage of
the even interior offsets $2,4,\dots,g-2$ (offset $i$ is covered if
$x+i\equiv0\pmod p$ for some $p$; odd offsets give even $x+i$). Search:
randomised greedy initialisation plus breakout-style weighted min-conflicts
local search (`search.c`, heuristic — no exhaustiveness claim). A zero
uncovered count is an exact certificate, converted to an explicit $x$ by CRT
($x$ odd).

Reproduce one witness deterministically:

```bash
cc -O2 -o search search.c -lm
nice -n 10 ./search 634 3000000 501 60 0.02 199
```

(restart 0 finds the $k=46$, gap-634 residues in `witnesses.json`.)

## Verification

```bash
./run.sh
```

- `verify.py` — independent Python check: CRT rebuild of each $x$ from the
  residues, $\gcd(x,P_k)=\gcd(x+g,P_k)=1$, and $\gcd(x+i,P_k)>1$ for every
  $1\le i<g$; negative controls (residue $0\bmod3$, missing largest prime,
  wrong stored $x$, known $k=6$ gap-22 example accepted / gap-20 rejected
  for the same $x$).
- `alt_verify.c` — separate C implementation checking the residue covering
  directly from `witnesses.txt` (no CRT, no big integers).

## Files

- `witnesses.json` / `witnesses.txt` — 16 witnesses (residues and $x$).
- `search.c` — heuristic search that found them.
- `verify.py`, `alt_verify.c`, `run.sh` — verification.
- `results.json`, `ADVERSARIAL.md`, `SUBMISSION.md`, `SHA256SUMS`.

## Limitations

Heuristic search; exact verification of the witnesses found. No claim that
gaps 636/642 at $k=46$ or 658/660 at $k=47$ do not occur, no exact $F(k)$
value, and nothing about the asymptotic questions in #854.
