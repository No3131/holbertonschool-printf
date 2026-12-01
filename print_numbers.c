#include <unistd.h>
#include "main.h"

/**
 * print_unsigned_base - prints an unsigned number in a given base
 * @n: the number to print
 * @base: the base (8, 10 or 16)
 * @upper: 1 for uppercase hexadecimal letters, 0 otherwise
 *
 * Return: number of characters printed
 */
int print_unsigned_base(unsigned long n, unsigned int base, int upper)
{
	char *digits = upper ? "0123456789ABCDEF" : "0123456789abcdef";
	int count = 0;

	if (n >= base)
		count += print_unsigned_base(n / base, base, upper);
	count += write(1, &digits[n % base], 1);
	return (count);
}

/**
 * print_int - prints a signed integer (%d and %i)
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_int(va_list args)
{
	int n = va_arg(args, int);
	unsigned long m;
	int count = 0;

	if (n < 0)
	{
		count += write(1, "-", 1);
		m = -(long)n;
	}
	else
		m = n;
	return (count + print_unsigned_base(m, 10, 0));
}

/**
 * print_unsigned - prints an unsigned int in decimal (%u)
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_unsigned(va_list args)
{
	return (print_unsigned_base(va_arg(args, unsigned int), 10, 0));
}

/**
 * print_octal - prints an unsigned int in octal (%o)
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_octal(va_list args)
{
	return (print_unsigned_base(va_arg(args, unsigned int), 8, 0));
}
