#include "main.h"

/**
 * print_hex - prints an unsigned int in lowercase hexadecimal (%x)
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_hex(va_list args)
{
	return (print_unsigned_base(va_arg(args, unsigned int), 16, 0));
}

/**
 * print_HEX - prints an unsigned int in uppercase hexadecimal (%X)
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_HEX(va_list args)
{
	return (print_unsigned_base(va_arg(args, unsigned int), 16, 1));
}
