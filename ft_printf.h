/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msoulmi <msoulmi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/15 15:37:05 by msoulmi           #+#    #+#             */
/*   Updated: 2026/11/17 13:38:09 by msoulmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef LIBFTPRINTF_H
# define LIBFTPRINTF_H

# include "libft/libft.h"
# include <stdarg.h>
# include <unistd.h>

int	ft_printf(const char *format, ...);
int	ft_printstr(const char *str);
int	ft_printhex(unsigned long n, char *base);
int	ft_printnbr(int n);
int	ft_printchar(int c);
int	ft_printptr(void	*ptr);
int	ft_printuns(unsigned int n);
#endif
