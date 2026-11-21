/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstsize.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moucheml <moucheml@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 18:25:09 by moucheml          #+#    #+#             */
/*   Updated: 2026/10/31 13:26:55 by moucheml         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_lstsize(t_list *lst)
{
	int	len_lst;

	if (!lst)
		return (0);
	len_lst = 0;
	while (lst)
	{
		lst = lst -> next;
		len_lst++;
	}
	return (len_lst);
}
