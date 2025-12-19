/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_x.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 13:09:51 by tecker            #+#    #+#             */
/*   Updated: 2025/12/19 13:50:12 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

int	ab(unsigned int n, char c)
{
	int		len;
	char	*digits_low;
	char	*digits_up;

	len = 0;
	digits_up = "0123456789ABCDEF";
	digits_low = "0123456789abcdef";
	if (n == 0)
	{
		return (len);
	}
	len += ab(n / 16, c);
	if (c >= 'A' && c <= 'Z')
		len += print_char(digits_up[n % 16]);
	else
		len += print_char(digits_low[n % 16]);
	return (len);
}

int	print_hex(int n, char c)
{
	unsigned int	m;

	if (n == 0)
		return (print_char('0'));
	if (n < 0)
	{
		m = (unsigned int)n;
		return (ab(m, c));
	}
	return (ab(n, c));
}

int	print_hex_upper(int n, char c)
{
	unsigned int	m;

	if (n == 0)
		return (print_char('0'));
	if (n < 0)
	{
		m = (unsigned int)n;
		return (ab(m, c));
	}
	return (ab(n, c));
}
