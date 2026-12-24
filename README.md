*This project has been created as part of the 42 curriculum by abdemahm, mtraichl.*

# push_swap

## Description

`push_swap` is a 42 curriculum project whose goal is to sort a list of unique signed integers using two **stacks** (last-in, first-out containers named `a` and `b`) and a restricted set of 11 stack operations, while generating as few operations as possible.

The program starts with all input numbers in stack `a` (the first argument is at the top of `a`) and an empty stack `b`. It prints one operation per line to standard output (`stdout`) so that, when applied in order, stack `a` is sorted in ascending order (smallest number at the top) and stack `b` is empty.

Our implementation includes:

- **Input parsing and validation** (`parsing.c`, `adaptive.c`, `check_input.c`, `push_swap.c`, `get_disorder.c`): joins arguments, splits on whitespace, checks integer format, checks 32-bit signed integer bounds (`INT_MIN` to `INT_MAX`), and rejects duplicates.
- **Four sorting strategies** selectable by flag:
  - `--simple`: selection sort on stack `a` (`simple.c`).
  - `--medium`: chunk-based sort using ranked indices and `ceil(sqrt(n))` chunks (`medium.c`, `chunks_sort.c`, `chunks_utlis.c`).
  - `--complex`: recursive range-based quicksort across stacks `a` and `b` using ranked indices (`complex.c`).
  - `--adaptive` (default): direct small-input sorts for `n <= 5` (`sort_2.c`, `sort_3.c`, `sort_5`) and disorder-based switching between `simple`, `medium`, and `complexe` for `n > 5` (`adaptive.c`, `get_disorder.c`).
- **Benchmark mode** (`--bench`): prints the input **disorder** (fraction of out-of-order pairs), chosen strategy and complexity label, total operation count, and counts of all 11 operations to standard error (`stderr`) (`ft_bench.c`).
- **Bonus verifier** (`checker`): reads operations from standard input (`stdin`) via `get_next_line`, applies them to the input stack, and prints `OK` or `KO` (`main_checker.c`, `checker_bonus.c`, `check_ops.c`).
- **Bundled support libraries**: custom `ft_printf` (providing `ft_printf` and `ft_dprintf`) and `libft` (adapted so `t_stack` nodes form a doubly linked list and `ft_split` accepts a string of separator characters).

---

## Instructions

### Compilation

The project builds with `cc` and `make` using the flags `-Wall -Wextra -Werror -g` (plus `-Iincludes`).

| Rule | Target / Action |
|------|-----------------|
| `make` or `make all` | Builds `ft_printf/libftprintf.a` (which builds `ft_printf/libft/libft.a`), copies it to `libpush.a`, archives the 17 mandatory object files into `libpush.a`, and links `main.c` with `libpush.a` to produce `push_swap`. |
| `make bonus` | Archives the 5 bonus object files (`main_checker.c`, `checker_bonus.c`, `check_ops.c`, `get_next_line.c`, `get_next_line_utils.c`) into `libpush_bonus.a` and links it with `libpush.a` to produce `checker`. |
| `make clean` | Runs `make -C ft_printf clean` and removes all root mandatory and bonus `.o` files. |
| `make fclean` | Runs `clean`, runs `make -C ft_printf fclean`, and removes `push_swap`, `libpush.a`, `libpush_bonus.a`, and `checker`. |
| `make re` | Runs `fclean` followed by `all`. |

`.PHONY` declares `all`, `bonus`, `re`, `clean`, and `fclean`.

Sub-directory Makefiles (`ft_printf/Makefile` and `ft_printf/libft/Makefile`) also support `all`, `clean`, `fclean`, and `re`; `ft_printf/Makefile` additionally defines `bonus` (builds `.bonus` using `bonus_src/`).

### Usage

```sh
./push_swap [--bench] [--simple | --medium | --complex | --adaptive] <int> <int> ...
```

| Flag | Position | Effect |
|------|----------|--------|
| `--bench` | Must be `argv[1]` | Prints benchmark statistics to `stderr` after sorting (only when there are at least 2 numbers). |
| `--simple` | `argv[1]`, or `argv[2]` if `argv[1]` is `--bench` | Forces `simple()` (selection sort). |
| `--medium` | `argv[1]`, or `argv[2]` if `argv[1]` is `--bench` | Forces `medium()` (chunk sort). |
| `--complex` | `argv[1]`, or `argv[2]` if `argv[1]` is `--bench` | Forces `complexe()` (recursive quicksort). |
| `--adaptive` | `argv[1]`, or `argv[2]` if `argv[1]` is `--bench` | Explicitly selects `adaptive_mode()`. This is also the default when no strategy flag is given. |

Flags are parsed in `string_handler()` (`parsing.c`) in that fixed order (`--bench` first, then at most one strategy flag).

### Examples with Real Output

Sorting with the default adaptive strategy (`n = 3`, runs `sort_3`):

```sh
$ ./push_swap 3 2 1
ra
sa
```

Sorting with each strategy on `5 2 4 1 3`:

```sh
$ ./push_swap --simple 5 2 4 1 3
rra
rra
pb
ra
ra
pb
ra
pb
ra
pb
pa
pa
pa
pa
```

```sh
$ ./push_swap --medium 5 2 4 1 3
ra
ra
ra
pb
ra
ra
pb
pb
pb
pb
pa
rb
pa
rrb
pa
pa
pa
```

```sh
$ ./push_swap --complex 5 2 4 1 3
ra
pb
ra
pb
pb
sa
pa
rb
rb
sb
pa
pa
```

```sh
$ ./push_swap --adaptive 3 2 1
ra
sa
```

Sorting with `--bench` (operations go to `stdout`, benchmark lines go to `stderr`):

```sh
$ ./push_swap --bench --simple 5 2 4 1 3
rra
rra
pb
ra
ra
pb
ra
pb
ra
pb
pa
pa
pa
pa
[bench] disorder:  70.00%
[bench] strategy: Simple / O(n²)
[bench] total_ops: 14	
[bench] sa: 0	sb: 0	ss: 0	pa: 4	pb: 4	
[bench] ra: 4	rb: 0	rr: 0	rra: 2	rrb: 0	rrr: 0	
```

Already sorted input with `--bench`:

```sh
$ ./push_swap --bench 1 2 3 4 5
[bench] disorder:  0.00%
[bench] strategy: Sorted / O(1)
[bench] total_ops: 0	
[bench] sa: 0	sb: 0	ss: 0	pa: 0	pb: 0	
[bench] ra: 0	rb: 0	rr: 0	rra: 0	rrb: 0	rrr: 0	
```

Quoted numbers work alongside a flag (for example `--bench` or `--simple`):

```sh
$ ./push_swap --bench --simple "3 2 1"
rra
pb
ra
pb
pa
pa
[bench] disorder:  100.00%
[bench] strategy: Simple / O(n²)
[bench] total_ops: 6	
[bench] sa: 0	sb: 0	ss: 0	pa: 2	pb: 2	
[bench] ra: 1	rb: 0	rr: 0	rra: 1	rrb: 0	rrr: 0	
```

### Input Rules and Error Handling

Errors print `Error\n` to `stderr` and exit with status `1` via `error_exit()`.

| Case | Example | Actual Behavior |
|------|---------|-----------------|
| No arguments | `./push_swap` | Exits immediately with status `0` and no output (`convert_args()`). |
| One element | `./push_swap 42` | Exits with status `0` and no output. |
| One element with `--bench` | `./push_swap --bench 42` | Exits with status `0` and no output (skipped because `i > 1` is required in `push_swap()`). |
| Already sorted | `./push_swap 1 2 3 4 5` | Prints nothing to `stdout`, exits with status `0`. With `--bench`, prints `Sorted / O(1)` to `stderr`. |
| Valid signs and bounds | `./push_swap +5 -3 0` or `2147483647 -2147483648 0` | Accepted. |
| Non-integers | `1 abc 2`, `1a 2`, `1.5 2`, `+`, `-` | `Error\n` on `stderr`, exit `1` (`is_integer()`). |
| Integer overflow / underflow | `2147483648 1`, `-2147483649 1`, `99999999999999999999999 1` | `Error\n` on `stderr`, exit `1` (`ft_atoi_safe()`). |
| Duplicates | `3 1 3`, `01 1`, `+0 -0` | `Error\n` on `stderr`, exit `1` (`check_is_dup()`). |
| Empty or whitespace-only argument | `""`, `1 "" 2`, `"   "`, `"\t\n"` | `Error\n` on `stderr`, exit `1` (`check_invalid_args()`). |
| Unknown flag | `--foo 3 2 1` | Not skipped by `string_handler()`, fails `is_integer()`, prints `Error\n`, exit `1`. |
| Wrong flag order / repeated / trailing flags | `--simple --bench 3 2 1`, `--simple --simple 3 2 1`, `--bench --bench 3 2 1`, `3 2 1 --simple` | The extra or misplaced flag stays in the token list, fails `is_integer()`, prints `Error\n`, exit `1`. |
| Flags with no numbers | `--bench`, `--simple` | `string_handler()` returns `NULL`, prints `Error\n`, exit `1`. |

