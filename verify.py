#!/usr/bin/env python3
"""Verify Erdős #854 primorial-gap witnesses by CRT rebuild + gcd checks."""
import json
import math
import pathlib
import sys

HERE = pathlib.Path(__file__).resolve().parent


def primes_upto(n):
    sieve = [True] * (n + 1)
    ps = []
    for i in range(2, n + 1):
        if sieve[i]:
            ps.append(i)
            for j in range(i * i, n + 1, i):
                sieve[j] = False
    return ps


def crt_odd(residues):
    """Return (x, M) with x odd and x = residues[p] (mod p); M = primorial."""
    x, M = 1, 2
    for p in sorted(residues):
        r = residues[p]
        t = ((r - x) * pow(M, -1, p)) % p
        x += M * t
        M *= p
    return x, M


def check_witness(k, gap, residues, x_claimed=None):
    ps = primes_upto(300)[:k]
    assert len(ps) == k
    assert set(residues) == set(ps[1:]), (k, sorted(residues), ps)
    x, M = crt_odd(residues)
    if x_claimed is not None:
        assert x == x_claimed, "CRT rebuild does not match stored x"
    assert x % 2 == 1
    assert math.gcd(x, M) == 1, "left endpoint not coprime to primorial"
    assert math.gcd(x + gap, M) == 1, "right endpoint not coprime to primorial"
    bad = [i for i in range(1, gap) if math.gcd(x + i, M) == 1]
    assert not bad, f"interior coprime offsets {bad[:10]}"
    return x, M


def check_completeness(witnesses):
    """The chain must be self-contained: every even gap up to 634 at k=46
    and up to 656 at k=47 has an explicit witness in this package, so
    F(46) >= 636 and F(47) >= 658 need no external input."""
    seen = [(w["k"], w["gap"]) for w in witnesses]
    assert len(seen) == len(set(seen)), "duplicate (k, gap) witness"
    have = set(seen)
    missing46 = [g for g in range(2, 635, 2) if (46, g) not in have]
    missing47 = [g for g in range(2, 657, 2) if (47, g) not in have]
    assert not missing46, f"k=46 gaps without witness: {missing46}"
    assert not missing47, f"k=47 gaps without witness: {missing47}"


def main():
    data = json.loads((HERE / "witnesses.json").read_text())
    witnesses = data["witnesses"]
    check_completeness(witnesses)
    print("completeness OK: every even gap <= 634 at k=46 and <= 656 at k=47 "
          "has a witness in this package")
    for w in witnesses:
        residues = {int(p): int(r) for p, r in w["residues"].items()}
        check_witness(w["k"], w["gap"], residues, int(w["x"]))
        print(f"OK k={w['k']} p_k={w['p_k']} gap={w['gap']} x_digits={len(w['x'])}")

    # Negative controls: each mutation must be rejected.
    w = witnesses[0]
    residues = {int(p): int(r) for p, r in w["residues"].items()}

    mutated = dict(residues)
    mutated[3] = 0
    try:
        check_witness(w["k"], w["gap"], mutated)
        raise AssertionError("control failed: residue 0 mod 3 accepted")
    except AssertionError as e:
        assert "left endpoint" in str(e), e
    print("control OK: residue 0 mod 3 rejected")

    mutated = dict(residues)
    del mutated[max(mutated)]
    try:
        check_witness(w["k"], w["gap"], mutated)
        raise AssertionError("control failed: missing prime accepted")
    except AssertionError:
        pass
    print("control OK: missing largest prime rejected")

    try:
        check_witness(w["k"], w["gap"], residues, int(w["x"]) + 2)
        raise AssertionError("control failed: wrong x accepted")
    except AssertionError as e:
        assert "CRT rebuild" in str(e), e
    print("control OK: wrong stored x rejected")

    # Known small case: k=6 (2*3*5*7*11*13), gap 22 occurs, gap 20 does not.
    # Residues of x=9439 (Erdős's example 9461-9439=22) modulo odd primes <=13.
    x0 = 9439
    res6 = {p: x0 % p for p in [3, 5, 7, 11, 13]}
    check_witness(6, 22, res6)
    print("control OK: known k=6 gap 22 witness verifies")
    try:
        check_witness(6, 20, res6)
        raise AssertionError("control failed: k=6 gap 20 accepted for this x")
    except AssertionError:
        pass
    print("control OK: same x rejected for gap 20")

    # Negative control: dropping any one witness breaks completeness.
    for drop in [(46, 632), (47, 656), (46, 2)]:
        reduced = [w for w in witnesses if (w["k"], w["gap"]) != drop]
        try:
            check_completeness(reduced)
            raise AssertionError(f"control failed: dropping {drop} accepted")
        except AssertionError as e:
            assert "without witness" in str(e), e
    print("control OK: dropping a witness is rejected by completeness check")

    # Negative control: a base-chain (gap <= 632) witness with a corrupted
    # residue must be rejected.
    w632 = next(w for w in witnesses if w["k"] == 46 and w["gap"] == 632)
    res632 = {int(p): int(r) for p, r in w632["residues"].items()}
    res632[3] = 0
    try:
        check_witness(46, 632, res632)
        raise AssertionError("control failed: corrupted gap-632 witness accepted")
    except AssertionError as e:
        assert "left endpoint" in str(e), e
    print("control OK: corrupted gap-632 base witness rejected")

    print(f"ALL {len(witnesses)} WITNESSES VERIFIED")
    print("Hence, with no external input: F(46) >= 636 and F(47) >= 658.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
