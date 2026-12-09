#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>
#include <unistd.h>

int _putchar(char c);
int _printf(const char *format, ...);
int print_spec(char c, va_list *args);
int print_int(int n);
int print_digits(unsigned int n);

#endif /* MAIN_H */
