#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>
#include <stddef.h>

/**
 * struct format - links a conversion character to its print function
 * @letter: the conversion character (for example 'c' or 'd')
 * @print: the function that prints this conversion
 */
typedef struct format
{
	char letter;
	int (*print)(va_list args);
} format_t;

int _printf(const char *format, ...);

/* print_chars.c */
int print_char(va_list args);
int print_string(va_list args);
int print_percent(va_list args);

/* print_numbers.c */
int print_base(unsigned long n, unsigned int base, char *digits);
int print_int(va_list args);
int print_unsigned(va_list args);
int print_octal(va_list args);

/* print_hex.c */
int print_hex(va_list args);
int print_HEX(va_list args);
int print_pointer(va_list args);

#endif /* MAIN_H */
