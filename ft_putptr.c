/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putptr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilcelik <ilcelik@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 17:39:59 by ilcelik           #+#    #+#             */
/*   Updated: 2026/04/26 17:43:44 by ilcelik          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	print_ptr_hex(unsigned long n)
{
	int	len;

	len = 0;
	if (n >= 16)
	{
		len += print_ptr_hex(n / 16);
		len += print_ptr_hex(n % 16);
	}
	else
	{
		len += ft_putchar("0123456789abcdef"[n]);
	}
	return (len);
}

int	ft_putptr(void *ptr)
{
	int				len;
	unsigned long	addr;

	len = 0;
	if (!ptr)
		return (ft_putstr("(nil)"));
	addr = (unsigned long)ptr;
	len += ft_putstr("0x");
	len += print_ptr_hex(addr);
	return (len);
}
