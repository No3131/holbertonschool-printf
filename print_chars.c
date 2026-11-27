#include <unistd.h>
#include "main.h"

/**
 * print_char - affiche un caractere (%c)
 * @args: la liste des arguments
 *
 * Return: nombre de caracteres affiches
 */
int print_char(va_list args)
{
	char c = (char)va_arg(args, int);

	return (write(1, &c, 1));
}

/**
 * print_string - affiche une chaine (%s)
 * @args: la liste des arguments
 *
 * Return: nombre de caracteres affiches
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
 * print_percent - affiche un signe pourcentage (%%)
 * @args: la liste des arguments (non utilisee)
 *
 * Return: 1
 */
int print_percent(va_list args)
{
	(void)args;
	return (write(1, "%", 1));
}
