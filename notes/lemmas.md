# Lemmas

All lemmas in this file are proved here in full. Two applications use the
result of a computation; they are marked "(computation)".

## Definitions

A *valid pairing* of a set of consecutive integers $\{i, i+1, \dots, j\}$ is a
partition into pairs $\{a, b\}$ such that

1. $a^2 + b^2$ is prime for every pair, and
2. no two pairs cross: there are no pairs $\{a, b\}$ and $\{c, d\}$ with
   $a < c < b < d$.

A pair is also called an *arc*. An interval is *matchable* if it has a valid
pairing. The empty interval is matchable. Let $a(n)$ be the number of valid
pairings of $\{1, \dots, 2n\}$, and let

$$R = \{\, m \geq 0 : \{1, \dots, m\} \text{ is matchable} \,\}.$$

## Lemma 1 (blocks)

Let $\{i, \dots, j\}$ be a nonempty matchable interval with a valid pairing.
Let $k$ be the partner of $i$. Then $k - i$ is odd, the pairing restricted to
$\{i+1, \dots, k-1\}$ is a valid pairing of that interval, and the pairing
restricted to $\{k+1, \dots, j\}$ is a valid pairing of that interval.

*Proof.* Let $x$ be an element with $i < x < k$ and let $y$ be its partner.
If $y > k$ then the arcs $\{i, k\}$ and $\{x, y\}$ cross. The case $y < i$
does not occur because $i$ is the least element. So $i < y < k$, and
$\{i+1, \dots, k-1\}$ is closed under the pairing. It follows that
$\{k+1, \dots, j\}$ is also closed. A set that is closed under a pairing has
an even number of elements, so $k - i - 1$ is even. $\blacksquare$

By induction, every valid pairing of an interval is a sequence of *blocks*.
A block is an arc $\{s, e\}$ together with a valid pairing of
$\{s+1, \dots, e-1\}$. If the interval starts at an odd number, every block
starts at an odd number and ends at an even number.

## Lemma 2 (adjacent pair)

Every nonempty matchable interval contains two consecutive integers
$a, a+1$ that are paired with each other. For that pair,
$2a^2 + 2a + 1$ is prime.

*Proof.* Take an arc $\{a, b\}$ with $b - a$ minimal. By Lemma 1 the interval
$\{a+1, \dots, b-1\}$ is closed under the pairing. If it is nonempty it
contains an arc that is shorter than $\{a, b\}$. So $b = a + 1$, and
$a^2 + (a+1)^2 = 2a^2 + 2a + 1$. $\blacksquare$

## Lemma 3 (reduction)

Let $m_0 \in R$ and suppose that $R$ has an element larger than $m_0$. Let
$m$ be the least such element. Then there is an odd $s \leq m_0 + 1$ such
that

- $s - 1 \in R$,
- $s^2 + m^2$ is prime, and
- $\{s+1, \dots, m-1\}$ is matchable.

Conversely, if such $s$ and $m > m_0$ exist, then $m \in R$.

*Proof.* Take a valid pairing of $\{1, \dots, m\}$ and let $\{s, m\}$ be its
last block. By Lemma 1 the interval $\{s+1, \dots, m-1\}$ is matchable and
$\{1, \dots, s-1\}$ is matchable, so $s - 1 \in R$. Because $s - 1 < m$ and
$m$ is the least element of $R$ above $m_0$, we get $s - 1 \leq m_0$. The
number $s$ is odd because $s - 1$ is even. The converse is the construction
of a valid pairing from its last block. $\blacksquare$

With $m_0 = 56$, which is in $R$ (computation): the conjecture $R \subseteq \{0, \dots, 56\}$ holds if and
only if there is no arc $\{s, m\}$ with $s$ odd, $s \leq 57$, $s - 1 \in R$,
$m \geq 58$, $s^2 + m^2$ prime and $\{s+1, \dots, m-1\}$ matchable.

## Lemma 4 (doubling)

Let $N \geq 1$ and $L \geq 2$. Suppose that no matchable interval inside
$\{1, \dots, N\}$ has a length $\ell$ with $L < \ell \leq 2L$. Then no
matchable interval inside $\{1, \dots, N\}$ has a length larger than $L$.

*Proof.* Suppose the conclusion fails, and let $I$ be a matchable interval
inside $\{1, \dots, N\}$ of least length among those longer than $L$. By the
hypothesis, $|I| > 2L$. Fix a valid pairing of $I$ and split it into blocks.

- If there are at least two blocks, then the union of all blocks except the
  last one is a matchable interval, and so is the last block. Both are
  shorter than $I$ and lie inside $\{1, \dots, N\}$. By the choice of $I$
  each has length at most $L$. So $|I| \leq 2L$, a contradiction.
- If there is one block, its interior is a matchable interval of length
  $|I| - 2$. By the choice of $I$ that length is at most $L$. So
  $|I| \leq L + 2 \leq 2L$, a contradiction. $\blacksquare$

Lemma 4 turns a search with a length cap into an exhaustive search. A
program that finds every matchable interval of length at most $2L$ inside
$\{1, \dots, N\}$, and finds none longer than $L$, has shown that none
exists.

## Lemma 5 (arcs across a verified range)

Let $N \geq 1$ and suppose that every matchable interval inside
$\{1, \dots, N\}$ has length at most $B$. Let $2n > N$ and suppose that
$\{1, \dots, 2n\}$ has a valid pairing. Then at least
$(N - B)/(B + 1)$ of its arcs have one end at most $N$ and the other end
larger than $N$.

*Proof.* Let $d_1 < \dots < d_r$ be the elements that are at most $N$ and
whose partners are larger than $N$. Let $\{x, y\}$ be an arc with
$x < y \leq N$. If $x < d_i < y$ for some $i$, then the arc from $d_i$ ends
beyond $N \geq y$, so the two arcs cross. Hence no arc inside
$\{1, \dots, N\}$ has some $d_i$ strictly between its ends. The elements of
$\{1, \dots, N\}$ other than $d_1, \dots, d_r$ form at most $r + 1$ maximal
runs of consecutive integers. Each run is closed under the pairing, so each
run is a matchable interval inside $\{1, \dots, N\}$ and has at most $B$
elements. Therefore $N \leq r + (r + 1) B$, which gives
$r \geq (N - B)/(B + 1)$. $\blacksquare$

With $N = 10^9$ and $B = 56$ (computation): a valid pairing of $\{1, \dots, 2n\}$ with
$2n > 10^9$ has at least $17\,543\,859$ nested arcs that cross $10^9$.

## The case of sums

If the condition "$a^2 + b^2$ is prime" is replaced by "$a + b$ is prime",
a valid non-crossing pairing of $\{1, \dots, 2n\}$ exists for every
$n \geq 1$.

*Proof.* By induction on $n$. The empty set, $n = 0$, has the empty pairing.
Let $n \geq 1$. By Bertrand's postulate there is a prime $p$ with
$2n < p < 4n$. Pair $k$ with $p - k$ for $p - 2n \leq k \leq 2n$. The
number of these $k$ is $4n - p + 1$, which is even because $p$ is odd, and
$k \neq p - k$ for the same reason. These arcs are nested around $p/2$, so
they do not cross. The remaining numbers are $1, \dots, p - 2n - 1$. Their
count is even and less than $2n$, they lie to the left of every arc, and
the induction hypothesis applies to them. $\blacksquare$