Whitespace separators used by `ft_split()` in `string_handler()` are `" \n\t\a\b\v\f\r"`. Note that `check_invalid_args()` checks ASCII codes `7` through `13` (`\a`, `\b`, `\t`, `\n`, `\v`, `\f`, `\r`) and `' '`.

### Verifying a Result

With the bonus `checker` (accepts the same numeric arguments and reads one operation per line from `stdin`):

```sh
$ ./push_swap --complex 5 2 4 1 3 | ./checker 5 2 4 1 3
OK
```

```sh
$ printf 'sa\n' | ./checker 3 2 1
KO
```

```sh
$ printf 'xx\n' | ./checker 3 2 1
Error
```

Notice what `checker` accepts and outputs:

- Valid operation lines must end with `\n` (for example `sa\n`, `rra\n`, `pb\n`). A missing newline, blank line, trailing space, or unknown operation prints `Error\n` to `stderr` and exits with status `1`.
- Output is `OK` or `KO` to `stdout` (without a trailing newline).
- With no arguments, `checker` exits with status `0` and prints nothing.
- With valid arguments and empty `stdin`, it prints `OK` if already sorted and `KO` otherwise.
- With invalid integer arguments (non-integer, duplicate, empty string, overflow), it prints `Error\n` to `stderr` and exits with status `1`.

If the 42-provided `checker_linux` binary is available on your machine, you can verify with:

```sh
ARG="5 2 4 1 3"
./push_swap $ARG | ./checker_linux $ARG
```

(`checker_linux` was not installed in this environment, so verification here used a standalone Python checker outside the repository and the bonus `checker`.)

---

## How the Code Works

### Execution Flow

```text
argv (CLI arguments)
  |
  v
main() [main.c]
  |
  v
push_swap(ac, av) [push_swap.c]
  |
  +--> convert_args(ac, av) [adaptive.c]
  |      |-- ac < 2 -----------------------> exit(0)
  |      |-- check_invalid_args(ac, av) ---> empty/whitespace arg -> Error\n, exit(1)
  |      |-- string_handler(ac, av) -------> skip flags, join_args(), ft_split()
  |      |-- check_input(i, avclean) ------> is_integer() -> Error\n, exit(1)
  |      |-- convert_to_int(i, avclean) ---> ft_atoi_safe() -> Error\n, exit(1)
  |      |-- free_split(avclean)
  |      |-- check_is_int() & check_is_dup() -> Error\n, exit(1)
  |      '-- returns long *avint
  |
  +--> string_handler(ac, av) [parsing.c] -> returns char **avclean (again, to count i)
  |
  +--> allocate_and_fill_list(avint, i) [sort_3.c]
  |      |-- ft_calloc(1, sizeof(t_stacks))
  |      |-- malloc((2*i + i*i/2) + 1) filled with '$' for head->operations
  |      '-- ft_lstadd_back(&head->a, ft_lstnew(&avint[k])) for k = 0..i-1
  |
  +--> if (head && head->operations && avclean && i > 1)
  |      |-- is_sorted(head) == 1 ---------> strat = "Sorted"
  |      |-- is_sorted(head) == 0 ---------> choose_sorting(av, avint, &head, avclean)
  |      |                                     |-- --simple  -> simple(head)
  |      |                                     |-- --medium  -> medium(head)
  |      |                                     |-- --complex -> complexe(head)
  |      |                                     '-- default / --adaptive -> adaptive_mode()
  |      |                                           |-- i == 2 -> sort_2(head)
  |      |                                           |-- i == 3 -> sort_3(head)
  |      |                                           |-- i <= 5 -> sort_5(head) -> simple(head)
  |      |                                           '-- i > 5  -> get_disorder(i, avint)
  |      |                                                          |-- < 2000 -> simple()
  |      |                                                          |-- < 5000 -> medium()
  |      |                                                          '-- >= 5000 -> complexe()
  |      |-- print_operations(head->operations) [sort_3.c] -> check_char() -> stdout
  |      '-- if av[1] == "--bench" -> ft_bench(&head, get_disorder(i, avint), strat) -> stderr
  |
  v
free_all_man(head, avint, avclean) [parsing.c]
  |
  v
return to main() (exit 0)
```

### Stages in Order

1. **Argument validation and flag skipping** — `convert_args()` (`adaptive.c`), `check_invalid_args()` (`push_swap.c`), `string_handler()` (`parsing.c`):
   - If `ac < 2`, `convert_args()` calls `exit(0)`.
   - `check_invalid_args()` scans every `av[i]` (`i >= 1`). While the character is ASCII `7..13` or `' '` or `'\0'`, it checks for `'\0'` and exits with `Error\n` if an argument is empty or contains only whitespace characters.
   - `string_handler()` starts at `i = 1`, advances past `"--bench"` if present at `av[1]`, then advances past one of `"--simple"`, `"--medium"`, `"--complex"`, or `"--adaptive"` at `av[i]`. If `i >= ac` (no numbers remain), it returns `NULL`, and `convert_args()` exits with `Error\n`.
   - `join_args()` concatenates the remaining `av[i..ac-1]` separated by `" "`, and `ft_split()` splits the joined string on `" \n\t\a\b\v\f\r"` into `char **avclean`. The temporary joined string is freed immediately.

2. **Numeric validation and conversion** — `check_input()` / `is_integer()` (`check_input.c`), `convert_to_int()` (`get_disorder.c`), `ft_atoi_safe()` (`adaptive.c`), `check_is_int()`, `check_is_dup()` / `is_dup()` (`check_input.c`):
   - `check_input()` calls `is_integer()` on each token: allows an optional leading `+` or `-` at index `0`, then requires every character (including the character immediately after a sign) to pass `ft_isdigit()`.
   - `convert_to_int()` allocates `long *avint` of length `i` and converts each token with `ft_atoi_safe()`, which parses into a `long` and rejects any value outside `[INT_MIN, INT_MAX]` (`-2147483648` to `2147483647`) or any trailing non-digit.
   - `avclean` is freed with `free_split()`.
   - `check_is_int()` re-verifies bounds `[-2147483648, 2147483647]`.
   - `check_is_dup()` calls `is_dup()` for each element to count occurrences in `avint` and rejects any value appearing more than once.

3. **Counting elements and building stack `a`** — `string_handler()` (`parsing.c`), `allocate_and_fill_list()` (`sort_3.c`):
   - `push_swap()` calls `string_handler()` a second time only to count `i` (the number of tokens).
   - `allocate_and_fill_list()` allocates `t_stacks *head` via `ft_calloc(1, sizeof(t_stacks))`, so `head->a` and `head->b` start as `NULL`.
   - It allocates `head->operations` with size `((2 * n) + ((n * n) / 2)) + 1`, fills the first `size` bytes with the **sentinel** character `'$'` (a marker indicating unused slots), and terminates it with `'\0'`.
   - For each `k` from `0` to `n - 1`, it creates a node with `ft_lstnew(&avint[k])` and appends it to the back of `head->a` with `ft_lstadd_back()`. Because each element is appended to the back, `avint[0]` sits at the head (top) of stack `a`.

4. **Sorted check** — `is_sorted()` (`simple.c`):
   - When `i > 1`, `is_sorted(head)` walks `head->a` checking whether any `next->num < tmp->num`. If none, sorting is skipped and `strat` is set to `"Sorted"`.

