/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/18 12:11:00 by tecker            #+#    #+#             */
/*   Updated: 2025/12/20 19:24:17 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf_bonus.h"

void	safe_write(const char *str, int len, t_printer *ps)
{
	int	res;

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

void	init_print_struct(t_printer	*ps)
{
	ps->error = false;
	ps->len = 0;
}

int	ft_printf(const char *a, ...)
{
	t_printer	ps;
	int			i;

	i = 0;
	init_print_struct(&ps);
	va_start(ps.args, a);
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
			continue ;
		}
		else
			safe_write(&a[i], 1, &ps);
		++i;
	}
	return (va_end(ps.args), ps.len);
}
