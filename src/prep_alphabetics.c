/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prep_alphabetics.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 13:08:00 by tecker            #+#    #+#             */
/*   Updated: 2025/12/19 20:59:23 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

char *prep_char(t_printer *ps, char **prefix)
{
	char *res;
	char c;

	c = va_arg(ps->args, int);
	res = malloc(2);
	if (!res)
		return (NULL);
	res[0] = c;
	res[1] = '\0';
	return (res);
}

char *prep_str(t_printer *ps, char **prefix)
{
	char *raw_str;

	raw_str = va_arg(ps->args, char *);
	if (!raw_str)
		raw_str = "(null)"; //linux
	if (ps->flags.dot && ps->flags.precision < ft_strlen(raw_str))
		return (ft_substr(raw_str, 0, ps->flags.precision));
	return (ft_strdup(raw_str));
}