5. **Ranking / indexing** (when `medium` or `complexe` runs) — `set_index()` (`chunks_utlis.c`):
   - Assigns each node's `index` field the count of nodes in stack `a` whose `num` is strictly smaller than `a->num`. This maps any set of `n` distinct integers into the contiguous **rank** range `0 .. n - 1` while preserving relative order (**coordinate compression**).

6. **Disorder computation** — `get_disorder()` (`get_disorder.c`):
   - Computes the disorder directly from the unmodified `long *avint` array as an integer in `0 .. 10000` (representing hundredths of a percent).
   - Called inside `adaptive_mode()` before any sorting move when `n > 5`, and again in `push_swap()` to pass into `ft_bench()` when `--bench` is active. Because `avint` is never mutated, the value always reflects the initial input order.

7. **Strategy selection** — `choose_sorting()` (`push_swap.c`), `adaptive_mode()` (`adaptive.c`):
   - `choose_sorting()` checks `av[1]` and `av[2]` for `--simple`, `--medium`, or `--complex`.
   - Otherwise it calls `adaptive_mode()`, which handles `i == 2` (`sort_2`), `i == 3` (`sort_3`), `i <= 5` (`sort_5` -> `simple`), and `i > 5` using `get_disorder()`.

8. **Sorting and recording operations** — `simple.c`, `medium.c`, `chunks_sort.c`, `complex.c`, `sort_2.c`, `sort_3.c`, and stack primitives (`push_stack.c`, `swap_stack.c`, `rotate_stack.c`, `reverse_rotate_stack.c`):
   - Operations are not printed immediately. Instead, each primitive finds the first `'$'` in `head->operations` using `ft_strchr()` and overwrites it with a 1-character opcode (`'1'`–`'9'`, `'a'`, `'b'`).

9. **Printing operations** — `print_operations()` (`sort_3.c`), `check_char()` (`ft_bench.c`):
   - Walks `head->operations` until `'\0'` or `'$'` and prints the matching operation name followed by `\n` to `stdout` using `ft_printf()`.

10. **Benchmark output** — `ft_bench()` (`ft_bench.c`):
    - If `av[1]` equals `"--bench"`, prints 5 lines to `stderr` using `ft_dprintf(2, ...)`.

11. **Freeing memory** — `free_all_man()` (`parsing.c`):
    - Frees `avclean` (`free_split()`), `avint`, stack `a` (`ft_lstclear()`), stack `b` (`ft_lstclear()`), `head->operations`, and `head`.

### Bonus `checker` Flow

`main()` (`main_checker.c`) calls `checker_push_swap()` (`checker_bonus.c`):

1. If `ac < 2`, returns immediately.
2. Validates and parses arguments using the same `convert_args()`, `string_handler()`, and `allocate_and_fill_list()` functions.
3. `read_op(&ops)` (`check_ops.c`) reads lines from file descriptor `0` (`stdin`) with `get_next_line(0)`. Each line is checked by `check_operation()` against the 11 exact strings ending in `'\n'`. Valid lines are turned into `t_operations` nodes by `create_op_node()` and appended by `op_addback()`. Any invalid line calls `get_next_line(-2)`, returns `0`, frees all structures, and exits with `Error\n` (`error_exit(NULL, NULL)`).
4. `sorte_using_ops()` (`checker_bonus.c`) walks the `t_operations` list and dispatches each node to `choose_operation()`, which calls the matching stack primitive (`sa`, `sb`, `ss`, `ra`, `rb`, `rr`, `pa`, `pb`, `rra`, `rrb`, `rrr`).
5. `verify_if_sorted()` (`simple.c`) returns `"KO"` if stack `b` is non-empty or any adjacent pair in `a` is out of order, else `"OK"`. `checker_push_swap()` prints it with `ft_printf("%s", ...)` (no trailing newline).
6. `free_all()` frees the `t_operations` list (`free_ops()`), `avclean`, `avint`, both stacks, `head->operations`, and `head`.

### Data Structures

#### `t_stack` (`ft_printf/libft/libft.h`)

A **doubly linked list** node (each node points to both the previous and next node) representing one element in a stack:

```c
typedef struct s_stack
{
	long	num;
	void	*prev;
	void	*next;
	size_t	index;
}			t_stack;
```

| Field | Type | Meaning |
|-------|------|---------|
| `num` | `long` | Integer value stored in this node (validated to fit in `int`). |
| `prev` | `void *` | Pointer to the node closer to the top (`NULL` at the top of the stack). |
| `next` | `void *` | Pointer to the node closer to the bottom (`NULL` at the bottom of the stack). |
| `index` | `size_t` | Rank `0 .. n - 1` assigned by `set_index()` before `chunks_sort()` or `complexe()`. Uninitialized until `set_index()` runs. |

The **top of the stack** is the head pointer (`head->a` or `head->b`), where `prev == NULL`. The **bottom of the stack** is the tail node found by `ft_lstlast()`, where `next == NULL`.

#### `t_stacks` (`push_swap.h`)

Holds both stacks and the encoded operations buffer:

```c
typedef struct s_stacks
{
	t_stack				*a;
	t_stack				*b;
	char				*operations;
}						t_stacks;
```

| Field | Type | Meaning |
|-------|------|---------|
| `a` | `t_stack *` | Head (top) pointer of stack `a`. |
| `b` | `t_stack *` | Head (top) pointer of stack `b`. |
| `operations` | `char *` | Heap-allocated buffer pre-filled with `'$'`, recording executed operations as single characters before printing. |

#### `t_chunks` (`push_swap.h`)

Represents an inclusive rank interval `[min, max]`, used both by `chunks_sort()` and by `complexe()`:

```c
typedef struct s_chunks
{
	size_t				min;
	size_t				max;
}						t_chunks;
```

| Field | Type | Meaning |
|-------|------|---------|
| `min` | `size_t` | Smallest rank (inclusive) in this chunk or partition. |
| `max` | `size_t` | Largest rank (inclusive) in this chunk or partition. |

#### `t_operations` (`push_swap.h`)

Doubly linked list node storing one parsed operation read by the bonus `checker`:

```c
typedef struct s_operations
{
	struct s_operations	*prev;
	struct s_operations	*next;
	char				c1;
	char				c2;
	char				c3;
}						t_operations;
```

| Field | Type | Meaning |
|-------|------|---------|
| `prev` | `struct s_operations *` | Previous operation node (`NULL` for the first). |
| `next` | `struct s_operations *` | Next operation node (`NULL` for the last). |
| `c1` | `char` | First character of the operation (`'s'`, `'p'`, or `'r'`). |
| `c2` | `char` | Second character (`'a'`, `'b'`, `'s'`, or `'r'`). |
| `c3` | `char` | Third character for 3-letter ops (`'a'`, `'b'`, or `'r'`), or `'0'` for 2-letter ops. |

#### `t_flags` and `t_man` (`ft_printf/includes/ft_printf_bonus.h`)

These two structs exist only in `ft_printf`'s bonus sources (not linked by `push_swap`'s default `Makefile`, which builds `ft_printf`'s mandatory library):

- `t_flags`: `plus`, `mines`, `hash`, `zero`, `space`, `doth_number`, `dot`, `width` (`ssize_t`) — parsed format flags, precision, and width.
- `t_man`: `zeros`, `perfix_len`, `perfix_type[3]`, `pad`, `src_len`, `left` (`ssize_t` / `char[3]`) — computed padding and prefix layout.

### Memory Management

