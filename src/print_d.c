/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_d.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 13:08:00 by tecker            #+#    #+#             */
/*   Updated: 2025/12/19 13:04:15 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

int	print_nbr(int n)
{
	int	len;

	len = 0;
	if (n == -2147483648)
		return (print_str("-2147483648"));
	else
	{
		if (n < 0)
		{
			len += print_char('-');
			n *= -1;
		}
		if (n > 9)
			len += print_nbr(n / 10);
		print_char((n % 10) + '0');
		len++;
	}
	return (len);
}
