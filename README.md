# noncrossing-prime-pairings

A question about pairing the integers 1 to 2n, with data, proved lemmas and
the programs that produced the data.

## The question

Put the integers $1, 2, \dots, 2n$ on a line in increasing order. A *valid
pairing* splits them into $n$ pairs $\{a, b\}$ such that

1. $a^2 + b^2$ is prime for every pair, and
2. when each pair is joined by an arc above the line, no two arcs cross.

Let $a(n)$ be the number of valid pairings.

**Conjecture.** $a(n) > 0$ exactly for $1 \leq n \leq 28$ with
$n \neq 6$ and $n \neq 11$. In particular $\{1, \dots, 56\}$ is the largest
initial segment of the positive integers that has a valid pairing.

## Data

| n | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| a(n) | 1 | 1 | 2 | 2 | 4 | 0 | 6 | 5 | 5 | 16 |

| n | 11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 | 20 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| a(n) | 0 | 3 | 24 | 7 | 7 | 10 | 13 | 39 | 28 | 32 |

| n | 21 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| a(n) | 2 | 32 | 42 | 42 | 94 | 223 | 114 | 24 | 0 | 0 |

One of the 24 valid pairings of $\{1, \dots, 56\}$:

```
(1,56) (2,3) (4,5) (6,55) (7,8) (9,10) (11,54) (12,13) (14,15) (16,19)
(17,18) (20,27) (21,26) (22,23) (24,25) (28,37) (29,34) (30,31) (32,33)
(35,36) (38,53) (39,40) (41,44) (42,43) (45,52) (46,49) (47,48) (50,51)
```

## What is known

| Statement | Status |
| --- | --- |
| The values of $a(n)$ for $n \leq 30$ in the table | Verified by computation, by an interval recurrence and by a direct enumeration for $n \leq 14$ |
| $a(n) = 0$ for $29 \leq n \leq 5 \cdot 10^8$ | Verified by computation, by two independent programs, together with Lemma 4 |
| Inside $\{1, \dots, 10^9\}$ the longest interval of consecutive integers with a valid pairing has length 56, and it is $\{1, \dots, 56\}$ | Verified by computation, by two independent programs, together with Lemma 4 |
| No nonempty interval with a valid pairing inside $\{1, \dots, 10^9\}$ starts at 51, 52, ..., 58 | Verified by computation, by one program |
| A valid pairing of $\{1, \dots, 2n\}$ with $2n > 10^9$ has at least 17 543 859 nested arcs across $10^9$ | Proved (Lemma 5), given the computation above |
| $a(n) = 0$ for every $n \geq 29$ | Open |

The lemmas and their proofs are in [notes/lemmas.md](notes/lemmas.md).

The two programs agree on the number of intervals with a valid pairing
inside $\{1, \dots, 10^9\}$ for every length: 68 588 950 intervals of length
2, 6 517 869 of length 4, and so on up to 1 interval of length 56.

## Why 56

The numbers 57 and 58 cannot be paired with a neighbour:
$56^2 + 57^2 = 6385 = 5 \cdot 1277$,
$57^2 + 58^2 = 6613 = 17 \cdot 389$ and
$58^2 + 59^2 = 6845 = 5 \cdot 37^2$.
So 57 needs a long arc, and the integers under that arc must have a valid
pairing of their own. Up to $10^9$ no such arc exists.

## Remarks

- If "$a^2 + b^2$ is prime" is replaced by "$a + b$ is prime", a valid
  pairing exists for every $n$. The proof uses Bertrand's postulate and is
  in the notes. The two conditions behave in opposite ways.
- Without the non-crossing condition the number of pairings is the sequence
  [A000348](https://oeis.org/A000348) of the OEIS.
- On 2026-11-29 the sequence $a(n)$ was not in the OEIS, and a web search
  found no source for this question. This is not a proof that the question
  is new.
- A proof for all $n \geq 29$ must show that no arc from 57 or from a
  smaller odd number can close, at any distance. It is not known that
  $57^2 + k^2$ is prime for infinitely many $k$, so present methods do not
  reach statements of this kind. An elementary argument is not excluded,
  but none was found.
- An exploratory probability model (`code/explore/model.c`) does not
  predict the stop at $n = 29$: it gives an expected count of about 43 at
  $n = 29$ and a decay only beyond $n \approx 150$. This suggests that the
  stop at 56 comes from the particular numbers 51 to 58 and not from an
  average effect. The model was run by one program and was not rechecked.

## Layout

| Path | Content |
| --- | --- |
| `notes/lemmas.md` | Definitions, five lemmas with proofs, and the case of sums |
| `code/count.py` | $a(n)$ by an interval recurrence and by direct enumeration |
| `code/example.py` | Builds one valid pairing and checks it |
| `code/interval_search.c` | Search for intervals with a valid pairing, length cap 126 |
| `code/interval_search_chunked.c` | A separate implementation of the same search, length cap 510, for runs in chunks |
| `code/explore/` | Exploratory programs: probability model and sieve graphs. Not reviewed |
| `results/` | Output of the runs reported above |

## Running the programs

```
python3 code/count.py 60
python3 code/example.py 28
clang -O2 -o interval_search code/interval_search.c
./interval_search 1000000000
clang -O2 -o interval_search_chunked code/interval_search_chunked.c
./interval_search_chunked 1 250000000 1000000000
```

`interval_search 1000000000` takes about 12 minutes on one core and prints
a progress line for every $10^7$ starting points. The chunked program takes
about 5 minutes for each quarter of the range.

## Status and caveats

- The conjecture is not proved.
- The computations are exact: integer arithmetic and a deterministic
  primality test for 64-bit integers.
- No human referee has checked the lemmas or the programs.

## License

The content of this repository is licensed under the
[Apache License 2.0](LICENSE).
