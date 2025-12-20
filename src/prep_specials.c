/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prep_specials.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 13:08:00 by tecker            #+#    #+#             */
/*   Updated: 2025/12/20 13:50:47 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

char *prep_pointer(t_printer *ps, char **prefix)
{
	unsigned long ptr;

	ptr = (unsigned long)va_arg(ps->args, void *);
	ps->flags.is_numeric = true;
	if (!ptr)
	{
		# if defined __linux__
			return (ft_strdup("(nil)"));
		# elif defined __APPLE__
			if (ps->flags.dot && ps->flags.precision == 0)
			{
				*prefix = "0x";
				return (ft_strdup(""));
			}
			return (ft_strdup("0x0"));
		#endif
	}
	*prefix = "0x";
	return (ft_itoa_base(ptr, HEX_LOWER));
}

char *prep_percent(t_printer *ps, char **prefix)
{
	(void)prefix;
	(void)ps;
	return (ft_strdup("%"));
}
