#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>
#include <stddef.h>

/**
 * struct spec - associates a specifier with its print function
 * @c: the specifier character (e.g. 'd')
 * @f: pointer to the function that handles this specifier
 */
typedef struct spec
{
	char c;
	int (*f)(va_list);
} spec_t;

int _printf(const char *format, ...);

int print_char(va_list args);
int print_string(va_list args);
int print_percent(va_list args);

int print_unsigned_base(unsigned long n, unsigned int base, int upper);
int print_int(va_list args);
int print_unsigned(va_list args);
int print_octal(va_list args);

int print_hex(va_list args);
int print_HEX(va_list args);

#endif /* MAIN_H */
