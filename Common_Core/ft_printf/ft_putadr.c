/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putadr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moucheml <moucheml@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 09:20:06 by moucheml          #+#    #+#             */
/*   Updated: 2026/12/08 09:21:27 by moucheml         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putadr(unsigned long nb)
{
	unsigned long	n;
	int				res;
	char			*base;

	n = nb;
	if (nb == 0)
	{
		ft_putstr("(nil)");
		return (5);
	}
	res = 0;
	base = "0123456789abcdef";
	if (n >= 16)
	{
		res += ft_putadr(n / 16);
		res += ft_putchar(base[n % 16]);
	}
	else
		res += ft_putchar(base[n]);
	return (res);
}
