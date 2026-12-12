*This project has been created as part of the 42 curriculum by msoulmi.*

# ft_printf

# Description

This project introduces variadic functions through the implementation of ft_printf, a small C library that reproduces the mandatory part of the standard C printf() function. It allows us to print characters, strings, signed and unsigned integers, and pointer addresses.

The main objective is to create a function capable of handling a variable number of arguments using variadic functions while reproducing the basic behavior of the original printf(). The supported conversions include characters, strings, signed and unsigned decimal numbers, hexadecimal numbers (base 16), and pointer addresses.

The compiled static library is named libftprintf.a. Its main function is:

```c
int ft_printf(const char *format, ...);
```

It returns the total number of bytes printed, or -1 if a printing error occurs in this implementation.

### including formats flag

| Format | Meaning | Example |
| --- | --- | --- |
| `%c` | Character | `c` |
| `%s` | String | `msoulmi` |
| `%p` | Pointer address in hexadecimal | `0x7fdd...` |
| `%d`, `%i` | Signed decimal integer | `-10` |
| `%u` | Unsigned decimal integer | `10` |
| `%x` | Lowercase hexadecimal | `4c` |
| `%X` | Uppercase hexadecimal | `4C` |
| `%%` | Percent sign | `%` |

## Library Structure and Files

Our static library (`libftprintf.a`) built from five C files. `ft_printf()` is our printing function that rely to the following mentioned functions for doing the task, which are used for chekcing the flag of which format, selecting the right conversion, printing characters, strings, signed and unsigned numbers or pointers. The following table details each function.

| File | Purpose |
| --- | --- |
| `ft_condition.c` | based on 2 functions, the `check function` to Read the format string and select the suitable function for printing, and counts printed bytes. however, the `ft_printf function`  handles `%`, prints normal characters and deals each next character. |
| `ft_char.c` | Prints one byte with `write()`; returns `1` or `-1`. |
| `ft_string.c` | Prints each character in a string; prints `(null)` for a NULL string. |
| `ft_base.c` | based on 3 functions, `ft_base`, `ft_show` and `ft_unsigned` which deals with negative numbers or signed numbers, Uses recursion to print both signed & unsigned numbers in base 10 or 16, and to handle unsigned numbers respectively. |
| `ft_pointer.c` | Prints a pointer adresse as `0x` at the beginning and added hexadecimal digits; in case our pointer points to no object, it prints `(nil)`. |
| `ft_printf.h` | Function declarations and the needed standard headers. |
| `Makefile` | Compiles source files and creates `libftprintf.a` with `ar rcs`. |

## Algorithm explanation

### `ft_printf` process

For example:

```c
ft_printf("Name: %s, age: %d\n", "msoulmi", 28);
```

The function processes the format string from left to right:

- It reads each character of the format string.
- Regular characters are printed directly using ft_char().
- When %s is encountered, the next argument is retrieved as a string and passed to ft_string().
- When %d is found, the next argument is retrieved as an integer and passed to the appropriate number-printing function.
- Each helper function returns the number of bytes printed, which is added to the total count.
- Finally, `ft_printf()` returns the total number of bytes written.

Output: `Name: msoulmi, age: 28` followed by a newline.

### Variadic functions

A **variadic function** is a function that can accept a variable number of arguments. In our case, the ... in `ft_printf(const char *format, ...)` allows us to pass additional arguments after the format string.

To access these arguments, C provides the following macros:

`va_list` declares a variable that keeps track of the additional arguments.
`va_start(args, format)` initializes the argument list and prepares it for reading.
`va_arg(args, type)` retrieves the next argument using its expected data type.
`va_end(args)` finishes the argument-reading process.
One important detail is that `%c` retrieves an `int` rather than a char, because character arguments are automatically **promoted** to int when passed through variadic functions.

The %% conversion is different from the others because it simply prints the % character without retrieving an additional argument.

### conversion and recursion

`ft_base.c` files inlcludes three functions, the `ft_show` uses **division (`/`) and remainder (`%`)** to print numbers in base 10 or 16. It first calls itself with `nbr / base_num`, then prints the digit at `nbr % base_num`. This prints digits from left to right.

For example, decimal `60` in hexadecimal:

- `60 / 16 = 3`
- `60 % 16 = 12` → hexadecimal digit `c`
- Result: `3c`

The digit string `"0123456789abcdef"` produces lowercase hexadecimal; `"0123456789ABCDEF"` produces uppercase.

For negative `%d` and `%i` numbers, `ft_base()` prints `-` and converts the remaining number to decimal. It uses `long long` before negating, so `INT_MIN` does not overflow.

### Pointers, output, and errors

`%p` reads a `void *`. The code converts it to `uintptr_t` so its address can be printed in hexadecimal.

`write(1, &c, 1)` writes one byte to standard output (`1`). An invisible NUL character (`'\0'`) still counts as one byte. If `write()` fails, the helper returns `-1`, and this error is passed back to `ft_printf()`.

For `%s`, an empty string `""` prints nothing, while a NULL string prints `(null)` in this implementation. A NULL pointer prints `(nil)`.

###  Technical choice

in this project we are not using the function `malloc` or an output buffer; characters are displayed directly, as required by the project.
our logic is based on a while loop to find the format flag, a call to a specific function to print the required input, recursion for number conversion, and `va_list` to read extra arguments. 

## Instructions and compilation tests

### Compile the library

Run in the folder containing the `Makefile`:

```bash
make
```

This creates `libftprintf.a` using `cc -Wall -Wextra -Werror` and `ar rcs`.

| Command | Action |
| --- | --- |
| `make` | Build the library. |
| `make clean` | Delete `.o` files. |
| `make fclean` | Delete `.o` files and the library. |
| `make re` | Clean and rebuild everything. |

The Makefile avoids rebuilding unchanged files unnecessarily.

### test with your own main.c

Create a `main.c` file **one folder above** the project:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Younes %s school: %d\n", "42", 42);
    return (0);
}
```

From inside the `ft_printf` folder:

```bash
make
cc -Wall -Wextra -Werror -I. ../main.c libftprintf.a -o ../show
../show
```

Expected output: `msoulmi 42 school: 42`. The `-I.` option helps the compiler find `ft_printf.h`.

## Resources

- **[C reference: variadic arguments](https://en.cppreference.com/w/c/variadic)** — more information about functions that accept extra arguments.
- **[GNU Make Manual](https://www.gnu.org/software/make/manual/) — Reference for Makefile syntax, dependencies, variables, and compilation rules.
- **[Internet](Stack Overflow community) — learn from the community published issues in C programming and broaden horizons in several topics 

### Use of AI

AI was used as a learning resource to dive deeply into topics when caused confusion throughout  variadic function, besides this it was used for Readme file brainstorming ideas.
