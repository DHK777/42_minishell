/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/05 12:44:46 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/03/06 19:46:09 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*new;
	t_list	*next_n;

	new = ft_lstnew(f(lst->content));
	if (!new)
		return (0);
	while (lst->next)
	{
		lst = lst->next;
		next_n = ft_lstnew(f(lst->content));
		if (!next_n)
		{
			del(next_n);
			ft_lstclear(&new, del);
			return (0);
		}
		ft_lstadd_back(&new, next_n);
	}
	return (new);
}		
