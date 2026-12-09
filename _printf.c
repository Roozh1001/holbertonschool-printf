#include "main.h"

/**
 * print_spec - handles one conversion specifier
 * @c: the specifier character
 * @args: pointer to the list of arguments
 *
 * Return: number of characters printed
 */
int print_spec(char c, va_list *args)
{
	char *s;
	int n = 0;

	if (c == 'c')
		return (_putchar(va_arg(*args, int)));
	if (c == '%')
		return (_putchar('%'));
	if (c == 'd' || c == 'i')
		return (print_int(va_arg(*args, int)));
	if (c == 's')
	{
		s = va_arg(*args, char *);
		if (s == NULL)
			s = "(null)";
		while (s[n])
		{
			_putchar(s[n]);
			n++;
		}
		return (n);
	}
	/* unknown specifier: print it as is, like printf */
	_putchar('%');
	_putchar(c);
	return (2);
}

/**
 * _printf - produces output according to a format
 * @format: the format string
 *
 * Return: number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i = 0, count = 0;

	if (format == NULL)
		return (-1);
	va_start(args, format);
	while (format[i])
	{
		if (format[i] != '%')
			count += _putchar(format[i]);
		else
		{
			i++;
			if (format[i] == '\0')
			{
				va_end(args);
				return (-1);
			}
			count += print_spec(format[i], &args);
		}
		i++;
	}
	va_end(args);
	return (count);
}
