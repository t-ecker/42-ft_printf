/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 16:27:21 by tecker            #+#    #+#             */
/*   Updated: 2025/12/19 13:29:26 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>
# include <stdbool.h>
# include "libft/libft.h"

# define SPECIFIERS "cspdiuxX%"
# define HEX_LOWER "0123456789abcdef"
# define HEX_UPPER "0123456789ABCDEF"

typedef struct s_flags
{
	bool	hash;
	bool	zero;
	bool	minus;
	bool	space;
	bool	plus;
	bool	dot;
	int	precision;
	int	width;
} t_flags;

typedef struct s_printer
{
	va_list args;
	int len;
	t_flags flags;
} t_printer;

int	print_nbr(int n);
int	print_pointer(void *ptr);
int	print_nbr_unsigned(unsigned int n);
int	print_str(char *c);
int	print_hex(int n, char c);
int	ft_printf(const char *a, ...);
int	print_char(char c);

int	check(int i, int b);


#endif