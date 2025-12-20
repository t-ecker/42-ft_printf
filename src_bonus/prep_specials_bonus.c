/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prep_specials_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 13:08:00 by tecker            #+#    #+#             */
/*   Updated: 2025/12/20 19:24:37 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf_bonus.h"

#if defined(__APPLE__)

char	*prep_pointer(t_printer *ps, char **prefix)
{
	unsigned long	ptr;

	ptr = (unsigned long)va_arg(ps->args, void *);
	ps->flags.is_numeric = true;
	if (!ptr)
	{
		if (ps->flags.dot && ps->flags.precision == 0)
		{
			*prefix = "0x";
			return (ft_strdup(""));
		}
		return (ft_strdup("0x0"));
	}
	*prefix = "0x";
	return (ft_itoa_base(ptr, HEX_LOWER));
}
#elif defined(__linux__)

char	*prep_pointer(t_printer *ps, char **prefix)
{
	unsigned long	ptr;

	ptr = (unsigned long)va_arg(ps->args, void *);
	ps->flags.is_numeric = true;
	if (!ptr)
		return (ft_strdup("(nil)"));
	*prefix = "0x";
	return (ft_itoa_base(ptr, HEX_LOWER));
}
#endif

char	*prep_percent(t_printer *ps, char **prefix)
{
	(void)prefix;
	(void)ps;
	return (ft_strdup("%"));
}
