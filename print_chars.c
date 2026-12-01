#include <unistd.h>
#include "main.h"

/**
 * print_char - prints a character (%c)
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_char(va_list args)
{
	char c = (char)va_arg(args, int);

	return (write(1, &c, 1));
}

/**
 * print_string - prints a string (%s)
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_string(va_list args)
{
	char *s = va_arg(args, char *);
	int len = 0;

	if (s == NULL)
		s = "(null)";
	while (s[len] != '\0')
		len++;
	return (write(1, s, len));
}

/**
 * print_percent - prints a percent sign (%%)
 * @args: the list of arguments (unused)
 *
 * Return: 1
 */
int print_percent(va_list args)
{
	(void)args;
	return (write(1, "%", 1));
}
