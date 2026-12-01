#include <unistd.h>
#include "main.h"

/**
 * print_char - prints a character (%c)
 * @args: the list of arguments
 *
 * Return: 1 (one character printed)
 */
int print_char(va_list args)
{
	char c = va_arg(args, int);

	write(1, &c, 1);
	return (1);
}

/**
 * print_string - prints a string (%s)
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_string(va_list args)
{
	char *str = va_arg(args, char *);
	int len = 0;

	if (str == NULL)
		str = "(null)";

	while (str[len] != '\0')
		len++;

	write(1, str, len);
	return (len);
}

/**
 * print_percent - prints a percent sign (%%)
 * @args: the list of arguments (not used)
 *
 * Return: 1 (one character printed)
 */
int print_percent(va_list args)
{
	(void)args;
	write(1, "%", 1);
	return (1);
}
