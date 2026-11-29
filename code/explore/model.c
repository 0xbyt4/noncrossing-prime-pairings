// Heuristic expected count of valid pairings.
// Weight w(a,b): exact indicator of primality if a^2+b^2 < X0; otherwise
//   0 if a+b even or some prime p <= z divides a^2+b^2, else  prod_{p<=z} (1-1/p)^{-1} / log(a^2+b^2).
// E[n] = sum over NC perfect matchings of [1..2n] of product of weights (independence heuristic).
// Usage: model N X0 z
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

static int isprime(uint64_t n) { if (n < 2) return 0; for (uint64_t d = 2; d * d <= n; d++) if (n % d == 0) return 0; return 1; }

int main(int argc, char **argv) {
  int N = atoi(argv[1]); double X0 = atof(argv[2]); int z = atoi(argv[3]);
  int pr[2000], np = 0; double corr = 1;
  for (int p = 2; p <= z; p++) if (isprime(p)) { pr[np++] = p; corr /= (1 - 1.0 / p); }
  double *w = calloc((size_t)(N + 2) * (N + 2), sizeof(double));
  for (int a = 1; a <= N; a++) for (int b = a + 1; b <= N; b += 2) {
    uint64_t v = (uint64_t)a * a + (uint64_t)b * b; double x;
    if (v < X0) x = isprime(v);
    else { int ok = 1; for (int t = 0; t < np; t++) if (v % pr[t] == 0) { ok = 0; break; } x = ok ? corr / log((double)v) : 0; }
    w[(size_t)a * (N + 2) + b] = x;
  }
  // F[i][j], j>=i-1, expected matchings of [i..j]; store as long double table
  long double *F = calloc((size_t)(N + 3) * (N + 3), sizeof(long double));
#define FF(i, j) F[(size_t)(i) * (N + 3) + (j)]
  for (int i = N + 1; i >= 1; i--) {
    FF(i, i - 1) = 1;
    for (int j = i + 1; j <= N; j += 2) {
      long double s = 0;
      for (int k = i + 1; k <= j; k += 2) {
        double ww = w[(size_t)i * (N + 2) + k];
        if (ww != 0) s += ww * FF(i + 1, k - 1) * FF(k + 1, j);
      }
      FF(i, j) = s;
    }
    if (i % 200 == 0) fprintf(stderr, "i=%d\n", i);
  }
  double tail = 0;
  for (int n = 1; 2 * n <= N; n++) {
    long double e = FF(1, 2 * n);
    if (n <= 60 || n % 50 == 0) printf("n=%d E=%.4Lg\n", n, e);
    if (n >= 29) tail += (double)e;
  }
  printf("sum_{29<=n<=%d} E = %.4g\n", N / 2, tail);
  return 0;
}
