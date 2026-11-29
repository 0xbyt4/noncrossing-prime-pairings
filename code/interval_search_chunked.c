// Capped interval search, first implementation, for runs split into chunks.
// M[i] bit t is set iff the integers i, ..., i+2t-1 have a non-crossing perfect matching
// in which a^2 + b^2 is prime for every pair (t = 0: empty interval).
// Lengths are capped at CAP = 510. Intervals must lie inside [1, END].
// Usage: interval_search_chunked A C END
//   processes the starts i in [A, A+C) and prints the longest interval found.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

#define W 4               // 4*64 = 256 bits -> lengths up to 2*255 = 510
#define CAP (2 * (64 * W - 1))
#define RING (CAP + 4)

typedef unsigned __int128 u128;
static uint64_t mulmod(uint64_t a, uint64_t b, uint64_t m) { return (u128)a * b % m; }
static uint64_t powmod(uint64_t a, uint64_t e, uint64_t m) {
  uint64_t r = 1; a %= m;
  while (e) { if (e & 1) r = mulmod(r, a, m); a = mulmod(a, a, m); e >>= 1; }
  return r;
}
static int isprime(uint64_t n) {
  if (n < 2) return 0;
  static const uint64_t sp[] = {2,3,5,7,11,13,17,19,23,29,31,37};
  for (int i = 0; i < 12; i++) { if (n % sp[i] == 0) return n == sp[i]; }
  uint64_t d = n - 1; int s = 0;
  while (!(d & 1)) { d >>= 1; s++; }
  for (int i = 0; i < 12; i++) {  // deterministic for every 64-bit n
    uint64_t x = powmod(sp[i], d, n);
    if (x == 1 || x == n - 1) continue;
    int ok = 0;
    for (int r = 1; r < s; r++) { x = mulmod(x, x, n); if (x == n - 1) { ok = 1; break; } }
    if (!ok) return 0;
  }
  return 1;
}

typedef struct { uint64_t w[W]; } bs;
static int edge(uint64_t a, uint64_t b) {
  if (((a + b) & 1) == 0) return 0;
  return isprime(a * a + b * b);
}
static inline int getb(const bs *m, int t) { return (m->w[t >> 6] >> (t & 63)) & 1; }
static inline void or_shift(bs *dst, const bs *src, int sh) {  // dst |= src << sh
  int ws = sh >> 6, bsft = sh & 63;
  for (int k = W - 1; k >= ws; k--) {
    uint64_t v = src->w[k - ws] << bsft;
    if (bsft && k - ws - 1 >= 0) v |= src->w[k - ws - 1] >> (64 - bsft);
    dst->w[k] |= v;
  }
}

int main(int argc, char **argv) {
  if (argc < 4) { fprintf(stderr, "usage: interval_search_chunked A C END\n"); return 2; }
  uint64_t A = strtoull(argv[1], 0, 10), C = strtoull(argv[2], 0, 10), END = strtoull(argv[3], 0, 10);
  if (A < 1 || C < 1 || END < A || END > 3000000000ULL) { fprintf(stderr, "need 1 <= A <= END <= 3000000000 and C >= 1 (a^2 + b^2 must fit in 64 bits)\n"); return 2; }
  static bs ring[RING];
  memset(ring, 0, sizeof ring);
  uint64_t top = A + C + CAP + 2; if (top > END + 1) top = END + 1;  // positions beyond: treat as "window end" (only empty set)
  long long hist[CAP / 2 + 1]; memset(hist, 0, sizeof hist);
  int maxt = 0, maxt100 = 0; uint64_t argmax = 0;
  clock_t t0 = clock();
  for (uint64_t i = top; i >= A; i--) {
    bs *m = &ring[i % RING]; memset(m, 0, sizeof *m);
    m->w[0] = 1;
    if (i < top) {
      const bs *nx = &ring[(i + 1) % RING];
      for (int t = 0; t < CAP / 2; t++) {
        if (!getb(nx, t)) continue;
        uint64_t k = i + 2 * t + 1;
        if (k + 1 > top) break;
        if (!edge(i, k)) continue;
        or_shift(m, &ring[(k + 1) % RING], t + 1);
      }
    }
    if (i < A + C) {
      if (i == 1) { printf("R = lengths t*2 with [1..2t] matchable:"); for (int t = 0; t <= CAP/2; t++) if (getb(m,t)) printf(" %d", 2*t); printf("\n"); }
      if (i > 1 && i <= 58) { int mt=0; for (int t = 1; t <= CAP/2; t++) if (getb(m,t)) mt=t; if (i>=50) printf("start %llu: longest matchable interval length %d\n",(unsigned long long)i,2*mt); }
      for (int t = 1; t <= CAP / 2; t++)
        if (getb(m, t)) { hist[t]++; if (t > maxt) { maxt = t; argmax = i; } }
    }
    if (i >= 100) for (int t = maxt100 + 1; t <= CAP / 2; t++) if (getb(m, t) && i < A + C) maxt100 = t;
    if ((top - i) % 25000000 == 0)
      fprintf(stderr, "done %llu of %llu  maxlen so far=%d  t=%.0fs\n",
              (unsigned long long)(top - i), (unsigned long long)(top - A), 2 * maxt,
              (double)(clock() - t0) / CLOCKS_PER_SEC);
    if (i == 0) break;
  }
  printf("starts [%llu, %llu)", (unsigned long long)A, (unsigned long long)(A + C));
  printf("\nmax length for starts>=100: %d\nmax matchable length = %d (largest start with this length: %llu), CAP=%d\n", 2 * maxt100, 2 * maxt,
         (unsigned long long)argmax, CAP);
  printf("count of matchable intervals by length 2,4,...:");
  for (int t = 1; t <= maxt; t++) printf(" %lld", hist[t]);
  printf("\n");
  return 0;
}
