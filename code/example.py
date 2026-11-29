"""Build one valid pairing of {1, ..., 2n} and check it.

A valid pairing is a non-crossing perfect matching in which a^2 + b^2 is
prime for every pair {a, b}. Usage: python3 example.py [n]   (default n = 28)
"""
import sys


def is_prime(n):
    if n < 2:
        return False
    i = 2
    while i * i <= n:
        if n % i == 0:
            return False
        i += 1
    return True


def count_table(size):
    """cnt[i][j] = number of valid pairings of {i, ..., j}."""
    cnt = [[0] * (size + 2) for _ in range(size + 2)]
    for i in range(1, size + 2):
        cnt[i][i - 1] = 1
    for length in range(2, size + 1, 2):
        for i in range(1, size - length + 2):
            j = i + length - 1
            cnt[i][j] = sum(
                cnt[i + 1][k - 1] * cnt[k + 1][j]
                for k in range(i + 1, j + 1, 2)
                if is_prime(i * i + k * k)
            )
    return cnt


def build(cnt, i, j):
    if i > j:
        return []
    for k in range(i + 1, j + 1, 2):
        if is_prime(i * i + k * k) and cnt[i + 1][k - 1] and cnt[k + 1][j]:
            return [(i, k)] + build(cnt, i + 1, k - 1) + build(cnt, k + 1, j)
    return None


def main():
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 28
    cnt = count_table(2 * n)
    print(f"number of valid pairings of 1..{2 * n}: {cnt[1][2 * n]}")
    pairing = build(cnt, 1, 2 * n)
    if pairing is None:
        print("no valid pairing")
        return
    pairing.sort()
    print("one valid pairing:", pairing)
    covered = sorted(x for pair in pairing for x in pair) == list(range(1, 2 * n + 1))
    crossing = any(a < c < b < d for (a, b) in pairing for (c, d) in pairing)
    primes = all(is_prime(a * a + b * b) for a, b in pairing)
    print(f"covers 1..{2 * n}: {covered}; non-crossing: {not crossing}; all sums prime: {primes}")


if __name__ == "__main__":
    main()
