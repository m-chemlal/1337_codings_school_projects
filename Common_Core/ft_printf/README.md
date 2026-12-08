*This project has been created as part of the 42 curriculum by moucheml.*

# ft_printf

## Description

**ft_printf** is a C programming project from the 42 curriculum at 1337 Coding School. Its goal is to reimplement a subset of the standard C `printf()` function and build a reusable static library named `libftprintf.a`.

The project focuses on variadic functions, format string parsing, pointers, recursion, number base conversion, and static library compilation. Output is written directly to standard output using `write()`, without reproducing the buffering system of the original `printf()`.

### Function prototype

```c
int ft_printf(const char *str, ...);
```

The function accepts a format string followed by a variable number of arguments. Its intended return value is the number of bytes printed on success, or a negative value on an output error (see the current limitations below).

### Supported conversions (mandatory part)

| Specifier | Description | Example argument | Example output |
| --- | --- | --- | --- |
| `%c` | Single character | `'A'` | `A` |
| `%s` | String | `"Hello"` | `Hello` |
| `%p` | Pointer address in hexadecimal | `(void *)&n` | `0x...` |
| `%d` | Signed decimal integer | `-42` | `-42` |
| `%i` | Signed integer in base 10 | `42` | `42` |
| `%u` | Unsigned decimal integer | `42` | `42` |
| `%x` | Lowercase hexadecimal | `255` | `ff` |
| `%X` | Uppercase hexadecimal | `255` | `FF` |
| `%%` | Literal percent sign | No argument | `%` |

## Instructions

### Requirements

- A C compiler (`cc`)
- `make`
- `ar`
- A Unix-like environment supporting `write()`

### Compilation

```bash
make
```

The Makefile compiles the source files with `-Wall -Wextra -Werror` and uses `ar rcs` to create `libftprintf.a` in the project directory.

| Command | Description |
| --- | --- |
| `make` or `make all` | Build the static library. |
| `make clean` | Remove object files. |
| `make fclean` | Remove object files and the library. |
| `make re` | Clean and rebuild the library. |

### Usage example

Create a temporary `main.c` for testing:

```c
#include "ft_printf.h"
#include <stdio.h>

int main(void)
{
    int count;

    count = ft_printf("Name: %s | Number: %d | Hex: %x | %%\n",
            "1337", 42, 255u);
    printf("Return value: %d\n", count);
    return (0);
}
```

Compile and link the test with the library:

```bash
cc -Wall -Wextra -Werror main.c libftprintf.a -o test_printf
./test_printf
```

Expected output when writes succeed:

```text
Name: 1337 | Number: 42 | Hex: ff | %
Return value: 38
```

The test program is for local verification and is not required in the submitted library sources.

## Project Structure

```text
ft_printf/
├── Makefile
├── README.md
├── ft_printf.h
├── ft_printf.c
├── ft_putchar.c
├── ft_putstr.c
├── ft_putnbr.c
├── ft_unsigned_putnbr.c
├── ft_puthex.c
└── ft_putadr.c
```

| Function | Responsibility |
| --- | --- |
| `ft_printf()` | Scan the format string and accumulate the output count. |
| `ft_check()` | Select the helper function for each conversion and retrieve the required argument. |
| `ft_putchar()` | Write a single character to standard output. |
| `ft_putstr()` | Print a string, including the current implementation's `(null)` fallback. |
| `ft_putnbr()` | Print signed integers in base 10. |
| `ft_unsigned_putnbr()` | Print unsigned integers in base 10. |
| `ft_puthex()` | Convert unsigned integers to lowercase or uppercase hexadecimal. |
| `ft_putadr()` | Print the hexadecimal digits of an address, or `(nil)` for zero. The dispatcher adds `0x` for nonzero addresses. |

## Algorithm and Data Structures

### Format string parsing

The main algorithm scans the format string from left to right using an integer index `i`. Ordinary characters are sent directly to `ft_putchar()`. When a percent sign is encountered, the next character is interpreted by the internal dispatcher `ft_check()`, which calls the corresponding printing helper. The return values of the helpers are accumulated in `res`.

