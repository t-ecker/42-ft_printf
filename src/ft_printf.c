/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/18 12:11:00 by tecker            #+#    #+#             */
/*   Updated: 2025/12/20 13:33:01 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

int	ft_printf(const char *a, ...)
{
	t_printer ps;
	int i;

	i = 0;
	va_start(ps.args, a);
	ps.len = 0;
	if (!a)
		return (-1);
	while (a[i])
	{
		if (a[i] == '%' && a[i + 1])
		{
			i++;
			i += process_var(&ps, a + i);
		}
		else if (a[i] == '%')
		{
			i++;
			continue;
		}
		else
			ps.len += write(1, &a[i], 1);
		++i;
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



// 	printf("sdf%y\n");
// linux: sdf%y
// mac sdfy

// 	printf("asd%");
// %gets skipped