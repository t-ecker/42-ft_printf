/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_p.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 13:10:49 by tecker            #+#    #+#             */
/*   Updated: 2025/12/19 13:04:06 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

static int	print_pointerhex(unsigned long n)
{
	int		len;
	char	*digits_low;

	len = 0;
	digits_low = "0123456789abcdef";
	if (n == 0)
	{
		len += print_str("0x");
		return (len);
	}
	len += print_pointerhex(n / 16);
	len += print_char(digits_low[n % 16]);
	return (len);
}

int	print_pointer(void *ptr)
{
	unsigned long	n;

	n = (unsigned long)ptr;
	if (n == 0)
		return (print_str("0x0"));
	return (print_pointerhex(n));
}
