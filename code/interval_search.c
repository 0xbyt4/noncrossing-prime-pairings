/* Second implementation of the capped interval search.
   good(i, t): the integers i, ..., i+2t-1 have a non-crossing perfect matching in which
   a^2 + b^2 is prime for every pair. good(i, 0) is true.
   Recurrence: i is paired with k = i + 2s + 1, where good(i+1, s) and good(k+1, t-s-1).
   Lengths are capped at 2*63 = 126. If no interval inside [1, N] has length in (62, 126],
   then no interval inside [1, N] is longer than 62 (doubling lemma with L = 62).
   Usage: interval_search N */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

typedef unsigned __int128 u128;
static uint64_t mulmod(uint64_t a, uint64_t b, uint64_t m) { return (uint64_t)((u128)a * b % m); }
static uint64_t powmod(uint64_t a, uint64_t e, uint64_t m) {
    uint64_t r = 1; a %= m;
    for (; e; e >>= 1) { if (e & 1) r = mulmod(r, a, m); a = mulmod(a, a, m); }
    return r;
}
/* Miller-Rabin with the bases 2, 325, 9375, 28178, 450775, 9780504, 1795265022:
   deterministic for all n < 2^64. */
static int is_prime(uint64_t n) {
    static const uint64_t small[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47};
    static const uint64_t bases[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    if (n < 2) return 0;
    for (int i = 0; i < 15; i++) if (n % small[i] == 0) return n == small[i];
    uint64_t d = n - 1; int s = 0;
    while (!(d & 1)) { d >>= 1; s++; }
    for (int i = 0; i < 7; i++) {
        uint64_t a = bases[i] % n; if (!a) continue;
        uint64_t x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        int comp = 1;
        for (int r = 1; r < s; r++) { x = mulmod(x, x, n); if (x == n - 1) { comp = 0; break; } }
        if (comp) return 0;
    }
    return 1;
}
#define T 63                      /* lengths 0, 2, ..., 126 are bits 0..63 */
#define RING 256
int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: interval_search N\n"); return 2; }
    uint64_t N = strtoull(argv[1], 0, 10);
    if (N < 1 || N > 3000000000ULL) { fprintf(stderr, "N must be between 1 and 3000000000 (a^2 + b^2 must fit in 64 bits)\n"); return 2; }
    static uint64_t g[RING];      /* g[i % RING] bit t  <=>  good(i, t), for an interval inside [1, N] */
    uint64_t maxlen = 0, argmax = 0, maxlen100 = 0, from1 = 0; long long hist[T + 1] = {0};
    time_t t0 = time(0);
    for (uint64_t i = N + 1; i >= 1; i--) {
        uint64_t m = 1;
        if (i <= N) {
            uint64_t inner = g[(i + 1) % RING];
            for (int s = 0; s < T; s++) {
                if (!((inner >> s) & 1)) continue;
                uint64_t k = i + 2 * (uint64_t)s + 1;
                if (k > N) break;
                if (!is_prime(i * i + k * k)) continue;
                uint64_t rest = (k + 1 <= N + 1) ? g[(k + 1) % RING] : 1;
                m |= rest << (s + 1);                 /* bits above 63 fall off: lengths above 126 are not tracked */
            }
        }
        g[i % RING] = m;
        for (int t = 1; t <= T; t++) if ((m >> t) & 1) {
            hist[t]++;
            if ((uint64_t)(2 * t) > maxlen) { maxlen = 2 * t; argmax = i; }
            if (i >= 100 && (uint64_t)(2 * t) > maxlen100) maxlen100 = 2 * t;
        }
        if (i == 1) from1 = m;
        if (i % 10000000 == 0) { fprintf(stderr, "progress: %llu starts left, longest so far %llu, %lds\n", (unsigned long long)i, (unsigned long long)maxlen, (long)(time(0) - t0)); fflush(stderr); }
    }
    printf("N = %llu\n", (unsigned long long)N);
    printf("longest interval found: %llu, largest start with this length: %llu (cap 126)\n", (unsigned long long)maxlen, (unsigned long long)argmax);
    printf("longest interval with start >= 100: %llu\n", (unsigned long long)maxlen100);
    printf("lengths m with {1..m} matchable:");
    for (int t = 1; t <= T; t++) if ((from1 >> t) & 1) printf(" %d", 2 * t);
    printf("\nintervals by length 2, 4, ...:");
    for (int t = 1; 2 * t <= (int)maxlen; t++) printf(" %lld", hist[t]);
    printf("\n");
    return 0;
}
