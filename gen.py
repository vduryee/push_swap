#!/usr/bin/env python3
"""Print N unique random ints in [-2147483648, 2147483647], space-separated,
with a chosen disorder (the push_swap metric: inversions / total pairs).

Usage:  python3 gen.py N [SEED] [-d DISORDER]

  -d DISORDER   target disorder in [0, 1]; 0 = sorted, 1 = reversed.
                Omitted = uniformly random permutation (disorder ~0.5).
  SEED          same seed -> same list.

Examples:
  ./push_swap $(python3 gen.py 100 -d 0.2)
  ARG=$(python3 gen.py 500 42 -d 0.75); ./push_swap --bench $ARG | wc -l

The exact disorder reached is K / (N(N-1)/2) with K rounded to a whole
number of inversions, and is printed on stderr.
"""
import argparse
import math
import random
import sys

INT_MIN, INT_MAX = -2**31, 2**31 - 1


def inversion_table(n, k):
    """c[i] = number of later elements smaller than element i, sum(c) == k,
    0 <= c[i] <= n-1-i. Each c[i] is drawn near its proportional share, so the
    disorder is spread over the whole list instead of piled at one end."""
    c = []
    left = k                          # inversions still to place
    room = n * (n - 1) // 2           # capacity of positions i..n-1
    for i in range(n):
        cap = n - 1 - i
        room_after = room - cap       # capacity of positions i+1..n-1
        lo = max(0, left - room_after)    # must place at least this much now
        hi = min(cap, left)
        share = left * cap / room if room else 0
        v = round(random.gauss(share, math.sqrt(cap) / 2 + 0.5))
        v = max(lo, min(hi, v))
        c.append(v)
        left -= v
        room = room_after
    return c


def permutation_from_table(c):
    """Lehmer decode with a Fenwick tree: O(n log n)."""
    n = len(c)
    tree = [0] * (n + 1)
    for i in range(1, n + 1):         # all ranks start available
        tree[i] += 1
        j = i + (i & -i)
        if j <= n:
            tree[j] += tree[i]
    top = 1 << n.bit_length()
    perm = []
    for ci in c:                      # take the (ci+1)-th smallest still free
        pos, rem = 0, ci + 1
        step = top
        while step:
            nxt = pos + step
            if nxt <= n and tree[nxt] < rem:
                pos = nxt
                rem -= tree[nxt]
            step >>= 1
        rank = pos + 1                # 1-based
        perm.append(rank - 1)
        while rank <= n:
            tree[rank] -= 1
            rank += rank & -rank
    return perm


def main():
    ap = argparse.ArgumentParser(add_help=True)
    ap.add_argument("n", type=int)
    ap.add_argument("seed", type=int, nargs="?")
    ap.add_argument("-d", "--disorder", type=float)
    a = ap.parse_args()

    if a.n < 0 or a.n > INT_MAX - INT_MIN + 1:
        sys.exit("N must be between 0 and 2**32")
    if a.disorder is not None and not 0.0 <= a.disorder <= 1.0:
        sys.exit("disorder must be between 0 and 1")
    if a.seed is not None:
        random.seed(a.seed)

    n = a.n
    # n distinct ints over the full int range; sorted so rank r -> r-th smallest
    values = sorted(random.sample(range(INT_MIN, INT_MAX + 1), n))
    if a.disorder is None:
        random.shuffle(values)
    else:
        pairs = n * (n - 1) // 2
        k = round(a.disorder * pairs)
        perm = permutation_from_table(inversion_table(n, k))
        values = [values[r] for r in perm]
        if pairs:
            print(f"disorder: {k / pairs:.4f} ({k}/{pairs} inversions)",
                  file=sys.stderr)
    print(" ".join(map(str, values)))


if __name__ == "__main__":
    main()
