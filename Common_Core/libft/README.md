*This project has been created as part of the 42 curriculum by m-chemlal.*

# Libft

## Description

**Libft** is a C programming project from the 42 curriculum. Its goal is to build a reusable static library by reimplementing common C standard-library functions and writing additional utilities for strings, memory, file descriptors, and linked lists.

The project develops an understanding of pointers, memory management, allocation, string processing, and the compilation and linking process. The resulting `libft.a` archive can be linked into future C projects.

## Library Overview

The library is organized into three groups. The function names below describe the intended interface; check the source files for your repository's implemented set.

### Part 1 — Libc functions

| Function | Purpose |
| --- | --- |
| `ft_isalpha` | Check whether a character is alphabetic. |
| `ft_isdigit` | Check whether a character is a digit. |
| `ft_isalnum` | Check whether a character is alphanumeric. |
| `ft_isascii` | Check whether a value is an ASCII character. |
| `ft_isprint` | Check whether a character is printable. |
| `ft_strlen` | Find the length of a string. |
| `ft_memset` | Fill a memory region with a byte value. |
| `ft_bzero` | Fill a memory region with zero bytes. |
| `ft_memcpy` | Copy bytes between non-overlapping memory regions. |
| `ft_memmove` | Copy bytes safely when memory regions overlap. |
| `ft_strlcpy` | Copy a string into a size-limited destination. |
| `ft_strlcat` | Append a string to a size-limited destination. |
| `ft_toupper` | Convert a lowercase letter to uppercase. |
| `ft_tolower` | Convert an uppercase letter to lowercase. |
| `ft_strchr` | Find the first occurrence of a character in a string. |
| `ft_strrchr` | Find the last occurrence of a character in a string. |
| `ft_strncmp` | Compare two strings up to a specified limit. |
| `ft_memchr` | Locate a byte within a memory region. |
| `ft_memcmp` | Compare two memory regions. |
| `ft_strnstr` | Find a substring within a length-limited search. |
| `ft_atoi` | Convert a string to an integer. |
| `ft_calloc` | Allocate and zero-initialize memory. |
| `ft_strdup` | Duplicate a string into allocated memory. |

### Part 2 — Additional functions

| Function | Purpose |
| --- | --- |
| `ft_substr` | Allocate a substring. |
| `ft_strjoin` | Allocate a concatenation of two strings. |
| `ft_strtrim` | Remove specified characters from both ends of a string. |
| `ft_split` | Split a string into an allocated, NULL-terminated array. |
| `ft_itoa` | Convert an integer to an allocated string. |
| `ft_strmapi` | Create a new string by transforming each character. |
| `ft_striteri` | Apply a function to each character in place. |
| `ft_putchar_fd` | Write a character to a file descriptor. |
| `ft_putstr_fd` | Write a string to a file descriptor. |
| `ft_putendl_fd` | Write a string followed by a newline. |
| `ft_putnbr_fd` | Write an integer to a file descriptor. |

### Bonus — Linked-list functions

The bonus uses a singly linked list declared in `libft.h`:

```c
typedef struct s_list
{
    void            *content;
    struct s_list   *next;
}   t_list;
```

Each node stores a generic content pointer and a pointer to the next node. The last node's `next` pointer is `NULL`.

| Function | Purpose |
| --- | --- |
| `ft_lstnew` | Allocate a new node. |
| `ft_lstadd_front` | Add a node to the start of a list. |
| `ft_lstsize` | Count nodes in a list. |
| `ft_lstlast` | Return the last node. |
| `ft_lstadd_back` | Add a node to the end of a list. |
| `ft_lstdelone` | Delete one node, using a content-deletion callback. |
| `ft_lstclear` | Delete all nodes in a list. |
| `ft_lstiter` | Apply a callback to each node's content. |
| `ft_lstmap` | Create a new list by mapping a callback over each node. |

## Instructions

### Requirements

- A C compiler such as `cc` or `gcc`
- `make`
- A Unix-like environment (for example, Linux)

### Compilation

From the repository root, run:

```sh
make
```

This builds the static library `libft.a`. If the Makefile supports the standard bonus target, build the linked-list functions with:

```sh
make bonus
```

Other common Makefile targets are:

```sh
make clean    # Remove object files
make fclean   # Remove object files and libft.a
make re       # Rebuild from scratch
```

### Using Libft in another C program

Include `libft.h` in your source file:

```c
#include "libft.h"
#include <stdio.h>

int main(void)
{
    char *text = "Hello, Libft!";
    printf("Length: %zu\n", ft_strlen(text));
    return (0);
}
```

If you save the example as `main.c` in the project directory, compile it after building the library:

```sh
cc -Wall -Wextra -Werror main.c -L. -lft -o example
./example
```

Expected output:

```text
Length: 13
```

### Style and memory checks

If Norminette is installed:

```sh
norminette .
```

On Linux, Valgrind can help check a compiled test executable:

```sh
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./example
```

Allocations made by library functions, such as `ft_strdup`, `ft_split`, `ft_itoa`, and `ft_lstnew`, must be released appropriately by the caller when no longer needed.

## Technical Choices

- **Language:** C
- **Build output:** `libft.a` static archive
- **Public interface:** `libft.h`
- **Memory allocation:** Dynamic memory is explicitly managed with `malloc` and `free`.
- **I/O:** File-descriptor output utilities use the `write` system-call interface.
- **Bonus data structure:** Singly linked lists holding `void *` content pointers.

## Resources

### References

- [42 School](https://42.fr/en/homepage/) — Context about the 42 curriculum.
- [C language reference — cppreference](https://en.cppreference.com/w/c) — C types, language rules, and standard-library behavior.
- [Linux manual pages](https://man7.org/linux/man-pages/) — Documentation for `malloc`, `calloc`, `free`, `write`, and related functions.
- [GNU Make manual](https://www.gnu.org/software/make/manual/) — How Makefiles, targets, and dependencies work.
- [Valgrind documentation](https://valgrind.org/docs/manual/manual.html) — Memory error detection and debugging.
- [42 Norminette repository](https://github.com/42School/norminette) — Code-style checker used in 42 projects.

### AI Usage

ChatGPT was used as a **learning and debugging assistant** for this project. Specifically, it helped to:

- Explain pointers, dereferencing, stack and heap memory, and dynamic allocation.
- Clarify edge cases, including zero-sized `calloc` requests and integer overflow checks.
- Investigate a Valgrind warning in `ft_itoa` involving uninitialized memory.
- Discuss memory cleanup and allocation-failure handling in `ft_lstmap`.
- Explain file descriptors and singly linked-list operations.
- Structure and draft this README file.

The project code should be reviewed, tested, and understood by its author. AI suggestions do not replace independent verification against the project subject and the 42 Norm.

## Notes

This README describes the full Libft function set, including the bonus functions. Availability of the bonus code in a particular build depends on the contents of the repository and its Makefile.# gf
