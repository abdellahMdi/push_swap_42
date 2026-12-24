*This project has been created as part of the 42 curriculum by mtraichl.*

# get_next_line

## Description

**get_next_line** is a project from the 42 curriculum written in C. Its objective is to develop a function that reads and returns a line from a file descriptor, one line at a time.

Unlike functions that read an entire file at once, `get_next_line` allows a program to read content progressively. Each function call returns the next available line while preserving the remaining unread content for subsequent calls.

This project introduces important concepts related to file descriptors, static variables, dynamic memory allocation, buffer management, and low-level file operations.

### Project Objectives

- Understand how file descriptors work.
- Learn how to use the `read()` system call.
- Understand static variables and their lifetime.
- Manage dynamically allocated memory.
- Work with buffers and string manipulation.
- Handle multiple file descriptors independently.
- Prevent memory leaks and invalid memory access.

## Project Structure

The repository contains two separate implementations:

| Files | Description |
|---|---|
| `get_next_line.c` | Mandatory implementation. |
| `get_next_line.h` | Mandatory header. |
| `get_next_line_utils.c` | Mandatory utility functions. |
| `get_next_line_bonus.c` | Bonus implementation. |
| `get_next_line_bonus.h` | Bonus header, including `FD_MAX`. |
| `get_next_line_utils_bonus.c` | Bonus utility functions. |

## Instructions

### Requirements

- C compiler (cc or gcc).
- Unix-based operating system.

### Mandatory Compilation

Compile the mandatory implementation with your own test file:

    cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
    get_next_line.c \
    get_next_line_utils.c \
    main.c -o gnl

### Bonus Compilation

Compile the bonus implementation separately:

    cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
    get_next_line_bonus.c \
    get_next_line_utils_bonus.c \
    main.c -o gnl

**Important:** The mandatory and bonus implementations must not be compiled together because they both define `get_next_line()`.

### Configuration

The project uses two configuration macros:

| Macro | Default value | Description |
|---|---:|---|
| `BUFFER_SIZE` | 42 | Number of bytes requested by each `read()` operation. |
| `FD_MAX` | 1024 | Maximum supported file descriptor index in the bonus implementation. |

You can change `BUFFER_SIZE` during compilation.

Example:

    cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 ...

For the bonus implementation, you can also configure `FD_MAX`:

    cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 -D FD_MAX=2048 ...

The bonus header validates that `FD_MAX` is between 1 and 1048576.

### Execution

Run your compiled test program:

    ./gnl

The function can read from files, standard input, or other valid file descriptors.

## Function Prototype

    char *get_next_line(int fd);

### Parameters

- `fd`: The file descriptor from which the function reads.

### Return Value

- A dynamically allocated string containing the next line, including `\n` when a newline is found.
- The final line is returned even if it does not end with a newline.
- `NULL` is returned when there is no more content to read or when an error occurs.

The returned string must be freed by the caller.

## Implementation

### General Reading Process

The implementation uses a buffer to read data progressively from a file descriptor.

The general process is:

1. **Read:** Use `read()` to retrieve data from the file descriptor.
2. **Store:** Append newly read data to the previously stored content.
3. **Check:** Search for a newline character (`\n`) in the accumulated content.
4. **Extract:** When a newline is found, extract the line to return.
5. **Preserve:** Keep the remaining unread content for the next function call.
6. **Repeat:** Continue reading until a newline is found or the end of the file is reached.

### Static Variable

The mandatory implementation uses a static pointer to preserve unread content between function calls.

Unlike an ordinary local variable, a static variable retains its value after the function returns.

This allows the function to continue reading from the correct position during the next call without losing previously read data.

### Buffer Management

The buffer size is controlled by `BUFFER_SIZE`.

A larger buffer can reduce the number of calls to `read()`, while a smaller buffer requires more reading operations.

The implementation must work correctly with different buffer sizes, including:

- `BUFFER_SIZE = 1`
- `BUFFER_SIZE = 42`
- Large buffer sizes.

