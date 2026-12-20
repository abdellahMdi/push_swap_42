*This project has been created as part of the 42 curriculum by abdemahm.*
 
# get_next_line
 
> Read a file descriptor one line at a time.
 
## Description
 
`get_next_line` is a C function with the following prototype:
 
```c
char *get_next_line(int fd);
```
 
Each call returns the next line of the file descriptor `fd`, **including the terminating `\n`** when there is one. When there is nothing left to read, or when an error occurs, it returns `NULL`.
 
**Goal of the project.** `read()` hands data back in fixed-size chunks (`BUFFER_SIZE` bytes) that have nothing to do with where lines begin and end. A chunk can stop in the middle of a line, or it can contain several lines at once. The function therefore has to remember what it has read but not yet returned, between two calls. The project is a practical introduction to:
 
- file descriptors and the `read()` system call,
- `static` variables and state that survives between function calls,
- dynamic memory management (`malloc` / `free`) with no leaks, even on error paths,
- writing small, norm-compliant helper functions without `libft`.
 
**Overview.**
 
- Works on regular files, `stdin`, pipes and any other readable descriptor.
- `BUFFER_SIZE` is chosen at compile time with `-D BUFFER_SIZE=n`. The code works for any `n > 0`.
- The last line of a file is returned even when it has no trailing `\n`.
- Only `read`, `malloc` and `free` are used. `libft`, `lseek` and only one global variable is used.
- **Bonus:** several file descriptors can be read in an interleaved way, each with its own independent state.
 
## Instructions
 
### Requirements
 
- A C compiler (`cc` or `clang`) on a POSIX system.
- `valgrind` (optional) for leak checking.
 
### Compilation
 
The project has no `main`. You provide your own `main.c` to test it (see the example below).
 
**Mandatory part**
 
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
   get_next_line.c get_next_line_utils.c main.c -o gnl
```
 
**Bonus part (multiple file descriptors)**
 
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
   get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```
 
Notes:
 
- If `-D BUFFER_SIZE=n` is omitted, the headers default to `42`.
- In the bonus, the number of file descriptors that can be handled at once is `FD_MAX` (default `1024`). It can be overridden with `-D FD_MAX=n`. The header refuses values above `1048576` at compile time. A descriptor greater than or equal to `FD_MAX` makes the function return `NULL`.
 
### Usage example
 
A minimal `main.c` that reads a file (or `stdin` when no argument is given) and prints it line by line:
 
```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"
 
int	main(int argc, char **argv)
{
	int		fd;
	char	*line;
 
	fd = 0;
	if (argc > 1)
		fd = open(argv[1], O_RDONLY);
	if (fd < 0)
	{
		perror("open");
		return (1);
	}
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	if (fd > 0)
		close(fd);
	return (0);
}
```
 
The caller owns every returned line and must `free` it.
 
### Running and checking
 
```bash
./gnl text.txt                       # read a file
printf 'a\nb\nc' | ./gnl             # read from a pipe (no trailing newline)
valgrind --leak-check=full --show-leak-kinds=all ./gnl text.txt
```
 
A handy self-check is to compare the program's output with the original file. They must be byte-identical for text files. This is done for several buffer sizes below:
 
```bash
for n in 1 2 5 42 9999 10000000; do
  cc -Wall -Wextra -Werror -D BUFFER_SIZE=$n \
     get_next_line.c get_next_line_utils.c main.c -o gnl \
  && ./gnl text.txt | diff - text.txt && echo "BUFFER_SIZE=$n OK"
done
```
 
### Project structure
 
