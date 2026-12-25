# Submission — Erdős #648 — exact g(n) to n=5*10^7 and empirical constant

Repository: https://github.com/davidbp87-droid/erdos-648-exact-g-5e7

## Problem and status
g(n) = largest t with 2<=a1<...<at<n and P(a1)>...>P(at), P = greatest
prime factor. Estimate g(n). Cambie (2025) proved g(n) ~ (n/log n)^{1/2} in
order, and asked whether g(n) ~ c (n/log n)^{1/2}; his proof gives
2<=c<=2*sqrt(2) if c exists. The constant question remains open
(erdosproblems.com/648, proof claims 0 when checked). OEIS: A391750.

## Result
Exact g(n) for all n<=50,000,000 (values at powers of 2 and 10 in
data/g_values.csv). Headlines:
- g(10^6)=645, ratio 2.397414811808; g(10^7)=1,891, ratio 2.400758046835;
  g(5*10^7)=4,029, ratio 2.399034112541, where ratio=g(n)/sqrt(n/ln n).
- Maximum ratio over 10<=n<=5*10^7 is 2.429252507356 at n=25,601 (g=122).
- Explicit optimal witness chain of length 4,029 for g(5*10^7) in
  data/witness.txt (P decreasing from 17,386,799 to 13).
Empirical ratio ~2.40, inside Cambie's [2,2.828] window.

## Method and verification
Patience algorithm for longest strictly decreasing subsequence of P(a),
a=2..N-1: d[l]=maximum possible last P-value of a chain of length l
(binary search on decreasing d). P(a) by segmented sieve; chain lengths
spilled to a temp file for witness backtracking. Exact integer arithmetic.
Note the strict a_t<n convention of erdosproblems.com (Cambie's paper uses
a_t<=n, i.e. his g(n) is this g(n+1)).
Independent verification: verify.py (Python standard library only) —
see ADVERSARIAL.md for the checks and negative controls. Reproduction:
```
gcc -O2 -std=c11 -o main main.c -lm && nice -n 10 ./main 50000000 data/g_values.csv data/witness.txt && python3 verify.py
```

## Caveats
OEIS A391750 is the associated sequence. Its b-file length could not
be retrieved from the search index in checks on 2026-12-24/25, so
**no claim is made that this computation extends the OEIS b-file**,
and the values to 5*10^7 should not be read as new OEIS terms; the
claim is only the exact computation, witness chain and empirical
ratio reported here.
The asymptotic constant question is not settled by finite data.

## Authorship and disclosures

- Author: David Balsa <davidbp87@gmail.com>
- Consent to publish: yes.
- AI disclosure: this work was produced with Muse (Meta) Spark 1.3.
  David Balsa authorised the work but did not personally check the mathematics.
- Peer review: none. This is a partial finite result; it does not solve the
  problem and is not claimed to be prize-eligible.
