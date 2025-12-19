/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/18 12:11:00 by tecker            #+#    #+#             */
/*   Updated: 2025/12/19 21:57:32 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

int	ft_printf(const char *a, ...)
{
	t_printer ps;
	int i;

	i = -1;
	va_start(ps.args, a);
	ps.len = 0;
	if (!a)
		return (-1);
	while (a[++i])
	{
		if (a[i] == '%' && a[i + 1])
			i += process_var(&ps, a + i + 1) + 1;
		else
			ps.len += write(1, &a[i], 1);
	}
	va_end(ps.args);
	return (ps.len);
}

// #include <stdio.h>
// int main(void)
// {
// 	printf("\n	%i\n", ft_printf("%%c"));
// 	printf("\n	%i\n", printf("%%c"));
// 	return (0);
// }
