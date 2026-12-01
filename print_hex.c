#include <unistd.h>
#include "main.h"

/**
 * print_hex - prints an unsigned integer in lowercase hexadecimal (%x)
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_hex(va_list args)
{
	return (print_base(va_arg(args, unsigned int), 16, "0123456789abcdef"));
}

/**
 * print_HEX - prints an unsigned integer in uppercase hexadecimal (%X)
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_HEX(va_list args)
{
	return (print_base(va_arg(args, unsigned int), 16, "0123456789ABCDEF"));
}

/**
 * print_pointer - prints a memory address in hexadecimal (%p)
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_pointer(va_list args)
{
	void *ptr = va_arg(args, void *);

	if (ptr == NULL)
	{
		write(1, "(nil)", 5);
		return (5);
	}

	write(1, "0x", 2);
	return (2 + print_base((unsigned long)ptr, 16, "0123456789abcdef"));
}
