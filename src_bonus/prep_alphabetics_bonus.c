/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prep_alphabetics_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 13:08:00 by tecker            #+#    #+#             */
/*   Updated: 2025/12/20 19:24:30 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf_bonus.h"

char	*prep_char(t_printer *ps, char **prefix)
{
	char	*res;
	char	c;

	(void)prefix;
	c = va_arg(ps->args, int);
	ps->flags.is_char = true;
	res = malloc(sizeof(char) * 2);
	if (!res)
		return (NULL);
	res[0] = c;
	res[1] = '\0';
	return (res);
}

#if defined(__APPLE__)

char	*prep_str(t_printer *ps, char **prefix)
{
	char	*raw_str;

	(void)prefix;
	raw_str = va_arg(ps->args, char *);
	if (!raw_str)
		raw_str = "(null)";
	if (ps->flags.dot && ps->flags.precision < (int)ft_strlen(raw_str))
		return (ft_substr(raw_str, 0, ps->flags.precision));
	return (ft_strdup(raw_str));
}
#elif defined(__linux__)

char	*prep_str(t_printer *ps, char **prefix)
{
	char	*raw_str;

	(void)prefix;
	raw_str = va_arg(ps->args, char *);
	if (!raw_str)
	{
		raw_str = "(null)";
		if (ps->flags.dot && ps->flags.precision < (int)ft_strlen(raw_str))
			return (ft_strdup(""));
	}
	if (ps->flags.dot && ps->flags.precision < (int)ft_strlen(raw_str))
		return (ft_substr(raw_str, 0, ps->flags.precision));
	return (ft_strdup(raw_str));
}
#endif
