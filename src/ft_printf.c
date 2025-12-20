/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/18 12:11:00 by tecker            #+#    #+#             */
/*   Updated: 2025/12/20 16:21:15 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

void safe_write(const char *str, int len, t_printer *ps)
{
	int res;

	if (ps->error)
		return ; 
	res = write(1, str, len);
	if (res == -1)
	{
		ps->len = -1;
		ps->error = true;
		return ;
	}
	ps->len += res;
}

int	ft_printf(const char *a, ...)
{
	t_printer ps;
	int i;

	i = 0;
	ps.error = false;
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
			safe_write(&a[i], 1, &ps);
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