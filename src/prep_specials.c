/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prep_specials.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 13:08:00 by tecker            #+#    #+#             */
/*   Updated: 2025/12/21 12:18:03 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"

#if defined(__APPLE__)

void	handle_percent_at_end(t_printer *ps)
{
	(void)ps;
}
#elif defined(__linux)

void	handle_percent_at_end(t_printer *ps)
{
	ps->error = true;
	ps->len = -1;
}
#endif

#if defined(__APPLE__)

char	*prep_pointer(t_printer *ps, char **prefix)
{
	unsigned long	ptr;

	ptr = (unsigned long)va_arg(ps->args, void *);
	if (!ptr)
	{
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
