*This project has been created as part of the 42 curriculum by ilcelik.*

---

## Description

`ft_printf` is a re-implementation of the standard C library function `printf()`. The project's goal is to understand how variadic functions work in C and to build a reliable, extensible formatted output function from scratch.

The function handles the following conversion specifiers:

| Specifier | Output |
|-----------|--------|
| `%c` | Single character |
| `%s` | String (prints `(null)` for NULL) |
| `%p` | Pointer address in hexadecimal (`0x...`, prints `(nil)` for NULL) |
| `%d` / `%i` | Signed decimal integer |
| `%u` | Unsigned decimal integer |
| `%x` | Unsigned hexadecimal integer (lowercase) |
| `%X` | Unsigned hexadecimal integer (uppercase) |
| `%%` | Literal percent sign |

Like the original `printf`, `ft_printf` returns the total number of characters written to the standard output, or `-1` if the format string is NULL.

---

## Instructions

### Compilation

Clone the repository and compile using the provided Makefile:

```bash
git clone <repository_url>
cd ft_printf
make
```

This will produce `libftprintf.a`, a static library you can link against your own projects.

### Linking with your project

```bash
gcc -Wall -Wextra -Werror your_file.c -L. -lftprintf -o your_program
```

### Makefile rules

| Rule | Description |
|------|-------------|
| `make` / `make all` | Compiles the library |
| `make clean` | Removes object files |
| `make fclean` | Removes object files and the library |
| `make re` | Runs `fclean` then `all` |

### Usage example

```c
#include "ft_printf.h"

int main(void)
{
    int len;

    len = ft_printf("Hello, %s! The answer is %d.\n", "world", 42);
    ft_printf("Characters written: %d\n", len);
    return (0);
}
```

---

## Algorithm & Data Structure

### Overall approach

`ft_printf` uses a **single-pass linear scan** over the format string. It iterates character by character and branches on `%`:

- If the current character is not `%`, it is written directly to stdout via `ft_putchar` and the character counter is incremented.
- If the current character is `%`, the next character is read to identify the conversion specifier and dispatched to the appropriate helper function through `format_control`.

No intermediate buffer is used; every character is written directly to file descriptor `1` using the `write` syscall. This keeps memory usage minimal — no heap allocations are made anywhere in the project.

### Variadic arguments

Variadic arguments are accessed via the `<stdarg.h>` macros:
- `va_start(args, format)` — initializes the argument list starting after `format`
- `va_arg(args, type)` — retrieves the next argument cast to `type`
- `va_end(args)` — cleans up the argument list

Each specifier in `format_control` calls `va_arg` with the correct type (e.g., `int` for `%d`, `unsigned int` for `%u`, `void *` for `%p`).

### Recursive digit printing

Number-to-string conversion uses **tail recursion** instead of a buffer. For a number like `1234`:

1. `ft_putnbr(1234)` → calls `ft_putnbr(123)` then prints `4`
2. `ft_putnbr(123)` → calls `ft_putnbr(12)` then prints `3`
3. ...and so on until the base case (single digit)

This naturally produces digits in the correct left-to-right order without needing to reverse a string.

### INT_MIN handling

`INT_MIN` (-2147483648) is a special case because its absolute value (2147483648) overflows a 32-bit signed integer. `ft_putnbr` stores the argument in a `long` before negating it, so the absolute value is computed safely as a `long` and then divided recursively — the intermediate values always fit back into `int` range.

### Hexadecimal printing

`ft_puthex` works like the numeric printers but divides by 16 and indexes into a character string (`"0123456789abcdef"` or `"0123456789ABCDEF"`). The same function handles both `%x` and `%X` by receiving the digit string as a parameter.

### Pointer printing

`ft_putptr` casts the pointer to `unsigned long` to safely handle both 32-bit and 64-bit addresses, prepends `0x`, then delegates the hex conversion to a local recursive helper `print_ptr_hex`.

---

## Resources

### Documentation & References

- [C Standard — printf specification (cppreference)](https://en.cppreference.com/w/c/io/fprintf)
- [Variadic functions in C (GNU libc manual)](https://www.gnu.org/software/libc/manual/html_node/Variadic-Functions.html)
- [stdarg.h — va_list macros (cppreference)](https://en.cppreference.com/w/c/variadic)
- [write(2) man page](https://man7.org/linux/man-pages/man2/write.2.html)

### AI usage

AI was used during this project for the following purposes:

- **Code review**: Identifying a missing function declaration (`ft_putptr`) in the header file that would have caused a compilation error under `-Werror`.
- **Test case generation**: Producing a comprehensive test suite covering edge cases such as `INT_MIN`, `UINT_MAX`, NULL strings, and NULL pointers, and verifying that return values match those of the original `printf`.

All logic, implementation decisions, and the code itself were written by the student. AI was not used to generate any source code.
