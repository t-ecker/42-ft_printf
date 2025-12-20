/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prep_numerics_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 13:08:00 by tecker            #+#    #+#             */
/*   Updated: 2025/12/20 19:24:33 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf_bonus.h"

char	*prep_nbr(t_printer *ps, char **prefix)
{
	int	num;

	num = va_arg(ps->args, int);
	ps->flags.is_numeric = true;
	if (num == -2147483648)
	{
		*prefix = "-";
		return (ft_strdup("2147483648"));
	}
	if (num < 0)
	{
		*prefix = "-";
		num = -num;
	}
	else if (ps->flags.plus)
		*prefix = "+";
	else if (ps->flags.space)
		*prefix = " ";
	if (num == 0 && ps->flags.dot && ps->flags.precision == 0)
		return (ft_strdup(""));
	return (ft_itoa(num));
}

char	*prep_nbr_unsigned(t_printer *ps, char **prefix)
{
	unsigned int	num;

	(void)prefix;
	num = va_arg(ps->args, unsigned int);
	ps->flags.is_numeric = true;
	if (num == 0 && ps->flags.dot && ps->flags.precision == 0)
		return (ft_strdup(""));
	return (ft_utoa(num));
}

char	*prep_hex(t_printer *ps, char **prefix)
{
	unsigned int	num;

	num = va_arg(ps->args, unsigned int);
	ps->flags.is_numeric = true;
	if (ps->flags.hash && num != 0)
		*prefix = "0x";
	if (num == 0 && ps->flags.dot && ps->flags.precision == 0)
		return (ft_strdup(""));
	return (ft_itoa_base(num, HEX_LOWER));
}

char	*prep_hex_upper(t_printer *ps, char **prefix)
{
	unsigned int	num;

	num = va_arg(ps->args, unsigned int);
	ps->flags.is_numeric = true;
	if (ps->flags.hash && num != 0)
		*prefix = "0X";
	if (num == 0 && ps->flags.dot && ps->flags.precision == 0)
		return (ft_strdup(""));
	return (ft_itoa_base(num, HEX_UPPER));
}
