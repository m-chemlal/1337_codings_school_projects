#include "ft_printf.h"

int	ft_unsigned_putnbr(unsigned int nb)
{
	int	res;

	res = 0;
	if (nb > 9)
	{
		res += ft_unsigned_putnbr(nb / 10);
		res += ft_unsigned_putnbr(nb % 10);
	}
	else
		res += ft_putchar(nb + '0');
	return (res);
}
