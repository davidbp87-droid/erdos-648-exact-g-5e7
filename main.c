// Erdős #648 finite census: g(n) = longest chain 2<=a1<...<at<n with
// P(a1)>...>P(at), P = greatest prime factor. Exact for n<=N (default 5e7).
// Patience algorithm for longest strictly decreasing subsequence of P(a):
// d[l] = maximum possible last P-value of a decreasing chain of length l.
// Segmented sieve computes P(a) block by block; chain lengths are spilled
// to a temp file so an optimal witness chain for g(N) can be backtracked.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

static int *primes, np;
static uint32_t greatest_prime_factor(uint32_t x) {
    uint32_t r = 1;
    for (int i = 0; i < np && 1LL * primes[i] * primes[i] <= x; i++) {
        while (x % primes[i] == 0) { r = primes[i]; x /= primes[i]; }
    }
    if (x > 1) r = x;
    return r;
}

int main(int argc, char **argv) {
    long long N = argc > 1 ? atoll(argv[1]) : 50000000LL;
    const char *outpath = argc > 2 ? argv[2] : "data/g_values.csv";
    const char *witpath = argc > 3 ? argv[3] : "data/witness.txt";
    int SQ = (int)sqrt((double)N) + 1;
    char *comp = calloc(SQ + 1, 1);
    primes = malloc(sizeof(int) * (SQ + 1)); np = 0;
    for (int i = 2; i <= SQ; i++) if (!comp[i]) {
        primes[np++] = i;
        if (1LL * i * i <= SQ) for (int j = i*i; j <= SQ; j += i) comp[j] = 1;
    }
    const long long BLOCK = 1 << 20;
    uint32_t *rem = malloc(sizeof(uint32_t) * BLOCK);
    uint32_t *largest = malloc(sizeof(uint32_t) * BLOCK);
    int dcap = 8192, dlen = 1; // d[0]=INF sentinel, d[1..] decreasing
    uint32_t *d = malloc(sizeof(uint32_t) * dcap);
    d[0] = UINT32_MAX;
    FILE *lenf = fopen("len.tmp", "wb");
    if (!rem || !largest || !d || !lenf) return 1;
    // len for a=0,1 dummy
    uint16_t dummy = 0; fwrite(&dummy, 2, 1, lenf); fwrite(&dummy, 2, 1, lenf);
    long long first_max_a = 0;
    double best_ratio = 0; long long best_ratio_n = 0; int best_ratio_g = 0;
    FILE *out = fopen(outpath, "w"); if (!out) return 1;
    fprintf(out, "n,g_n,ratio\n");
    long long next_pow10 = 10, next_pow2 = 4, last_printed = 0;
    for (long long L = 2; L < N; L += BLOCK) {
        long long R = L + BLOCK - 1; if (R >= N) R = N - 1;
        long long sz = R - L + 1;
        for (long long i = 0; i < sz; i++) { rem[i] = (uint32_t)(L + i); largest[i] = 1; }
        for (int i = 0; i < np; i++) {
            long long p = primes[i];
            long long start = p * p;
            long long first = (L + p - 1) / p * p;
            if (first > start) start = first;
            for (long long m = start; m <= R; m += p) {
                uint32_t *r = &rem[m - L];
                while (*r % p == 0) *r /= (uint32_t)p;
                largest[m - L] = (uint32_t)p;
            }
        }
        for (long long a = L; a <= R; a++) {
            uint32_t x = largest[a - L];
            if (rem[a - L] > x) x = rem[a - L];
            // largest l with d[l] > x (d decreasing)
            int lo = 0, hi = dlen - 1;
            while (lo < hi) {
                int mid = (lo + hi + 1) / 2;
                if (d[mid] > x) lo = mid; else hi = mid - 1;
            }
            int len = lo + 1;
            uint16_t len16 = (uint16_t)len;
            fwrite(&len16, 2, 1, lenf);
            if (len == dlen) {
                if (dlen == dcap) { dcap *= 2; d = realloc(d, sizeof(uint32_t) * dcap); }
                d[dlen++] = x;
                first_max_a = a;
            } else if (x > d[len]) d[len] = x;
            long long n = a + 1; // g(n) now known
            if (n >= 10) {
                double ratio = (dlen - 1) / sqrt((double)n / log((double)n));
                if (ratio > best_ratio) { best_ratio = ratio; best_ratio_n = n; best_ratio_g = dlen - 1; }
            }
            if (n == next_pow10 || n == next_pow2) {
                fprintf(out, "%lld,%d,%.12f\n", n, dlen - 1,
                        (dlen - 1) / sqrt((double)n / log((double)n)));
                last_printed = n;
                if (n == next_pow10) next_pow10 *= 10;
                if (n == next_pow2) next_pow2 *= 2;
            }
        }
    }
    if (last_printed != N)
        fprintf(out, "%lld,%d,%.12f\n", N, dlen - 1,
                (dlen - 1) / sqrt((double)N / log((double)N)));
    fclose(out);
    int g = dlen - 1;
    printf("N=%lld g(N)=%d first_a_achieving=%lld ratio_at_N=%.12f\n",
           N, g, first_max_a, g / sqrt((double)N / log((double)N)));
    printf("max ratio over 10<=n<=N: %.12f at n=%lld g=%d\n", best_ratio, best_ratio_n, best_ratio_g);
    // backtrack witness
    fclose(lenf);
    lenf = fopen("len.tmp", "rb");
    uint16_t *lens = malloc(sizeof(uint16_t) * N);
    if (!lenf || !lens) return 1;
    if (fread(lens, 2, N, lenf) != (size_t)N) return 1;
    fclose(lenf); remove("len.tmp");
    long long *chain = malloc(sizeof(long long) * (g + 1));
    long long cur = first_max_a;
    uint32_t curP = greatest_prime_factor((uint32_t)cur);
    chain[g] = cur;
    for (int L = g; L >= 2; L--) {
        long long a = cur - 1;
        while (a >= 2 && !(lens[a] == L - 1 && greatest_prime_factor((uint32_t)a) > curP)) a--;
        if (a < 2) { fprintf(stderr, "backtrack failed at L=%d\n", L); return 1; }
        chain[L - 1] = a; cur = a; curP = greatest_prime_factor((uint32_t)cur);
    }
    FILE *wit = fopen(witpath, "w"); if (!wit) return 1;
    fprintf(wit, "# witness chain for g(%lld)=%d: a P(a)\n", N, g);
    for (int i = 1; i <= g; i++)
        fprintf(wit, "%lld %u\n", chain[i], greatest_prime_factor((uint32_t)chain[i]));
    fclose(wit);
    printf("witness chain length %d written to %s\n", g, witpath);
    return 0;
}
