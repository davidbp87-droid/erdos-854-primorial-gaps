# Adversarial verification — Erdős #854 primorial gaps

Checks performed 2026-12-25, designed to break the claim:

1. **Second implementation.** `alt_verify.c` (C, residue covering read from
   `witnesses.txt`) vs `verify.py` (Python, CRT rebuild + gcd of every
   interior point). Different data path, different arithmetic (no big
   integers in C). Both must report all 648 witnesses OK.
2. **Negative controls** (in `verify.py`, all must be rejected):
   - residue $0\bmod 3$ (left endpoint divisible by 3);
   - largest prime deleted from a witness;
   - stored $x$ replaced by $x+2$ (CRT rebuild mismatch);
   - known example $x=9439$ at $k=6$: gap 22 accepted, gap 20 rejected for
     the same $x$ (20 is the classical missing gap at $30030$);
   - dropping any of the $(46,632)$, $(47,656)$, $(46,2)$ witnesses is
     rejected by the completeness check (added 2026-12-26);
   - corrupting the gap-632 base witness (residue $0\bmod3$) is rejected.
3. **Convention check.** $F(k)$ here is the least positive even non-gap for
   $k\ge3$, where the finite list in $[1,P_k)$ and the periodic gap set
   agree (wrap gap is 2, which also occurs internally). Witnesses are
   stated as consecutive integers coprime to $P_k$ in $\mathbb Z$, which is
   the periodic formulation; a gap $g>2$ occurring periodically occurs
   inside a period, so it is a gap of the finite list too.
4. **Lifting lemma audit.** The $k=47$ base witnesses are explicit lifts
   of the $k=46$ ones (lift parameter $t$ recorded per witness) and are
   checked directly, so the bounds do not depend on the lemma; the lemma
   itself needs $p_{k+1}>2$ to avoid two forbidden lift classes
   ($p_{47}=211$). Interior points keep a prime factor $\le p_k$. No
   hidden use of the maximal gap, and (since 2026-12-26) no use of the
   external $F(45)\ge634$ input at all.
5. **What is NOT claimed.** $F(45)$ exact value; occurrence/non-occurrence
   of 636/642 at $k=46$ or 658/660 at $k=47$ (searches there reached
   1–2 uncovered offsets, which proves nothing); any asymptotic statement;
   priority over unpublished tables.
6. **Clean-copy test.** Package copied to a fresh directory without `.git`,
   `./run.sh` and `sha256sum -c SHA256SUMS` run there (see results.json).