| Allocation | Where | Freed where | On error |
|------------|-------|-------------|----------|
| Joined argument string (`str`) | `join_args()` (`parsing.c`) | Previous string freed on each join; final string freed in `string_handler()`. | Returns `NULL` to `convert_args()`, which calls `error_exit(NULL, NULL)`. |
| Token array (`avclean`) | `ft_split()` via `string_handler()` (`parsing.c`) | First copy freed in `convert_args()` after `convert_to_int()`; second copy freed in `free_all_man()` (or `free_all()` in `checker`). | Freed by `error_exit(avclean, NULL)` or `free_split()` inside `ft_split()` if a word allocation fails. |
| Integer array (`avint`) | `convert_to_int()` (`get_disorder.c`) | `free_all_man()` / `free_all()`. | Freed by `error_exit()` on `ft_atoi_safe()`, `check_is_int()`, or `check_is_dup()` failure. |
| `t_stacks *head` | `allocate_and_fill_list()` (`sort_3.c`) | `free_all_man()` / `free_all()`. | If `ft_calloc` fails, calls `error_exit(NULL, avint)`. |
| `head->operations` | `allocate_and_fill_list()` (`sort_3.c`) | `free_all_man()` / `free_all()`. | If `malloc` fails, `head` is returned with `head->operations == NULL`; `push_swap()` skips sorting and frees everything. |
| Stack nodes (`t_stack`) | `ft_lstnew()` inside `allocate_and_fill_list()` | `ft_lstclear(&head->a)` and `ft_lstclear(&head->b)` in `free_all_man()` / `free_all()`. | `ft_lstnew()` returns `NULL` on failure; `ft_lstadd_back()` ignores `NULL`. |
| Chunk array (`t_chunks **chunks` and each `t_chunks`) | `chunks_create()` / `fill_chunks()` (`chunks_utlis.c`) | End of `chunks_sort()` (`chunks_sort.c`). | Frees already-allocated entries and `chunks`, writes `Error\n`, exits `1`. |
| Checker line buffers (`line`, `stash`, `buffer`) | `get_next_line()` (`get_next_line.c`) | Freed in `create_op_node()`, `check_operation()`, `free_vars()`, or `exit_r()` (via `get_next_line(-2)`). | `read_op()` calls `get_next_line(-2)` before returning `0`. |
| Checker op nodes (`t_operations`) | `create_op_node()` (`check_ops.c`) | `free_ops()` inside `free_all()` (`checker_bonus.c`). | `free_all()` runs before `error_exit(NULL, NULL)` when `read_op()` returns `0`. |

---

## The Operations

In `head->operations`, each executed operation is stored as a single character code and later translated to text by `check_char()` (`ft_bench.c`). In the examples below, stacks are written `[top, ..., bottom]`.

| Op | Code | Effect | Function (File) | Before (`a` / `b`) | After (`a` / `b`) |
|----|------|--------|-----------------|--------------------|-------------------|
| `sa` | `'1'` | Swap the top two elements of `a` (no-op if fewer than 2). | `sa()` / `swap_stack()` (`swap_stack.c`) | `[2, 1, 3]` / `[]` | `[1, 2, 3]` / `[]` |
| `sb` | `'2'` | Swap the top two elements of `b` (no-op if fewer than 2). | `sb()` / `swap_stack()` (`swap_stack.c`) | `[]` / `[5, 9, 1]` | `[]` / `[9, 5, 1]` |
| `ss` | `'3'` | Execute `sa` and `sb`, then replace the `'1'`/`'2'` pair with `'3'` and `'$'`. | `ss()` (`swap_stack.c`) | `[2, 1]` / `[4, 3]` | `[1, 2]` / `[3, 4]` |
| `pa` | `'a'` | Pop the top element of `b` and push it onto the top of `a` (no-op if `b` is empty). | `pa()` / `push_stack()` (`push_stack.c`) | `[3, 4]` / `[2, 1]` | `[2, 3, 4]` / `[1]` |
| `pb` | `'b'` | Pop the top element of `a` and push it onto the top of `b` (no-op if `a` is empty). | `pb()` / `push_stack()` (`push_stack.c`) | `[2, 3, 4]` / `[1]` | `[3, 4]` / `[2, 1]` |
| `ra` | `'4'` | Move the top element of `a` to the bottom of `a` (rotate up; no-op if `< 2`). | `ra()` / `rotate_stack()` (`rotate_stack.c`) | `[1, 2, 3]` / `[]` | `[2, 3, 1]` / `[]` |
| `rb` | `'5'` | Move the top element of `b` to the bottom of `b` (rotate up; no-op if `< 2`). | `rb()` / `rotate_stack()` (`rotate_stack.c`) | `[]` / `[1, 2, 3]` | `[]` / `[2, 3, 1]` |
| `rr` | `'6'` | Execute `ra` and `rb`, then replace the `'4'`/`'5'` pair with `'6'` and `'$'`. | `rr()` (`rotate_stack.c`) | `[1, 2]` / `[3, 4]` | `[2, 1]` / `[4, 3]` |
| `rra` | `'7'` | Move the bottom element of `a` to the top of `a` (rotate down; no-op if `< 2`). | `rra()` / `reverse_rotate_stack()` (`reverse_rotate_stack.c`) | `[1, 2, 3]` / `[]` | `[3, 1, 2]` / `[]` |
| `rrb` | `'8'` | Move the bottom element of `b` to the top of `b` (rotate down; no-op if `< 2`). | `rrb()` / `reverse_rotate_stack()` (`reverse_rotate_stack.c`) | `[]` / `[1, 2, 3]` | `[]` / `[3, 1, 2]` |
| `rrr` | `'9'` | Execute `rra` and `rrb`, then replace the `'7'`/`'8'` pair with `'9'` and `'$'`. | `rrr()` (`reverse_rotate_stack.c`) | `[1, 2, 3]` / `[4, 5, 6]` | `[3, 1, 2]` / `[6, 4, 5]` |

---

## Disorder Metric

The **disorder** measures how far an input sequence is from being sorted, based on **inversions** (pairs of indices `(i, j)` with `i < j` and `a[i] > a[j]`, called "mistakes"):

```text
disorder = mistakes / total_pairs
where total_pairs = n * (n - 1) / 2
```

- Already sorted input has `disorder = 0` (`0.00%`).
- Completely reversed input has `disorder = 1` (`100.00%`).

### How Our Code Computes It

`get_disorder(int ac, long *av)` (`get_disorder.c`) avoids floating-point arithmetic by multiplying every mistake by `10000` (fixed-point **basis points**, where `10000` equals `100.00%`):

```c
while (i < ac)
{
	j = i + 1;
	while (j < ac)
	{
		if (av[i] > av[j])
			mistakes += 10000;
		j++;
	}
	i++;
}
res = (mistakes / (ac * (ac - 1) / 2));
return (res);
```

- **When it runs**: `adaptive_mode()` calls `get_disorder(i, avint)` before any sorting move when `i > 5`. `push_swap()` also calls `get_disorder(i, avint)` when printing `--bench` output; it reads `avint` (the original input array, never modified during sorting), so the printed percentage always reflects the input before any move.
- **Rounding**: integer division truncates toward zero (for example, `23 * 10000 / 120 = 1916`, printed as `19.16%`).
- **Cost**: CPU time is `O(n²)` (`n * (n - 1) / 2` comparisons); extra memory is `O(1)`.

### Worked Example by Hand

Input: `5 2 4 1 3` (`n = 5`, `total_pairs = 5 * 4 / 2 = 10`).

| Pair `(i, j)` | Values `(a[i], a[j])` | `a[i] > a[j]`? |
|---------------|-----------------------|----------------|
| `(0, 1)` | `(5, 2)` | Yes (mistake 1) |
| `(0, 2)` | `(5, 4)` | Yes (mistake 2) |
| `(0, 3)` | `(5, 1)` | Yes (mistake 3) |
| `(0, 4)` | `(5, 3)` | Yes (mistake 4) |
| `(1, 2)` | `(2, 4)` | No |
| `(1, 3)` | `(2, 1)` | Yes (mistake 5) |
| `(1, 4)` | `(2, 3)` | No |
| `(2, 3)` | `(4, 1)` | Yes (mistake 6) |
| `(2, 4)` | `(4, 3)` | Yes (mistake 7) |
| `(3, 4)` | `(1, 3)` | No |

- `mistakes = 7 * 10000 = 70000`
- `res = 70000 / 10 = 7000` (`0.70`, displayed by `ft_bench()` as `70.00%`)
- Confirmed with `./push_swap --bench 5 2 4 1 3`: `[bench] disorder:  70.00%`.

---

## Algorithms

Below is every sorting algorithm and supporting technique present in the codebase.

### 1. Two-Element Sort (`sort_2`)

