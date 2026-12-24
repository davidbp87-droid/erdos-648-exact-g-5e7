# Adversarial review — Erdős #648

- Patience invariant validated against brute-force DP (table rows n<=2000)
  and an independent Python sieve+patience recomputation to 200,000.
- Segmented P(a): remainder after removing prime factors <=sqrt(N) is 1 or
  prime (a<N); prime powers and a=p*q, q<p, handled by remainder branch.
- Witness chain checked term by term: a strictly increasing, <5*10^7,
  P(a) recomputed by trial division, strictly decreasing, length 4,029.
  This certifies g(5*10^7)>=4,029 independently of the DP; equality rests
  on the DP correctness argument plus small-case agreement.
- Negative controls: swapped witness terms / mutated P detected.
- Strict <n vs <=n convention flagged.

Clean-copy test: the package was copied to a fresh directory, hashes checked
against SHA256SUMS, and verify.py rerun there (see batch record).
