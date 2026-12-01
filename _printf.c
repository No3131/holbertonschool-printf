#include <unistd.h>
#include "main.h"

/**
 * print_conversion - finds and calls the function for a conversion
 * @letter: the character that comes after '%'
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_conversion(char letter, va_list args)
{
	format_t formats[] = {
		{'c', print_char},
		{'s', print_string},
		{'%', print_percent},
		{'d', print_int},
		{'i', print_int},
		{'u', print_unsigned},
		{'o', print_octal},
		{'x', print_hex},
		{'X', print_HEX},
		{'p', print_pointer},
		{'\0', NULL}
	};
	int i = 0;

	while (formats[i].letter != '\0')
	{
		if (formats[i].letter == letter)
			return (formats[i].print(args));
		i++;
	}

	/* Unknown conversion: print it as it is, for example "%r" */
	write(1, "%", 1);
	write(1, &letter, 1);
	return (2);
}

/**
 * _printf - prints output according to a format
 * @format: the string to print, may contain conversions
 *
 * Return: number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i = 0;
	int count = 0;

	if (format == NULL)
		return (-1);

	va_start(args, format);

	while (format[i] != '\0')
	{
		if (format[i] != '%')
		{
			/* Normal character: print it */
			write(1, &format[i], 1);
			count++;
		}
		else
		{
			/* A '%' alone at the end of the string is an error */
			if (format[i + 1] == '\0')
			{
				va_end(args);
				return (-1);
			}
			i++;
			count += print_conversion(format[i], args);
		}
		i++;
	}

	va_end(args);
	return (count);
}
