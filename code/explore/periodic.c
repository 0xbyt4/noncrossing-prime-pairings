// Capped interval DP for the "sieve graph" G_S:
//   a ~ b  iff  a+b odd  and  p does not divide a^2+b^2 for every p in S.
// G_S is invariant under translation by Q = 2*prod(S) (for each endpoint separately).
// Every edge of the true graph with a^2+b^2 > max(S) is an edge of G_S.
// Usage: periodic A C S1 S2 ... ; processes starts i in [A, A+C), all intervals of length <= CAP.
// Bitset M[i]: bit t set iff [i .. i+2t-1] is G_S-matchable (t=0: empty).
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

#define W 4               // 4*64 = 256 bits -> lengths up to 2*255 = 510
#define CAP (2 * (64 * W - 1))
#define RING (CAP + 4)

typedef struct { uint64_t w[W]; } bs;
static int NS; static uint64_t S[64];

static int edge(uint64_t a, uint64_t b) {
  if (((a + b) & 1) == 0) return 0;
  for (int t = 0; t < NS; t++) {
    uint64_t p = S[t], x = a % p, y = b % p;
    if ((x * x + y * y) % p == 0) return 0;
  }
  return 1;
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
  if (argc < 3) { fprintf(stderr, "usage: periodic A C S1 S2 ...\n"); return 2; }
  uint64_t A = strtoull(argv[1], 0, 10), C = strtoull(argv[2], 0, 10);
  NS = argc - 3;
  for (int t = 0; t < NS; t++) S[t] = strtoull(argv[3 + t], 0, 10);
  static bs ring[RING];
  memset(ring, 0, sizeof ring);
  uint64_t top = A + C + CAP + 2;  // positions beyond: treat as "window end" (only empty set)
  long long hist[CAP / 2 + 1]; memset(hist, 0, sizeof hist);
  int maxt = 0; uint64_t argmax = 0;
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
      for (int t = 1; t <= CAP / 2; t++)
        if (getb(m, t)) { hist[t]++; if (t > maxt) { maxt = t; argmax = i; } }
    }
    if ((top - i) % 20000000 == 0)
      fprintf(stderr, "done %llu of %llu  maxlen so far=%d  t=%.0fs\n",
              (unsigned long long)(top - i), (unsigned long long)(top - A), 2 * maxt,
              (double)(clock() - t0) / CLOCKS_PER_SEC);
    if (i == 0) break;
  }
  printf("starts [%llu, %llu), S =", (unsigned long long)A, (unsigned long long)(A + C));
  for (int t = 0; t < NS; t++) printf(" %llu", (unsigned long long)S[t]);
  printf("\nmax matchable length = %d (first found at start %llu), CAP=%d\n", 2 * maxt,
         (unsigned long long)argmax, CAP);
  printf("count of matchable intervals by length 2,4,...:");
  for (int t = 1; t <= maxt; t++) printf(" %lld", hist[t]);
  printf("\n");
  return 0;
}
