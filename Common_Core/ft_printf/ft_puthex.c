/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_puthex.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moucheml <moucheml@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 09:20:25 by moucheml          #+#    #+#             */
/*   Updated: 2026/12/08 09:21:35 by moucheml         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_puthex(unsigned int nb, char c)
{
	int		res;
	char	*base;

	res = 0;
	if (c == 'x')
		base = "0123456789abcdef";
	else
		base = "0123456789ABCDEF";
	if (nb >= 16)
	{
		res += ft_puthex(nb / 16, c);
		res += ft_puthex(nb % 16, c);
	}
	else
		res += ft_putchar(base[nb % 16]);
	return (res);
}