| File | Content |
|---|---|
| `get_next_line.c` | `get_next_line`, `ft_read_write`, `fill_line`, `free_vars` |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_strjoin`, `ft_strdup`, `ft_substr` |
| `get_next_line.h` | prototypes, includes, default `BUFFER_SIZE` |
| `get_next_line_bonus.c` | same algorithm, with one stash per file descriptor |
| `get_next_line_utils_bonus.c` | helpers for the bonus |
| `get_next_line_bonus.h` | prototypes, default `BUFFER_SIZE` and `FD_MAX` |
 
The code is written to follow the 42 Norm (at most 25 lines per function, at most 5 functions per file, 80 columns).
 
## Algorithm
 
### The problem
 
Three facts shape the design:
 
1. `read(fd, buf, n)` returns *up to* `n` bytes. It does not stop at the end of a line.
2. Bytes that have been read cannot be "pushed back". On a pipe or on `stdin` there is no way to rewind, and `lseek` is forbidden anyway.
3. A call can read *more* than one line, and the next call must then return the surplus without reading again.
 
So the function needs memory that lives between calls: a **stash**.
 
### Core idea: a persistent stash
 
A `static` pointer holds every byte already read from the descriptor but not yet returned to the caller. It is `NULL` when nothing is pending. A call to `get_next_line` is built around one rule:
 
> Keep reading chunks and appending them to the stash until the stash contains a `\n` or the file ends. Then cut one line off the front of the stash and keep the rest for next time.
 
### What one call does
 
1. **Validate** the arguments. `fd < 0` or `BUFFER_SIZE <= 0` returns `NULL` (the bonus also rejects `fd >= FD_MAX`).
2. **Loop:**
   1. If the stash already contains a `\n`, a full line is available. Stop reading. This is why calls that follow a multi-line chunk do not touch the disk at all.
   2. Otherwise allocate a buffer of `BUFFER_SIZE + 1` bytes and call `read`.
   3. If `read` returns a negative value, free everything for this descriptor and return `NULL`.
   4. Terminate the buffer with `'\0'` and append it to the stash (`ft_read_write`). A new string is built with `ft_strjoin` and the old one is freed. The buffer is freed right after.
   5. If `read` returned `0`, the file is over, and the loop ends.
3. **Extract** the line (`fill_line`), which receives the byte count of the last `read` (`0` means EOF):
   - **A `\n` is in the stash:** the line is everything up to and including the first `\n` (`ft_substr`). The remainder (`ft_substr` again) becomes the new stash, and the old stash is freed.
   - **EOF and no `\n` left:** what remains in the stash is the last line, which has no trailing newline. It is returned as is, and the stash is reset to `NULL`. If the stash is empty or `NULL`, there is no line, so the result is `NULL`.
4. Return the line. From this point the caller owns it.
 
### Why it terminates and why repeated calls are safe
 
- Every loop iteration either returns or calls `read`, and every `read` ends in one of three ways: data (progress), `0` (the loop ends) or a negative value (the function returns).
- After the last line, the stash is `NULL`. A call at that point reads `0` again, builds an empty stash, notices it is empty, frees it and returns `NULL`. Calling the function again and again after EOF always gives `NULL`, without hanging and without growing memory.
- An empty file goes through the same path and gives `NULL` on the first call.
 
### Worked example
 
File content `hello\nworld` (no trailing newline), with `BUFFER_SIZE = 4`:
 
| Call | `read` returns | Stash after reading | Result | Stash left |
|---|---|---|---|---|
| 1 | `hell` then `o\nwo` | `hello\nwo` (contains `\n`) | `hello\n` | `wo` |
| 2 | `rld` then `0` (EOF) | `world` (no `\n`) | `world` | `NULL` |
| 3 | `0` (EOF) | empty | `NULL` | `NULL` |
 
### Why this design
 
| Alternative | Why it was not chosen |
|---|---|
| Read one byte per `read` call | Simple and correct, but one system call per byte, and it makes `BUFFER_SIZE` pointless. |
| `lseek` back to just after the newline | Does not work on pipes or `stdin`, and is forbidden by the subject. |
| A global variable for the leftover | Forbidden by the subject. A `static` variable has the same lifetime, but its scope is private to the function. |
| Read the whole file first, then split | Unbounded memory, blocks on `stdin` until EOF, and ignores `BUFFER_SIZE`. |
| Linked list of chunks | Avoids re-copying the stash, but needs much more code, which clashes with the Norm limits (25 lines per function, 5 functions per file). |
| **A single string stash (chosen)** | Easy to reason about, easy to test, a short and readable implementation, and the stash is always exactly "what has not been returned yet". |
 
### Helper functions
 
| Function | Role |
|---|---|
| `ft_strlen(s, c)` | Length of `s` up to the first `c` or the end. With `c = 0` it is a normal `strlen`. With `c = '\n'` it gives the length of the first line. One function serves both uses. Returns `0` for `NULL`. |
| `ft_strchr(s, c)` | Looks for a character. Returns `NULL` for a `NULL` string, so the first call (empty stash) needs no special case. |
| `ft_strjoin(s1, s2)` | Builds the new stash from the old stash and the freshly read buffer. |
| `ft_substr(s, start, len)` | Cuts the line and the remainder out of the stash. It clamps `len` and returns `""` when `start` is past the end. |
| `ft_strdup(s)` | Built on `ft_substr`, which keeps the utils file within five functions (no extra `ft_strlcpy`). |
| `ft_read_write(stash, buffer)` | Appends a buffer to the stash and frees the old stash. Returns `NULL` if the allocation fails. |
| `fill_line(&stash, n)` | Extracts one line and updates the stash. `n == 0` selects the EOF behaviour. |
| `free_vars(&stash, &buffer)` | Single cleanup point for error paths. Frees the stash and the buffer and returns `NULL`. |
 
### Memory ownership and error handling
 
- Returned lines belong to the caller. The stash belongs to `get_next_line`.
- The stash is freed and set to `NULL` at EOF and on every failure (`malloc` failure, `read` error), so a failed call can never leak memory or leave stale data to contaminate the next call.
- The read buffer is freed after every append, and by `free_vars` when the loop is left early.
- `NULL` means both "end of file" and "error". The prototype leaves no other channel.
- On an error, the data still buffered for that descriptor is discarded. This is a deliberate choice: no output is better than output with missing pieces.
 
### Bonus: several file descriptors
 
The single `static char *stash` becomes `static char *stash[FD_MAX]`, indexed by the descriptor. Each descriptor has its own pending data, so calls such as `gnl(3)`, `gnl(4)`, `gnl(3)`, `gnl(5)` do not interfere. The algorithm is otherwise unchanged. A fixed array of pointers is cheap (about 8 KB for 1024 entries on a 64-bit system) and needs no extra bookkeeping. A linked list keyed by `fd` would remove the upper limit but would add a lot of code for little benefit.
 
### Complexity and known limitations
 
Let `B` be `BUFFER_SIZE`, `L` the length of a line and `S` the size of the stash.
 
- A line of length `L` needs about `L / B` reads. Every append copies the whole stash, so a very long line with a very small `B` costs roughly `O(L² / B)` copying (for instance a multi-megabyte line with `BUFFER_SIZE=1`). With a reasonable `B` this is not noticeable.
- Each call scans the stash for `\n` and copies the remainder, so it costs `O(S)` per call. With a huge `BUFFER_SIZE` and a file of many short lines, the stash is large and this is repeated for every line.
- A buffer is allocated and freed on every loop iteration. Allocating it once per call would be slightly faster.
- The implementation is string-based, so a `'\0'` byte inside the input truncates the data. It is designed for text files.
- `BUFFER_SIZE + 1` is computed as an `int`, so a `BUFFER_SIZE` close to `INT_MAX` would overflow.
 
These are conscious trade-offs in favour of a simple, readable implementation that fits the Norm.
 
## Testing
 
Edge cases the implementation is designed to handle, and which are worth testing yourself:
 
- empty file, a file containing only `\n`, and several consecutive blank lines,
- a file with and without a trailing newline,
- lines whose length is `BUFFER_SIZE - 1`, `BUFFER_SIZE` and `BUFFER_SIZE + 1`, and a `\n` landing exactly on a chunk boundary,
- `BUFFER_SIZE` of `1`, `2`, `42`, `9999` and `10000000`,
- one very long line (several MB),
- repeated calls after EOF (always `NULL`),
- invalid descriptors: `-1`, a closed descriptor, a directory, a write-only descriptor,
- `stdin` (including `Ctrl-D` in the middle of a line),
- bonus: two or three descriptors read alternately, and a descriptor at or above `FD_MAX`,
- a leak check with `valgrind` and/or `-fsanitize=address`.
 
Optional community testers: [gnlTester](https://github.com/Tripouille/gnlTester) and [francinette](https://github.com/xicodomingues/francinette).
 
## Resources
 
### References
 
- [`read(2)` – Linux manual page](https://man7.org/linux/man-pages/man2/read.2.html)
- [`malloc(3)` / `free(3)` – Linux manual page](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [Storage-class specifiers and `static` storage duration – cppreference](https://en.cppreference.com/w/c/language/storage_duration)
- [File descriptor – Wikipedia](https://en.wikipedia.org/wiki/File_descriptor)
- [Data buffer – Wikipedia](https://en.wikipedia.org/wiki/Data_buffer)
- [Beej's Guide to C Programming](https://beej.us/guide/bgc/)
- [Valgrind User Manual](https://valgrind.org/docs/manual/manual.html)
- [AddressSanitizer – Google Sanitizers wiki](https://github.com/google/sanitizers/wiki/AddressSanitizer)
- [norminette – the 42 Norm checker](https://github.com/42School/norminette)
 
### Use of AI
 
AI was used as a reviewer and explainer, not to write the project's functions:
 
- **Code review of successive versions of my code.** It helped me find bugs: an infinite loop at EOF, a read buffer leaking on every iteration, error paths that left a stale stash, unchecked allocations, and functions going over the Norm's 25-line limit. For each point, I made the fixes myself.
- **Edge cases and tests.** It helped me build the list of edge cases and the test checklist above (EOF handling, buffer boundaries, invalid descriptors, leak checks).
- **Concepts.** It explained points such as `static` storage, why a `NULL` stash must be harmless to `ft_strchr`, and the performance costs of repeated copying.
- **This README.** It drafted the structure and wording of this file from my source code. I checked the content against my code.
 
All code that was submitted was written, understood and tested by me. I can explain any part of it.
 