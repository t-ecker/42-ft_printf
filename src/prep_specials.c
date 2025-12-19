/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prep_specials.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 13:08:00 by tecker            #+#    #+#             */
/*   Updated: 2025/12/19 22:48:24 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

char *prep_pointer(t_printer *ps, char **prefix)
{
	unsigned long ptr;

	ptr = (unsigned long)va_arg(ps->args, void *);
	ps->flags.is_numeric = true;
	*prefix = "0x";
	if (!ptr && ps->flags.dot && ps->flags.precision == 0)
		return (ft_strdup(""));
	return (ft_itoa_base(ptr, HEX_LOWER));
}

char *prep_percent(t_printer *ps, char **prefix)
{
	(void)prefix;
	(void)ps;
	return (ft_strdup("%"));
}
