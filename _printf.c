#include <unistd.h>
#include "main.h"

/**
 * handle_spec - appelle la fonction associee a un specificateur
 * @c: le caractere qui suit le '%'
 * @args: la liste des arguments
 *
 * Return: nombre de caracteres affiches, ou -1 si specificateur inconnu
 */
static int handle_spec(char c, va_list args)
{
	spec_t specs[] = {
		{'c', print_char}, {'s', print_string}, {'%', print_percent},
		{'d', print_int}, {'i', print_int}, {'u', print_unsigned},
		{'o', print_octal}, {'x', print_hex}, {'X', print_HEX},
		{'\0', NULL}
	};
	int i;

	for (i = 0; specs[i].c != '\0'; i++)
	{
		if (specs[i].c == c)
			return (specs[i].f(args));
	}
	return (-1);
}

/**
 * _printf - produit une sortie selon un format
 * @format: chaine de format (peut contenir des specificateurs)
 *
 * Return: nombre de caracteres affiches (sans le '\0' final),
 * ou -1 en cas d'erreur
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, ret, count = 0;

	if (format == NULL)
		return (-1);

	va_start(args, format);
	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] != '%')
		{
			count += write(1, &format[i], 1);
			continue;
		}
		if (format[i + 1] == '\0')
		{
			va_end(args);
			return (-1);
		}
		i++;
		ret = handle_spec(format[i], args);
		if (ret == -1)
			count += write(1, &format[i - 1], 2);
		else
			count += ret;
	}
	va_end(args);
	return (count);
}
