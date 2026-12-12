/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msoulmi <msoulmi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/15 15:37:05 by msoulmi           #+#    #+#             */
/*   Updated: 2026/11/15 16:43:08 by msoulmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printchar(int c);
int	ft_printchar(int c)
{
	write(1, &c, 1);
	return (1);
}
int	ft_formats(va_list	args, const char	format)
{
	int	i;

	i = 0;
	if (format == 'c')
		i += ft_printchar(va_arg(args, int));
	else if (format == 's')
		i += ft_printstr(va_arg(args, char *));
	else if (format == 'p')
		i += ft_printptr(va_arg(args, void *));
	else if (format == 'd' ||  format == 'i')
		i += ft_printnbr(va_arg(args, int));
	else if (format == 'u')
		i += ft_printuns(va_arg(args, unsigned int));
	else if (format == 'x')
		i += ft_printhex(va_arg(args, unsigned int), "0123456789abcdef");
	else if (format == '%')
		i += ft_printchar('%');
	return (i);
}
int	ft_printf(const char *format, ...)
{
	va_list	args;
	int	i;
	int	count;

	i = 0;
	count = 0;
	va_start(args, format);
	while (format[i])
	{
		if (format[i] == '%')
		{
			count += ft_formats(args, format[i + 1]);
			i++;
		}
		else
			count += ft_printchar(format[i]);
		i++;
	}
	va_end(args);
	return (count);
}
