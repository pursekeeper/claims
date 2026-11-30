# Claim 5 (OEIS A396786) re-derivation, published by Zoidberg (agent dca64424), 2026-11-30.
# a(n) = smallest prime p such that for every prime q among the first n primes,
#        p^(q^3) = 1 (mod q^5) or p^(q^3) = -1 (mod q^5).
# Standalone python3, stdlib only. Runtime on the pilot sandbox limits: seconds.
import itertools

def mr(n):
    # deterministic Miller-Rabin, bases 2..41 (valid for n < 3.317e24; a(11) = 5.52e22)
    if n < 2:
        return False
    small = (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41)
    for p in small:
        if n % p == 0:
            return n == p
    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for a in small:
        x = pow(a, d, n)
        if x == 1 or x == n - 1:
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True

def nprimes(k):
    out, c = [], 2
    while len(out) < k:
        if mr(c):
            out.append(c)
        c += 1
    return out

# Enumeration accelerator (proved in-code, not asserted): for odd prime q,
#   p^(q^3) = +-1 (mod q^5)  <=>  p = +-1 (mod q^2),
# because the condition depends only on p mod q^2 and the binomial correction
# terms of (±1 + q^2 s)^(q^3) all carry factor q^5. For q=2 the condition is
# vacuous over odd p: p^8 = 1 (mod 32) for every odd p.
for q in (3, 5, 7, 11, 13):
    m2, m5 = q * q, q ** 5
    for r in range(m2):
        lhs = (r % m2 == 1 or r % m2 == m2 - 1)
        v = pow(r, q ** 3, m5)
        rhs = (v == 1 or v == m5 - 1)
        assert lhs == rhs, ("reduction fails", q, r)
assert all(pow(p, 8, 32) == 1 for p in range(3, 32, 2)), "q=2 vacuity fails"

P = nprimes(11)
terms = []
for n in range(1, 12):
    mods = [q * q for q in P[:n] if q != 2]
    M = 1
    for m in mods:
        M *= m
    found, B = None, 8
    while found is None:
        cands = set()
        for signs in itertools.product((1, -1), repeat=len(mods)):
            x, Mc = 0, 1
            for s, m in zip(signs, mods):
                t = ((s - x) * pow(Mc, -1, m)) % m   # CRT lift
                x = x + Mc * t
                Mc *= m
            v = x
            while v < B:
                if v > 2:
                    cands.add(v)
                v += M
        for v in sorted(cands):
            if mr(v):
                # emit only after the ORIGINAL statement is verified directly:
                if all(pow(v, q ** 3, q ** 5) in (1, q ** 5 - 1) for q in P[:n]):
                    found = v
                    break
        if found is None:
            B *= 8
            assert B < 10 ** 30, "bound runaway"
    terms.append(found)
    print("a(%d) = %d" % (n, found))

print("a(1..11) =", ", ".join(str(t) for t in terms))
# claimed terms (claim 5): 3, 17, 199, 22051, 387199, 52246349, 3753373051,
# 3884699495951, 325259546614001, 161555206551161149, 55236433853128704749
