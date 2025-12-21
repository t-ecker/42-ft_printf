/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/18 12:11:00 by tecker            #+#    #+#             */
/*   Updated: 2025/12/21 09:31:16 by tomecker         ###   ########.fr       */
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

void	loop(t_printer *ps, const char *a)
{
	int	i;

	i = 0;
	while (a[i])
	{
		if (ps->error)
			return ;
		if (a[i] == '%' && a[i + 1])
		{
			i++;
			i += process_var(ps, a + i);
		}
		else if (a[i] == '%')
		{
			handle_percent_at_end(ps);
			i++;
			continue ;
		}
		else
			safe_write(&a[i], 1, ps);
		++i;
	}
}

int	ft_printf(const char *a, ...)
{
	t_printer	ps;

	init_print_struct(&ps);
	va_start(ps.args, a);
	if (!a)
		return (-1);
	loop(&ps, a);
	return (va_end(ps.args), ps.len);
}
