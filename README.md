*This project has been created as part of the 42 curriculum by alegaspa & vduryee.*

# push_swap

## Description

push_swap sorts a stack of integers using the smallest possible number of operations, with two stacks (`a` and `b`) and a fixed set of instructions. The program receives the numbers as arguments and prints the list of operations that sorts stack `a` in ascending order, with the smallest number on top.

Allowed operations:

| Operation | Effect |
|-----------|--------|
| `sa` `sb` `ss` | swap the first two elements of a / b / both |
| `pa` `pb` | push the top of b onto a / the top of a onto b |
| `ra` `rb` `rr` | rotate a / b / both (top goes to the bottom) |
| `rra` `rrb` `rrr` | reverse rotate a / b / both (bottom goes to the top) |

### Algorithms

| Flag                   | Strategy                                                                       | Complexity |
| ---------------------- | ------------------------------------------------------------------------------ | ---------- |
| `--simple`             | selection-style sort (push minimums to b, bring them back) on normalized ranks | O(n²)      |
| `--medium`             | butterfly sort on normalized ranks                                             | O(n√n)     |
| `--complex`            | radix sort on normalized ranks                                                 | O(n log n) |
| `--adaptive` (default) | picks one of the above depending on the calculated disorder                    | depends    |

The input is first normalized (each value is replaced by its rank, 0 to n-1), which lets the sorting code work on small indexes whatever the original values were.

**Disorder** is the number of inversions divided by the total number of pairs (0 = sorted, 1 = reversed). The adaptive mode uses selection sort when the disorder is below 0.2 , butterfly sort when it's between 0.2 and 0.5 included, radix sort otherwise.

**Selection sort** (--simple) repeatedly finds the smallest value left in a, rotates a (ra or rra, whichever direction is shorter) until that value is on top, and pushes it to b with pb. Once a is empty, everything is pushed back with pa; since the minimums were pushed first, they end up on the bottom of b, so the values return to a in ascending order with the smallest on top. It is easy to get right and cheap on small or nearly sorted inputs, but each pick costs up to n/2 rotations, hence O(n²).

**Butterfly sort** (--medium) pushes elements to `b` in ranges that grow with a running counter, rotating `b` so small values end up on one side. It then pulls the largest value back to `a` one at a time, choosing `rb` or `rrb` by the shortest path. The range size is about 2.5 × √n.

**Radix sort** (--complex) works on the normalized ranks (0 to n-1), so only about log₂(n) bits matter. It makes one pass per bit, starting from the least significant (LSD). In a pass, each of the n elements of a is examined once: if the current bit is 0 it is pushed to b (pb), if it is 1 it is rotated to the bottom of a (ra). Then all of b is pushed back onto a (pa). Each pass is stable (elements with the same bit keep their relative order), so after the pass for the most significant bit the stack is sorted. The cost is about 2n operations per pass, giving O(n log n) overall, with a count that depends only on n and not on the initial order.

## Instructions

### Build

```sh
make          # builds libft, then push_swap
```
```sh
make clean    # removes object files
```
```sh
make fclean   # removes objects and binaries
```
```sh
make re       # fclean + all
```
```sh
make bonus    # bonus
```
### Usage

```sh
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <numbers...>
```

```sh
./push_swap 3 2 1
```
```sh
./push_swap --medium 5 -2 9 0 7
```
```sh
./push_swap "4 67 3 87 23"
```
```sh
ARG="42 63 12 6"; ./push_swap --bench $ARG
```

- Numbers may be given as separate arguments, inside one quoted string, or both.
- Values must fit in an `int`, with no duplicates and no non-numeric characters. Otherwise `Error` is printed on stderr.
- With no numbers, or an already sorted list, nothing is printed.
- `--bench` prints statistics on stderr: disorder, strategy used, total operations and a count per operation.

### Checking the result

```sh
ARG="3 2 1 5 4"; ./push_swap $ARG | ./checker_linux $ARG
./push_swap $ARG | wc -l
```

## Bonus: checker
 
`checker` is a second program that verifies a result. It takes the same list of numbers as `push_swap`, reads operations from standard input (one per line) and applies them silently to the stacks. When input ends, it prints `OK` if stack `a` is sorted and stack `b` is empty, `KO` otherwise. It prints `Error` on stderr for invalid numbers (non-integers, duplicates, out of `int` range) and for unknown or badly formatted instructions.
 
```sh
make bonus
ARG="3 2 1 5 4"; ./push_swap $ARG | ./checker $ARG     # OK
echo "sa" | ./checker 3 2 1                            # KO
```
 
The checker reuses the argument parsing and the stack code of `push_swap`. It has its own silent versions of the operations (`bonus_ops.c`, `bonus_combined_ops.c`), so applying a move prints nothing. Instructions are validated as they are read, so an invalid line is reported without waiting for the end of the input.

## Resources

- Wikipédia
- Butterfly sort write-ups from the 42 community
- Tester used: https://github.com/nda-cunh/push_swap_tester
- Stackoverflow
- Peer to peer 

**AI usage:** an AI assistant (Claude) was used for code review, debugging, explanations of C concepts, test tooling (number generator, tester runner) and drafting this README. All code was understood, tested and integrated by the authors.

## Workflow

- *vduryee* : handled the selection sort, the parsing and the bonus.
- *alegaspa* : worked on the butterfly, radix sort algorithms and optimization for every sort.