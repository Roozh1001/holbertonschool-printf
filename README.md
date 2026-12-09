# _printf

A custom implementation of the C standard library `printf` function,
written as a Holberton School project.

## Description

`_printf` produces output according to a format string and writes it
to standard output (stdout). It returns the number of characters printed,
or `-1` on error.

## Prototype

```c
int _printf(const char *format, ...);
```

## Supported conversion specifiers

| Specifier | Description | Example |
|-----------|-------------|---------|
| `%c` | Prints a single character | `_printf("%c", 'A');` -> `A` |
| `%s` | Prints a string (`(null)` if NULL) | `_printf("%s", "Hi");` -> `Hi` |
| `%%` | Prints a percent sign | `_printf("%%");` -> `%` |
| `%d` | Prints a signed decimal integer | `_printf("%d", -45);` -> `-45` |
| `%i` | Prints a signed integer | `_printf("%i", 123);` -> `123` |

## Files

| File | Description |
|------|-------------|
| `main.h` | Header file with prototypes and includes |
| `_printf.c` | Main function `_printf` and helper `print_spec` |
| `_putchar.c` | Writes one character to stdout |
| `print_numbers.c` | Functions that print integers |

## Compilation

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o _printf
```

## Example

```c
#include "main.h"

int main(void)
{
	int len;

	len = _printf("Hello %s, you are %d years old\n", "Sara", 20);
	_printf("Printed %d characters\n", len);
	return (0);
}
```

Output:

```
Hello Sara, you are 20 years old
Printed 33 characters
```

## Return value

- The number of characters printed (excluding the null byte).
- `-1` if `format` is `NULL` or the string ends with a lone `%`.

## Flowchart

(Optional: add a link or image of the flowchart if your project requires one.)

## Authors

- Rooz - [GitHub](https://github.com/Roozh1001)
- Aisha - [GitHub](https://github.com/aishameteb-hub)
