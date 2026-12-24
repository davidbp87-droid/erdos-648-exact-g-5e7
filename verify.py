#!/usr/bin/env python3
"""Independent stdlib verifier for Erdős #648 census.
- Brute-force DP for g(n), n in table with n<=2000.
- Independent Python patience+sieve recomputation up to 200000.
- Witness chain for g(5*10^7)=4029 checked term by term (P by trial division).
- Negative controls.
"""
import csv, math
from pathlib import Path
ROOT = Path(__file__).resolve().parent

def primes_upto(n):
    sieve = bytearray(b"\x01")*(n+1); sieve[0:2] = b"\x00\x00"
    for i in range(2, int(n**0.5)+1):
        if sieve[i]: sieve[i*i::i] = b"\x00"*len(sieve[i*i::i])
    return [i for i in range(n+1) if sieve[i]]

PRIMES = primes_upto(10000)
def P(m):
    r = 1; x = m
    for p in PRIMES:
        if p*p > x: break
        while x % p == 0: r = p; x //= p
    return max(r, x)

def g_brute(n):
    ps = [P(a) for a in range(2, n)]
    dp = [1]*len(ps)
    for i in range(len(ps)):
        for j in range(i):
            if ps[j] > ps[i] and dp[j]+1 > dp[i]: dp[i] = dp[j]+1
    return max(dp, default=0)

def g_patience(N):
    # sieve greatest prime factor up to N
    gpf = list(range(N))
    for p in primes_upto(N-1):
        for m in range(p, N, p): gpf[m] = p
    d = [10**18]
    out = {}
    for a in range(2, N):
        x = gpf[a]
        lo, hi = 0, len(d)-1
        while lo < hi:
            mid = (lo+hi+1)//2
            if d[mid] > x: lo = mid
            else: hi = mid-1
        if lo+1 == len(d): d.append(x)
        elif x > d[lo+1]: d[lo+1] = x
        out[a+1] = len(d)-1
    return out

def check_chain(chain, N):
    assert all(2 <= a < N for a, _ in chain)
    assert all(chain[i][0] < chain[i+1][0] for i in range(len(chain)-1)), "a not increasing"
    for a, pa in chain:
        assert P(a) == pa, (a, pa, P(a))
    assert all(chain[i][1] > chain[i+1][1] for i in range(len(chain)-1)), "P not decreasing"
    return True

def main():
    rows = {int(r["n"]): int(r["g_n"]) for r in csv.DictReader(open(ROOT/"data/g_values.csv"))}
    for n, g in rows.items():
        if n <= 2000:
            assert g_brute(n) == g, (n, g, g_brute(n))
    print("brute-force DP agreement for table rows n<=2000: OK")
    mine = g_patience(200000)
    for n, g in rows.items():
        if n <= 200000:
            assert mine[n] == g, (n, g, mine[n])
    print("independent Python recomputation agreement up to 200000: OK")
    chain = []
    for line in open(ROOT/"data/witness.txt"):
        if line.startswith("#"): continue
        a, pa = line.split(); chain.append((int(a), int(pa)))
    assert len(chain) == 4029 == rows[50000000]
    check_chain(chain, 50000000)
    print(f"witness chain length {len(chain)}, a increasing, P strictly decreasing "
          f"({chain[0][1]} -> {chain[-1][1]}): OK")
    ratio = 4029/math.sqrt(50000000/math.log(50000000))
    print(f"g(5e7)/sqrt(5e7/log 5e7) = {ratio:.12f}")
    # negative controls
    bad = chain.copy(); bad[100], bad[101] = bad[101], bad[100]
    try:
        check_chain(bad, 50000000); raise SystemExit("negative control 1 FAILED")
    except AssertionError:
        print("negative control (swapped witness terms): detected OK")
    bad2 = chain.copy(); bad2[0] = (bad2[0][0], bad2[0][1]+1)
    try:
        check_chain(bad2, 50000000); raise SystemExit("negative control 2 FAILED")
    except AssertionError:
        print("negative control (mutated P value): detected OK")
    print("ALL CHECKS PASSED")

if __name__ == "__main__":
    main()
