/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_c.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 13:06:50 by tecker            #+#    #+#             */
/*   Updated: 2025/12/19 13:47:30 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

int	print_char(char c)
{
	if (check(1, 0) == 1)
		check(write(1, &c, 1), 0);
	return (1);
}

int	print_percent(char c)
{
	print_char('%');
	return (1);
}