- **a) Idea**: If the two elements in stack `a` are out of order, swap them once.
- **b) Steps**: `sort_2()` (`sort_2.c`) sets `tmp = (*head)->a->next`. If `(*head)->a->num > tmp->num`, it calls `sa(head)`.
- **c) Worked example** (`./push_swap 2 1`):
  - Start: `a=[2, 1] b=[]`
  - `1. sa`: `a=[1, 2] b=[]`
- **d) Complexity**:
  - Push_swap operations: `0` or `1` (`O(1)`).
  - CPU time: `O(1)`.
  - Extra memory: `O(1)`.
- **e) Fit, strengths, weak cases**: Exact minimum for `n = 2`. Only valid when `ft_lstsize(a) == 2`.
- **f) Constants**: None.

### 2. Three-Element Sort (`sort_3` and `do_do`)

- **a) Idea**: Enumerate all 6 permutations of 3 elements and emit the exact shortest move sequence (0, 1, or 2 operations).
- **b) Steps**: `sort_3()` (`sort_3.c`) reads `node1`, `node2`, `node3`:
  - If `node1 > node2`:
    - If `node2 > node3` (`3 2 1`): `ra(head)`, `sa(head)`.
    - Else if `node3 > node1` (`2 1 3`): `sa(head)`.
    - Else (`3 1 2`): `ra(head)`.
  - Else if `node2 > node3`: calls `do_do(head, node1, node3)`:
    - If `node3 > node1` (`1 3 2`): `rra(head)`, `sa(head)`.
    - Else (`2 3 1`): `rra(head)`.
  - Otherwise (`1 2 3`): does nothing.
- **c) Worked examples**:
  - `./push_swap 3 2 1`:
    - Start: `a=[3, 2, 1] b=[]`
    - `1. ra`: `a=[2, 1, 3] b=[]`
    - `2. sa`: `a=[1, 2, 3] b=[]`
  - `./push_swap 2 3 1`:
    - Start: `a=[2, 3, 1] b=[]`
    - `1. rra`: `a=[1, 2, 3] b=[]`
- **d) Complexity**:
  - Push_swap operations: at most `2` (`O(1)`).
  - CPU time: `O(1)`.
  - Extra memory: `O(1)`.
- **e) Fit, strengths, weak cases**: Optimal for every 3-element permutation (never pushes to `b`). Only valid when `ft_lstsize(a) == 3`.
- **f) Constants**: None.

### 3. Selection Sort (`simple` / `selection_sort` / `sort_5`, `get_min_pos`)

- **a) Idea**: Repeatedly find the smallest remaining element in stack `a`, rotate it to the top along the shorter direction (`ra` or `rra`), push it to stack `b` (`pb`), and once only one element remains in `a`, push everything back from `b` to `a` (`pa`). Because minimums are pushed first (ending up deepest in `b`) and maximums last (on top of `b`), popping everything back leaves `a` sorted in ascending order.
- **b) Steps**:
  1. `simple()` (`simple.c`) calls `selection_sort(head)` and returns `"Simple"`. (`sort_5()` in `adaptive.c` also calls `simple(head)` for `n = 4` and `n = 5`.)
  2. `selection_sort()` computes `size = ft_lstsize((*head)->a)` and loops while `size > 1`:
     - `get_min_pos()` (`simple.c`) scans stack `a` from top to bottom and returns the 0-based position `min_pos` of the minimum `num`.
     - **Rotation-direction choice**: if `min_pos <= size / 2`, calls `ra(head)` `min_pos` times; otherwise calls `rra(head)` `size - min_pos` times.
     - Calls `pb(head)` and decrements `size`.
  3. Computes `size = ft_lstsize((*head)->b)` and calls `pa(head)` `size` times.
- **c) Worked example** (`./push_swap --simple 5 2 4 1 3`, 14 ops):
  - Start: `a=[5, 2, 4, 1, 3] b=[]`
  - Step 1 (`min=1` at pos `3 > 5/2=2`, so `5-3=2` `rra` + `pb`):
    - `1. rra`: `a=[3, 5, 2, 4, 1] b=[]`
    - `2. rra`: `a=[1, 3, 5, 2, 4] b=[]`
    - `3. pb`: `a=[3, 5, 2, 4] b=[1]`
  - Step 2 (`min=2` at pos `2 <= 4/2=2`, so `2` `ra` + `pb`):
    - `4. ra`: `a=[5, 2, 4, 3] b=[1]`
    - `5. ra`: `a=[2, 4, 3, 5] b=[1]`
    - `6. pb`: `a=[4, 3, 5] b=[2, 1]`
  - Step 3 (`min=3` at pos `1 <= 3/2=1`, so `1` `ra` + `pb`):
    - `7. ra`: `a=[3, 5, 4] b=[2, 1]`
    - `8. pb`: `a=[5, 4] b=[3, 2, 1]`
  - Step 4 (`min=4` at pos `1 <= 2/2=1`, so `1` `ra` + `pb`):
    - `9. ra`: `a=[4, 5] b=[3, 2, 1]`
    - `10. pb`: `a=[5] b=[4, 3, 2, 1]`
  - Push back to `a`:
    - `11. pa`: `a=[4, 5] b=[3, 2, 1]`
    - `12. pa`: `a=[3, 4, 5] b=[2, 1]`
    - `13. pa`: `a=[2, 3, 4, 5] b=[1]`
    - `14. pa`: `a=[1, 2, 3, 4, 5] b=[]`
- **d) Complexity**:
  - Push_swap operations: there are `n - 1` extractions. At step `k` (from `n` down to `2`), the shortest rotation takes at most `floor(k / 2)` moves, plus `1` `pb`. Returning all `n - 1` items takes `n - 1` `pa`s. Worst case: `sum_{k=2..n} floor(k / 2) + 2(n - 1) ≈ n² / 4 + 2n = O(n²)`. On uniformly random inputs, the expected rotation distance is `≈ k / 4`, giving `≈ n² / 8 + 2n` (matching measured averages of `1456.98` for `n = 100` and `32186.59` for `n = 500`).
  - CPU time: scanning `a` and rotating take `O(n²)`; additionally, each primitive calls `ft_strchr(operations, '$')` from the start of the buffer, so recording `m = O(n²)` operations takes `O(m²) = O(n⁴)` CPU time.
  - Extra memory: `O(1)` locals (excluding the `t_stacks` nodes and the `(2n + n²/2) + 1` byte `operations` buffer).
- **e) Fit, strengths, weak cases**: Very simple and predictable, good for tiny inputs (`n = 4, 5`). Weak on large inputs because operation count grows quadratically; also does not stop early if `a` becomes sorted partway through extraction.
- **f) Constants**: Threshold `min_pos <= size / 2` chooses forward rotation (`ra`) vs reverse rotation (`rra`), minimizing the single-element rotation distance.

### 4. Ranking / Coordinate Compression (`set_index`)

- **a) Idea**: Replace value comparisons with dense **ranks** `0 .. n - 1` stored in each node's `index` field, so both `chunks_sort()` and `complexe()` can split elements into equal-sized numeric intervals regardless of the actual integer values (negative numbers, huge gaps, `INT_MIN`, `INT_MAX`).
- **b) Steps**: `set_index()` (`chunks_utlis.c`) runs a double loop over `(*head)->a`: for each node `a`, it resets `a->index = 0` and increments `a->index` for every node `tmp` in `a` with `a->num > tmp->num`.
- **c) Worked example** (`a = [5, 2, 4, 1, 3]`):
  - `5` is greater than `4` values (`2, 4, 1, 3`) -> `index = 4`
  - `2` is greater than `1` value (`1`) -> `index = 1`
  - `4` is greater than `3` values (`2, 1, 3`) -> `index = 3`
  - `1` is greater than `0` values -> `index = 0`
  - `3` is greater than `2` values (`2, 1`) -> `index = 2`
  - Resulting indices: `[4, 1, 3, 0, 2]`.
- **d) Complexity**:
  - Push_swap operations: `0`.
  - CPU time: `O(n²)` (two nested loops over `a`).
  - Extra memory: `O(1)` (stores rank in the existing `t_stack.index` field).
- **e) Fit, strengths, weak cases**: Eliminates value-distribution sensitivity in `chunks_sort()` and guarantees exact 50/50 partitions in `complexe()`. Because it runs once before sorting, `O(n²)` CPU time is fast for `n <= 500`, though it does not scale well to tens of thousands of elements.
- **f) Constants**: None (ranks always start at `0`).

