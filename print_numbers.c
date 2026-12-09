#include "main.h"

/**
 * print_digits - prints an unsigned number digit by digit
 * @n: the number to print
 *
 * Return: number of characters printed
 */
int print_digits(unsigned int n)
{
	int count = 0;

	if (n / 10)
		count += print_digits(n / 10);
	count += _putchar((n % 10) + '0');
	return (count);
}

/**
 * print_int - prints a signed integer
 * @n: the integer to print
 *
 * Return: number of characters printed
 */
int print_int(int n)
{
	unsigned int num;
	int count = 0;

	if (n < 0)
	{
		count += _putchar('-');
		num = -(unsigned int)n;
	}
	else
		num = n;
	count += print_digits(num);
	return (count);
}
