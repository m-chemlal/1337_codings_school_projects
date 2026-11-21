/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moucheml <moucheml@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 18:25:55 by moucheml          #+#    #+#             */
/*   Updated: 2026/10/31 13:27:32 by moucheml         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	len_dst;
	size_t	len_src;
	size_t	i;
	size_t	d;

	i = 0;
	len_src = ft_strlen(src);
	len_dst = 0;
	while (len_dst < size && dst[len_dst])
		len_dst++;
	if (len_dst == size)
		return (size + len_src);
	d = len_dst;
	while (src[i] && d < size - 1)
	{
		dst[d++] = src[i];
		i++;
	}
	dst[d] = '\0';
	return (len_dst + len_src);
}
