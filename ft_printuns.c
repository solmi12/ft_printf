/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printuns.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msoulmi <msoulmi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/15 15:37:05 by msoulmi           #+#    #+#             */
/*   Updated: 2026/11/15 16:46:05 by msoulmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printuns(unsigned int n)
{
	int		count;
	unsigned long nbr;

	nbr = n;
	count = 0;
	if (nbr > 9)
	{
		count += ft_printuns((nbr / 10));
	}
	count += ft_printchar((nbr % 10) + '0');
	return (count);
}