## Bonus Part

The bonus implementation extends the mandatory version by supporting multiple file descriptors simultaneously.

The main challenge is maintaining independent reading states so that reading from one file descriptor does not interfere with another.

### Multiple File Descriptor Management

Instead of using a single static pointer, the bonus implementation uses a static array of pointers:

    static char *stash[FD_MAX];

Each position in the array represents the stored unread content associated with a file descriptor.

For example:

- `stash[3]` stores unread content for file descriptor 3.
- `stash[4]` stores unread content for file descriptor 4.
- `stash[5]` stores unread content for file descriptor 5.

Each file descriptor maintains its own stash, allowing the program to switch between different files without mixing their contents.

### FD_MAX Configuration

The `FD_MAX` macro defines the maximum supported file descriptor index.

Its default value is `1024`.

The header validates the configuration at preprocessing time:

- Minimum value: `1`.
- Maximum value: `1048576`.

The function validates the file descriptor before accessing the array.

The accepted range is:

    0 <= fd < FD_MAX

This provides configurable storage capacity for managing multiple file descriptors.

### Bonus Reading Process

For each function call, the implementation follows these steps:

1. **Validation:** Check the file descriptor, `BUFFER_SIZE`, and configured `FD_MAX` limit.
2. **Initialization:** Initialize the corresponding stash if it does not already exist.
3. **Reading:** Read additional data and append it to the corresponding stash.
4. **Extraction:** Extract the next line from the stored content.
5. **Cleanup:** Remove the extracted line while preserving the remaining unread content.
6. **Return:** Return the extracted line to the caller.

### Technical Choice: Static Array

Using a static array provides direct access to the stored content associated with each file descriptor.

Advantages:

- Direct access using the file descriptor as an index.
- Independent reading states.
- No need to search through a linked list to find the corresponding file descriptor.
- Simple management of multiple active reading streams.

Trade-offs:

- The array has a fixed capacity determined by `FD_MAX`.
- Memory is reserved for the pointer array even when some file descriptors are not used.
- Each file descriptor must be within the configured range.

## Testing

The implementation should be tested with different situations and input conditions.

### Mandatory Tests

- Empty files.
- Files containing one line.
- Files containing multiple lines.
- Lines with newline characters.
- Final lines without newline characters.
- Very long lines.
- Different `BUFFER_SIZE` values.
- Standard input.
- Invalid file descriptors.
- End-of-file conditions.

### Bonus Tests

- Reading from multiple files simultaneously.
- Alternating between different file descriptors.
- Reading repeatedly from the same file descriptor.
- Different file sizes and line lengths.
- File descriptors at the configured limits.
- Different `FD_MAX` configurations.

### Memory Management

Memory management is an important part of this project.

Tools such as Valgrind can help detect:

- Memory leaks.
- Invalid memory accesses.
- Invalid reads and writes.
- Memory that is not properly released.

## Resources

### Documentation

- [42 Network](https://42.fr/)
- [Linux read() Manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [Linux open() Manual](https://man7.org/linux/man-pages/man2/open.2.html)
- [Linux close() Manual](https://man7.org/linux/man-pages/man2/close.2.html)
- [C Programming Reference](https://en.cppreference.com/w/c.html)
- [GNU C Library Documentation](https://www.gnu.org/software/libc/manual/)

### AI Usage

AI tools were used as learning and development assistants throughout this project.

Their usage included:

- Understanding file descriptors and the `read()` system call.
- Learning how static variables preserve information between function calls.
- Understanding buffer management and dynamic memory allocation.
- Exploring different approaches to extracting and preserving lines.
- Understanding how to support multiple file descriptors.
- Identifying possible edge cases and debugging problems.
- Improving the understanding of memory management and testing techniques.

AI was used as a support tool for learning, research, and problem-solving. The implementation, technical decisions, testing, and final validation remain the responsibility of the author.

## Author

**mtraichl**

42 Student
