import sys
from functools import lru_cache


def isprime(n):
    if n < 2:
        return False
    if n % 2 == 0:
        return n == 2
    i = 3
    while i * i <= n:
        if n % i == 0:
            return False
        i += 2
    return True


N = int(sys.argv[1]) if len(sys.argv) > 1 else 80
P = [[isprime(a * a + b * b) for b in range(N + 2)] for a in range(N + 2)]

# f[i][j] = number of NC perfect matchings of [i..j] (j = i-1 means empty -> 1)
f = {}


def F(i, j):
    if j < i:
        return 1
    if (j - i + 1) % 2:
        return 0
    if (i, j) in f:
        return f[(i, j)]
    s = 0
    for k in range(i + 1, j + 1, 2):
        if P[i][k]:
            a = F(i + 1, k - 1)
            if a:
                s += a * F(k + 1, j)
    f[(i, j)] = s
    return s


sys.setrecursionlimit(10000)
# fill bottom-up by length to avoid deep recursion
for L in range(2, N + 1, 2):
    for i in range(1, N - L + 2):
        F(i, i + L - 1)
print([F(1, 2 * n) for n in range(1, N // 2 + 1)])


# independent check by stack machine (brute force) for small n
def stack_count(m):
    # dynamic over stacks as tuples
    from collections import Counter

    st = Counter({(): 1})
    for x in range(1, m + 1):
        nx = Counter()
        for s, c in st.items():
            if len(s) + 1 <= m - x + 1:
                nx[s + (x,)] += c
            if s and P[s[-1]][x]:
                nx[s[:-1]] += c
        st = nx
    return st[()]


print([stack_count(2 * n) for n in range(1, 15)])
