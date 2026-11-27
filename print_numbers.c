#include <unistd.h>
#include "main.h"

/**
 * print_unsigned_base - affiche un nombre non signe dans une base donnee
 * @n: le nombre a afficher
 * @base: la base (8, 10 ou 16)
 * @upper: 1 pour des lettres majuscules en hexadecimal, 0 sinon
 *
 * Return: nombre de caracteres affiches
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
 * print_int - affiche un entier signe (%d et %i)
 * @args: la liste des arguments
 *
 * Return: nombre de caracteres affiches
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
 * print_unsigned - affiche un unsigned int en decimal (%u)
 * @args: la liste des arguments
 *
 * Return: nombre de caracteres affiches
 */
int print_unsigned(va_list args)
{
	return (print_unsigned_base(va_arg(args, unsigned int), 10, 0));
}

/**
 * print_octal - affiche un unsigned int en octal (%o)
 * @args: la liste des arguments
 *
 * Return: nombre de caracteres affiches
 */
int print_octal(va_list args)
{
	return (print_unsigned_base(va_arg(args, unsigned int), 8, 0));
}