### 5. Chunk Sort (`medium` / `chunks_sort`, `ft_sqrt`, `chunks_create`, `fill_chunks`, `find_max_pos`, `rotate_b`)

- **a) Idea**: Divide the rank range `0 .. n - 1` into `ceil(sqrt(n))` consecutive **chunks** (buckets of contiguous ranks). Push chunks from `a` to `b` in ascending chunk order (chunk `0` first, largest chunk last) by scanning `a` with `ra`. Then repeatedly locate the maximum rank in `b`, rotate it to the top along the shorter direction (`rb` or `rrb`), and push it back to `a` (`pa`).
- **b) Steps**:
  1. `medium()` (`medium.c`) calls `chunks_sort(head)` and returns `"Medium"`.
  2. `chunks_sort()` (`chunks_sort.c`) exits with status `1` if `(*head)->a` is `NULL`, then computes `n = ft_lstsize((*head)->a)` and `number_of_chunks = ft_sqrt(n)`.
  3. `ft_sqrt(int nb)` (`chunks_utlis.c`) returns `0` if `nb <= 0`, otherwise the smallest positive integer `i` such that `i * i >= nb` (i.e., `ceil(sqrt(nb))`).
  4. `chunks_create(n, number_of_chunks)` (`chunks_utlis.c`) allocates a `NULL`-terminated array of `number_of_chunks + 1` pointers and calls `fill_chunks()`, which sets `chunk_size = n / number_of_chunks`, sets each chunk `i` to `[i * chunk_size, i * chunk_size + chunk_size - 1]`, and extends the last chunk's `max` to `n - 1` so it absorbs any remainder `n % number_of_chunks`.
  5. `set_index(head)` assigns ranks `0 .. n - 1`.
  6. `push_chunks_to_b()` (`chunks_sort.c`) loops over each chunk `i`. It computes `count = max - min + 1` and, while `count > 0`, checks the top of `a`: if `a->index` is in `[min, max]`, it calls `pb(head)` and decrements `count`; otherwise it calls `ra(head)`.
  7. `push_back_to_a()` (`chunks_sort.c`) loops while stack `b` is non-empty, calling `find_max_pos(b)` (0-based position of the largest `index` in `b`), then `rotate_b(head, pos)` (which compares `cost_rb = pos` against `cost_rrb = ft_lstsize(b) - pos` and uses `rb` if `cost_rb <= cost_rrb`, else `rrb`), then `pa(head)`.
  8. Frees each `chunks[i]` and `chunks`.
- **c) Worked example** (`./push_swap --medium 5 2 4 1 3`, 17 ops):
  - `n = 5`, `ft_sqrt(5) = 3` (since `2*2 = 4 < 5 < 9 = 3*3`), `chunk_size = 5 / 3 = 1`.
  - Chunks: `[0, 0]`, `[1, 1]`, `[2, 4]`.
  - Ranks of `[5, 2, 4, 1, 3]`: `[4, 1, 3, 0, 2]`.
  - Phase 1 (`push_chunks_to_b`):
    - Chunk `[0, 0]` (rank `0` = value `1`):
      - `1. ra`: `a=[2, 4, 1, 3, 5] b=[]`
      - `2. ra`: `a=[4, 1, 3, 5, 2] b=[]`
      - `3. ra`: `a=[1, 3, 5, 2, 4] b=[]`
      - `4. pb`: `a=[3, 5, 2, 4] b=[1]`
    - Chunk `[1, 1]` (rank `1` = value `2`):
      - `5. ra`: `a=[5, 2, 4, 3] b=[1]`
      - `6. ra`: `a=[2, 4, 3, 5] b=[1]`
      - `7. pb`: `a=[4, 3, 5] b=[2, 1]`
    - Chunk `[2, 4]` (ranks `2, 3, 4` = values `3, 4, 5`):
      - `8. pb`: `a=[3, 5] b=[4, 2, 1]`
      - `9. pb`: `a=[5] b=[3, 4, 2, 1]`
      - `10. pb`: `a=[] b=[5, 3, 4, 2, 1]`
  - Phase 2 (`push_back_to_a`):
    - `max=5` at pos `0` -> `11. pa`: `a=[5] b=[3, 4, 2, 1]`
    - `max=4` at pos `1` (`cost_rb=1 <= cost_rrb=3`) -> `12. rb`: `a=[5] b=[4, 2, 1, 3]`, `13. pa`: `a=[4, 5] b=[2, 1, 3]`
    - `max=3` at pos `2` (`cost_rb=2 > cost_rrb=1`) -> `14. rrb`: `a=[4, 5] b=[3, 2, 1]`, `15. pa`: `a=[3, 4, 5] b=[2, 1]`
    - `max=2` at pos `0` -> `16. pa`: `a=[2, 3, 4, 5] b=[1]`
    - `max=1` at pos `0` -> `17. pa`: `a=[1, 2, 3, 4, 5] b=[]`
- **d) Complexity**:
  - Push_swap operations: Let `k = ceil(sqrt(n))` and `c = floor(n / k) ≈ sqrt(n)`.
    - Phase 1 scans through `a` with `ra` once per chunk (`k` chunks). At chunk `i`, roughly `n - i * c` elements remain, so worst-case `ra` moves sum to `≈ k * n / 2 ≈ n * sqrt(n) / 2`, plus `n` `pb`s.
    - Phase 2 pushes back in descending rank order. Because each chunk was pushed contiguously into `b`, all remaining elements of the active chunk lie within a contiguous band of size at most `c` (up to `c + (n mod k)` for the last chunk) wrapping across the top/bottom of `b`. Bringing the maximum to the top with `rb`/`rrb` therefore costs `O(sqrt(n))` per element, totaling `O(n * sqrt(n))` rotations plus `n` `pa`s.
    - Combined: `O(n * sqrt(n))` operations.
  - CPU time: `set_index()` is `O(n²)`; recording `m = O(n * sqrt(n))` operations with `ft_strchr()` takes `O(m²) = O(n³)` CPU time.
  - Extra memory: `O(sqrt(n))` for the `chunks` array and `t_chunks` structs (plus the `t_stacks` nodes and `operations` buffer).
- **e) Fit, strengths, weak cases**: Naturally matches the `O(n√n)` requirement for medium disorder and performs very well at `n = 100` (avg `809.61`, slightly beating `--complex`). Weak cases: `push_chunks_to_b()` never uses `rra` even when the last element of a chunk is near the bottom of `a`, and for `n` not evenly divisible by `ceil(sqrt(n))` the final chunk absorbs the entire remainder (for example, at `n = 500`, `k = 23`, `chunk_size = 21`, so the first 22 chunks have size `21` while the last chunk `[462, 499]` has size `38`), increasing rotations during `push_back_to_a()`.
- **f) Constants**:
  - `number_of_chunks = ft_sqrt(n)` (`ceil(sqrt(n))`): sets the trade-off between Phase 1 (`ra` scans increase with more chunks) and Phase 2 (`rb`/`rrb` distances decrease with smaller chunks).
  - `chunk_size = n / number_of_chunks`: width of chunks `0 .. k - 2`; the last chunk ends at `n - 1`.
  - `cost_rb <= cost_rrb` in `rotate_b()`: breaks ties toward forward rotation (`rb`).

### 6. Recursive Range Quicksort (`complexe` / `quick_sort_a`, `quick_sort_b`, `partition_a`, `partition_b`)

