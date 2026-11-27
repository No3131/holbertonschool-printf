#include "main.h"

/**
 * print_hex - affiche un unsigned int en hexadecimal minuscule (%x)
 * @args: la liste des arguments
 *
 * Return: nombre de caracteres affiches
 */
int print_hex(va_list args)
{
	return (print_unsigned_base(va_arg(args, unsigned int), 16, 0));
}

/**
 * print_HEX - affiche un unsigned int en hexadecimal majuscule (%X)
 * @args: la liste des arguments
 *
 * Return: nombre de caracteres affiches
 */
int print_HEX(va_list args)
{
	return (print_unsigned_base(va_arg(args, unsigned int), 16, 1));
}
