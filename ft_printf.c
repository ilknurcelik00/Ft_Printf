/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilcelik <ilcelik@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 17:39:10 by ilcelik           #+#    #+#             */
/*   Updated: 2026/04/26 17:39:10 by ilcelik          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	format_control(char letter, va_list args)
{
	int	print_len;

	print_len = 0;
	if (letter == 'c')
		print_len += ft_putchar(va_arg(args, int));
	else if (letter == 's')
		print_len += ft_putstr(va_arg(args, char *));
	else if (letter == 'p')
		print_len += ft_putptr(va_arg(args, void *));
	else if (letter == 'd' || letter == 'i')
		print_len += ft_putnbr(va_arg(args, int));
	else if (letter == 'u')
		print_len += ft_putunsgnbr(va_arg(args, unsigned int));
	else if (letter == 'x')
		print_len += ft_puthex(va_arg(args, unsigned int), "0123456789abcdef");
	else if (letter == 'X')
		print_len += ft_puthex(va_arg(args, unsigned int), "0123456789ABCDEF");
	else if (letter == '%')
		print_len += ft_putchar('%');
	return (print_len);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		i;
	int		total_len;

	if (!format)
		return (-1);
	va_start(args, format);
	i = 0;
	total_len = 0;
	while (format[i])
	{
		if (format[i] == '%')
		{
			i++;
			if (format[i] == '\0')
				break ;
			total_len += format_control(format[i], args);
		}
		else
			total_len += ft_putchar(format[i]);
		i++;
	}
	va_end(args);
	return (total_len);
}