- **a) Idea**: A **divide-and-conquer** recursive sort that repeatedly splits a contiguous range of ranks `[min, max]` exactly in half around `pivot = (min + max) / 2`. `quick_sort_a()` keeps the upper half in `a`, pushes the lower half to `b`, restores the rotated elements of `a` with `rra`, recursively sorts the upper half in `a`, and then recursively sorts and pulls back the lower half from `b` via `quick_sort_b()`. Because ranks are unique integers `0 .. n - 1`, every partition splits the count exactly in half, avoiding quicksort's usual bad-pivot case.
- **b) Steps**:
  1. `complexe()` (`complex.c`) calls `set_index(head)`, then `quick_sort_a(head, (t_chunks){0, ft_lstsize((*head)->a) - 1})`, and returns `"Complex"`.
  2. `quick_sort_a(head, chunk)`:
     - If `chunk.max <= chunk.min` (size 1): returns (already sorted at top of `a`).
     - If `chunk.max - chunk.min == 1` (size 2): if top `index` > second `index`, calls `sa(head)`; returns.
     - Otherwise calls `mid = partition_a(head, chunk.min, chunk.max)`, then `quick_sort_a(head, {mid + 1, chunk.max})`, then `quick_sort_b(head, {chunk.min, mid})`.
  3. `partition_a(head, first, last)`:
     - `pivot = (first + last) / 2`, `count = last - first + 1`, `rot = 0`.
     - Repeats `count` times: if top of `a` has `index <= pivot`, calls `pb(head)`; else calls `ra(head)` and increments `rot`.
     - If `rot != ft_lstsize((*head)->a)`, calls `rra(head)` `rot` times to pull the upper half back above any previously sorted elements in `a`. (If the upper half is the entire stack `a`, restoring is skipped.)
     - Returns `pivot`.
  4. `quick_sort_b(head, chunk)`:
     - If `chunk.max == chunk.min` (size 1): calls `pa(head)` and returns.
     - If `chunk.max - chunk.min == 1` (size 2): if top `index` < second `index`, calls `sb(head)`; then calls `pa(head)` twice; returns.
     - Otherwise calls `mid = partition_b(head, chunk.min, chunk.max)`, then `quick_sort_a(head, {mid + 1, chunk.max})`, then `quick_sort_b(head, {chunk.min, mid})`.
  5. `partition_b(head, first, last)`:
     - `pivot = (last + first) / 2`, `count = last - first + 1`, `rot = 0`.
     - Repeats `count` times: if top of `b` has `index > pivot`, calls `pa(head)`; else calls `rb(head)` and increments `rot`.
     - If `rot != ft_lstsize((*head)->b)`, calls `rrb(head)` `rot` times to pull the lower half back to the top of `b`.
     - Returns `pivot`.
- **c) Worked example** (`./push_swap --complex 5 2 4 1 3`, 12 ops):
  - Ranks of `[5, 2, 4, 1, 3]`: `[4, 1, 3, 0, 2]`.
  - `quick_sort_a([0, 4])` -> `partition_a(0, 4)`: `pivot = 2`, `count = 5`.
    - `1. ra` (`5`, rank `4 > 2`, `rot=1`): `a=[2, 4, 1, 3, 5] b=[]`
    - `2. pb` (`2`, rank `1 <= 2`): `a=[4, 1, 3, 5] b=[2]`
    - `3. ra` (`4`, rank `3 > 2`, `rot=2`): `a=[1, 3, 5, 4] b=[2]`
    - `4. pb` (`1`, rank `0 <= 2`): `a=[3, 5, 4] b=[1, 2]`
    - `5. pb` (`3`, rank `2 <= 2`): `a=[5, 4] b=[3, 1, 2]`
    - `rot = 2 == ft_lstsize(a) = 2` -> no `rra` needed.
  - `quick_sort_a([3, 4])` (size 2, top `5` > second `4`):
    - `6. sa`: `a=[4, 5] b=[3, 1, 2]`
  - `quick_sort_b([0, 2])` -> `partition_b(0, 2)`: `pivot = 1`, `count = 3`.
    - `7. pa` (`3`, rank `2 > 1`): `a=[3, 4, 5] b=[1, 2]`
    - `8. rb` (`1`, rank `0 <= 1`, `rot=1`): `a=[3, 4, 5] b=[2, 1]`
    - `9. rb` (`2`, rank `1 <= 1`, `rot=2`): `a=[3, 4, 5] b=[1, 2]`
    - `rot = 2 == ft_lstsize(b) = 2` -> no `rrb` needed.
  - `quick_sort_a([2, 2])` (size 1): returns immediately.
  - `quick_sort_b([0, 1])` (size 2, top `1` < second `2`):
    - `10. sb`: `a=[3, 4, 5] b=[2, 1]`
    - `11. pa`: `a=[2, 3, 4, 5] b=[1]`
    - `12. pa`: `a=[1, 2, 3, 4, 5] b=[]`
- **d) Complexity**:
  - Push_swap operations: Each call to `partition_a()` or `partition_b()` on a sub-range of size `m` splits it into `ceil(m / 2)` elements `<= pivot` and `floor(m / 2)` elements `> pivot`. So the recursion tree always has depth `ceil(log2(n))` with disjoint ranges summing to `n` at each level.
    - `partition_a()` performs `m` operations (`pb` + `ra`) plus `rot = floor(m / 2)` `rra` operations (or `0` when `rot == ft_lstsize(a)`).
    - `partition_b()` performs `m` operations (`pa` + `rb`) plus `rot = ceil(m / 2)` `rrb` operations (or `0` when `rot == ft_lstsize(b)`).
    - Therefore each level emits at most `≈ 1.5 * n` operations (plus base-case `pa`, `sa`, `sb` totaling `<= n`), giving a guaranteed worst-case bound of `O(n log n)` operations (`<= 1.5 * n * ceil(log2(n)) + n`).
  - CPU time: `set_index()` is `O(n²)`; recursive partitioning emits `m = O(n log n)` operations, and because each primitive calls `ft_strchr(operations, '$')`, recording takes `O(m²) = O(n² log² n)` CPU time.
  - Extra memory: `O(log n)` call-stack frames (each holding `t_chunks`, `mid`, `tmp`), excluding the `t_stacks` nodes and `operations` buffer.
- **e) Fit, strengths, weak cases**: Very consistent operation count with almost zero variance across random inputs (range of only 37 ops across 100 runs at `n = 500`, averaging `5615.94`), and guaranteed `O(n log n)` worst case without any bad-pivot risk. Weak case: restores rotated elements one by one with `rra`/`rrb` and never merges adjacent operations (`rr`/`rrr`/`ss`), which keeps `n = 500` just above the `5500` "excellent" target and `n = 100` slightly slower than `--medium` (avg `835.75` vs `809.61`).
- **f) Constants**:
  - `pivot = (first + last) / 2` (exact integer midpoint of the rank interval): guarantees balanced halves on every recursive call.
  - Base-case thresholds `max <= min` (size 1) and `max - min == 1` (size 2): stop recursion before partitioning 1- or 2-element ranges.
  - Skip-restore guard `rot != ft_lstsize(stack)`: avoids redundant `rra`/`rrb` when the partition fills the entire stack.

### 7. Operation Combining (`ss`, `rr`, `rrr`)

The primitive functions `ss()` (`swap_stack.c`), `rr()` (`rotate_stack.c`), and `rrr()` (`reverse_rotate_stack.c`) combine pairs of single-stack operations inside `head->operations` by calling both single-stack primitives and then rewriting the last `'1'`->`'3'`, `'4'`->`'6'`, or `'7'`->`'9'` (resetting the following byte to `'$'`). They are used by `checker` when reading `ss\n`, `rr\n`, or `rrr\n` from `stdin`; none of the sorting algorithms in `push_swap` call them or run a post-pass optimizer to merge or cancel emitted operations.

---

## Adaptive Strategy

`adaptive_mode()` (`adaptive.c`) selects the strategy automatically when no strategy flag is passed (or when `--adaptive` is given):

- For `i == 2`: calls `sort_2(head)` (at most 1 op).
- For `i == 3`: calls `sort_3(head)` (at most 2 ops).
- For `i == 4` or `i == 5`: calls `sort_5(head)` -> `simple(head)` (selection sort).
- For `i > 5`: calls `disorder = get_disorder(i, avint)` (scaled `0 .. 10000`) and branches as follows:

| Subject Rule | Code Condition (`adaptive.c`) | Strategy Called | Upper Bound (Ops) | Extra Memory |
|--------------|-------------------------------|-----------------|-------------------|--------------|
| `disorder < 0.2` | `disorder < 2000` | `simple(head)` (selection sort) | `≈ n² / 4 + 2n` (`O(n²)`) | `O(1)` |
| `0.2 <= disorder < 0.5` | `else if (disorder < 5000)` | `medium(head)` (chunk sort) | `O(n√n)` | `O(√n)` |
| `disorder >= 0.5` | `else` | `complexe(head)` (recursive quicksort) | `<= 1.5 n ceil(log2 n) + n` (`O(n log n)`) | `O(log n)` |

