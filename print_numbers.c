#include <unistd.h>
#include "main.h"

/**
 * print_base - prints an unsigned number in any base
 * @n: the number to print
 * @base: the base to use (8, 10 or 16)
 * @digits: the digits of the base, for example "0123456789"
 *
 * Description: the function calls itself to print the left digits
 * first, then prints the last digit.
 * Return: number of characters printed
 */
int print_base(unsigned long n, unsigned int base, char *digits)
{
	int count = 0;

	if (n >= base)
		count = print_base(n / base, base, digits);

	write(1, &digits[n % base], 1);
	return (count + 1);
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
	unsigned int num = n;
	int count = 0;

	if (n < 0)
	{
		write(1, "-", 1);
		count++;
		/* Works even for INT_MIN, because num is unsigned */
		num = -num;
	}

	return (count + print_base(num, 10, "0123456789"));
}

/**
 * print_unsigned - prints an unsigned integer in decimal (%u)
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_unsigned(va_list args)
{
	return (print_base(va_arg(args, unsigned int), 10, "0123456789"));
}

/**
 * print_octal - prints an unsigned integer in octal (%o)
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_octal(va_list args)
{
	return (print_base(va_arg(args, unsigned int), 8, "01234567"));
}