```text
ft_printf(str, ...)
        |
        v
Initialize va_list using va_start
        |
        v
Read the next format character <-------------+
        |                                     |
        +-- End of string? --> Yes --> va_end and return count
        |
        No
        |
        +-- Is it '%'?
             |              |
            No             Yes
             |              |
        ft_putchar     ft_check (conversion)
             |              |
             +------+-------+
                    |
              Update count and index --------+
```

A trailing percent sign is handled by breaking out of the loop in the current implementation; malformed format strings are outside the required valid-format cases.

### Variadic arguments

The ellipsis (`...`) allows the function to receive additional arguments. The `<stdarg.h>` interface provides the state and operations used to retrieve them:

| Element | Purpose |
| --- | --- |
| `va_list` | Store the argument traversal state. |
| `va_start()` | Initialize the state using the function's named parameters. |
| `va_arg()` | Retrieve the next argument using its expected type. |
| `va_end()` | Finish processing the argument list. |
 
For valid calls, the format string determines the number and types of arguments to retrieve. `%%` prints a percent sign without consuming an argument.

The standard interface is preferable to directly accessing CPU registers or internal offsets because the representation of `va_list` depends on the platform and calling convention.

### Recursive number conversion

Decimal and hexadecimal helpers use integer division and the remainder operator. For a number `n` and a base `b`, `n / b` gives the remaining higher digits and `n % b` gives the current digit. Recursive calls print the higher digits first, then the remainder. Hexadecimal digits are selected from a constant digit alphabet.

For example, converting `255` to hexadecimal:

```text
255 / 16 = 15, remainder 15
 15 / 16 =  0, remainder 15

Digits in printing order: f f
Result: ff
```

 
## Testing

Compare the output and return values of `ft_printf()` with the standard `printf()` using valid format strings. Useful cases include:

- Plain text, empty strings, and multiple conversions.
- Signed integers: zero, negative values, `INT_MIN`, and `INT_MAX`.
- Unsigned integers: zero and `UINT_MAX`.
- Lowercase and uppercase hexadecimal conversions.
- Valid pointers and null pointers, accounting for platform-specific output.
- Characters including `\0` and literal percent signs.
- Calls with enough arguments to exceed the CPU argument registers.
- Repeated `make` invocations, clean targets, and Norminette checks.
- Output errors, including a failed write after output has already started.

### Current limitations

The current repository contains the mandatory conversion helpers, but a few areas still need review:

- The dispatcher retrieves hexadecimal values using `int` rather than `unsigned int` and retrieves pointer arguments using `unsigned long` rather than `void *`. The expected variadic types should be used for portable, defined behavior.
- Some helpers do not propagate every `write()` failure; an early error path also returns before `va_end()`.
- Passing `va_list` to the dispatcher by value relies on its platform-specific representation. Portability across calling conventions needs review.
- Null pointer and null string formatting can differ between C library implementations; printing a null pointer with `%s` is not required by standard C.
- The Makefile contains an unnecessary trailing semicolon in the object-list definition. Review it and confirm the build on the target environment.

These are review observations, not a claim of official 42 validation or a guarantee that all tests pass.

## Resources

- C variadic arguments: [cppreference — Variadic functions](https://en.cppreference.com/w/c/variadic)
- Formatted output: [printf(3) manual](https://man7.org/linux/man-pages/man3/printf.3.html)
- Output system call: [write(2) manual](https://man7.org/linux/man-pages/man2/write.2.html)
- Build system: [GNU Make manual](https://www.gnu.org/software/make/manual/)
- Static archives: [GNU ar documentation](https://sourceware.org/binutils/docs/binutils/ar.html)
- Low-level argument passing: [System V AMD64 ABI](https://gitlab.com/x86-psABIs/x86-64-ABI)
- Coding rules: [42 Norminette](https://github.com/42School/norminette)
- Project subject: ft_printf, version 12.1, 42 curriculum.

### Use of AI

ChatGPT was used as a learning and review tool to explain variadic functions (`va_list`, `va_start`, `va_arg`, `va_end`, and `va_copy`), CPU registers, stack memory, argument passing .