### Exact Boundary Verification

The conditions match the subject boundaries exactly (`< 2000` and `< 5000`, so `2000` enters `medium` and `5000` enters `complexe`). Tested with `n = 16` (`total_pairs = 16 * 15 / 2 = 120`, where `24/120 = 0.2000` and `60/120 = 0.5000` are exact):

| Inversions (`n = 16`) | Exact Ratio | Reported Disorder | Selected Strategy | Total Ops |
|-----------------------|-------------|-------------------|-------------------|-----------|
| `23 / 120` | `0.1917` | `19.16%` | `Adaptive / O(n²)` | `33` |
| `24 / 120` | `0.2000` | `20.00%` | `Adaptive / O(n√n)` | `40` |
| `25 / 120` | `0.2083` | `20.83%` | `Adaptive / O(n√n)` | `40` |
| `59 / 120` | `0.4917` | `49.16%` | `Adaptive / O(n√n)` | `53` |
| `60 / 120` | `0.5000` | `50.00%` | `Adaptive / O(nlog(n))` | `62` |
| `61 / 120` | `0.5083` | `50.83%` | `Adaptive / O(nlog(n))` | `63` |

### Reasoning Behind Each Threshold

- **Low disorder (`< 0.2`)**: nearly sorted inputs have few elements far from their final position, so a simple `O(n²)` method avoids the setup and partitioning overhead of chunking or recursive quicksort.
- **Medium disorder (`0.2 <= disorder < 0.5`)**: moderately shuffled inputs benefit from grouping values into `ceil(sqrt(n))` chunks, avoiding both the quadratic growth of selection sort and the full recursive partition overhead of quicksort (at `n = 100`, `--medium` averages `809.61` ops vs `835.75` for `--complex`).
- **High disorder (`>= 0.5`)**: heavily inverted inputs (such as random or reversed permutations) scale best with the balanced `O(n log n)` recursive quicksort, which keeps `n = 500` around `5615.94` ops regardless of input ordering.

Note on `--bench` display for `n <= 5`: `adaptive_mode()` skips `get_disorder()` and calls `sort_2`, `sort_3`, or `sort_5` directly, but `push_swap()` still passes `get_disorder(i, avint)` into `ft_bench()`, which prints `O(n²)`, `O(n√n)`, or `O(nlog(n))` based purely on the disorder thresholds (`ft_complexity()` in `ft_bench.c`).

---

## Benchmark Mode

Passing `--bench` as `argv[1]` (with at least 2 numeric arguments) calls `ft_bench(&head, get_disorder(i, avint), strat)` (`ft_bench.c`). It writes strictly to `stderr` (`fd = 2`) using `ft_dprintf()` and is silent without the flag.

It prints:

1. `[bench] disorder:` followed by two spaces and the percentage with 2 decimal places (`(disorder / 100).(disorder % 100 / 10)(disorder % 10)%`).
2. `[bench] strategy:` followed by the strategy name (`Simple`, `Medium`, `Complex`, `Adaptive`, or `Sorted`) and complexity label (`O(n²)`, `O(n√n)`, `O(nlog(n))`, or `O(1)`).
3. `[bench] total_ops:` followed by the total operation count (`ft_calc_ops()`), a tab, and newline.
4. `[bench]` with tab-separated counts for `sa`, `sb`, `ss`, `pa`, `pb` (`ft_calc_symbol()`).
5. `[bench]` with tab-separated counts for `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr` (`ft_calc_symbol()`).

Real example (`./push_swap --bench --complex 5 2 4 1 3`):

```text
[bench] disorder:  70.00%
[bench] strategy: Complex / O(nlog(n))
[bench] total_ops: 12	
[bench] sa: 1	sb: 1	ss: 0	pa: 3	pb: 3	
[bench] ra: 2	rb: 2	rr: 0	rra: 0	rrb: 0	rrr: 0	
```

---

## Performance

Tested with 100 uniformly random permutations (Python `random.Random(42)`, distinct integers in `[-10000, 10000]`) for each size (`n = 100` and `n = 500`) across all four modes. Every single output (800 runs total) was verified sorted with a standalone Python checker script outside the repository (`fails = 0`). In addition, one random `n = 100` run (`838` ops) and one random `n = 500` run (`5611` ops) were piped through the bonus `checker` and returned `OK`.

### 100 Numbers (Targets: pass `< 2000`, good `< 1500`, excellent `< 700`)

| Strategy | Min | Average | Max | Result vs Targets |
|----------|-----|---------|-----|-------------------|
| `--simple` | `1167` | `1456.98` | `1604` | All 100 pass (`< 2000`); avg is good (`< 1500`). |
| `--medium` | `756` | `809.61` | `877` | All 100 good (`< 1500`); misses excellent (`< 700`). |
| `--complex` | `830` | `835.75` | `844` | All 100 good (`< 1500`); misses excellent (`< 700`). |
| `--adaptive` | `756` | `817.80` | `844` | All 100 good (`< 1500`); misses excellent (`< 700`). |

### 500 Numbers (Targets: pass `< 12000`, good `< 8000`, excellent `< 5500`)

| Strategy | Min | Average | Max | Result vs Targets |
|----------|-----|---------|-----|-------------------|
| `--simple` | `29680` | `32186.59` | `34949` | Expected `O(n²)`; misses pass (`< 12000`). |
| `--medium` | `8277` | `8493.98` | `8800` | All 100 pass (`< 12000`); misses good (`< 8000`). |
| `--complex` | `5597` | `5615.94` | `5634` | All 100 good (`< 8000`); misses excellent (`< 5500`) by `~116` ops on avg. |
| `--adaptive` | `5603` | `6852.83` | `8744` | All 100 pass (`< 12000`); avg is good (`< 8000`). Random permutations cluster around `50%` disorder, so `--adaptive` split between `O(n√n)` and `O(nlog(n))`. |

### Additional Targeted Disorder Runs (`--adaptive`)

Because uniformly random permutations rarely have disorder `< 0.2`, one input per regime was tested separately for `n = 100` and `n = 500`:

| Size | Target Fraction | Reported Disorder | Selected Strategy | Ops |
|------|-----------------|-------------------|-------------------|-----|
| `100` | `0.10` | `10.00%` | `Adaptive / O(n²)` | `209` |
| `100` | `0.35` | `34.98%` | `Adaptive / O(n√n)` | `336` |
| `100` | `0.60` | `60.00%` | `Adaptive / O(nlog(n))` | `832` |
| `500` | `0.10` | `10.00%` | `Adaptive / O(n²)` | `1049` |
| `500` | `0.35` | `34.99%` | `Adaptive / O(n√n)` | `1624` |
| `500` | `0.60` | `60.00%` | `Adaptive / O(nlog(n))` | `5584` |
- **Input parsing and validation** (`parsing.c`, `adaptive.c`, `check_input.c`, `push_swap.c`, `get_disorder.c`): joins arguments, splits on whitespace, checks integer format, checks 32-bit signed integer bounds (`INT_MIN` to `INT_MAX`), and rejects duplicates.

*(Note: to run these unmodified binaries in this environment, the tests above were compiled in a temporary copy outside the repository with `-Wall -Wextra -g` and a temporary `get_next_line -> .` symlink for `main_checker.c`.)*

---

## Resources

### References

- [Selection sort — Wikipedia](https://en.wikipedia.org/wiki/Selection_sort)
- [Quicksort — Wikipedia](https://en.wikipedia.org/wiki/Quicksort)
- [Inversion (discrete mathematics) — Wikipedia](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics))
- [Linux manual page: `malloc(3)`](https://www.man7.org/linux/man-pages/man3/malloc.3.html)
- [Linux manual page: `read(2)`](https://www.man7.org/linux/man-pages/man2/read.2.html)
- [Linux manual page: `write(2)`](https://www.man7.org/linux/man-pages/man2/write.2.html)
- [GNU Make Manual](https://www.gnu.org/software/make/manual/make.html)

### AI Usage

- The AI helped at understanding the algos like quick_sort, chunks_sort and selection_sort...
