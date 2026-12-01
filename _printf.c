#include <unistd.h>
#include "main.h"

/**
 * handle_spec - calls the function associated with a specifier
 * @c: the character following the '%'
 * @args: the list of arguments
 *
 * Return: number of characters printed, or -1 if the specifier is unknown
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
 * _printf - produces output according to a format
 * @format: format string (may contain conversion specifiers)
 *
 * Return: number of characters printed (excluding the null byte),
 * or -1 on error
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
