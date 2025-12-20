/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prep_alphabetics.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 13:08:00 by tecker            #+#    #+#             */
/*   Updated: 2025/12/20 20:14:13 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"

char	*prep_char(t_printer *ps, char **prefix)
{
	char	*res;
	char	c;

	(void)prefix;
	c = va_arg(ps->args, int);
	res = malloc(sizeof(char) * 2);
	if (!res)
		return (NULL);
	ps->is_char = true;
	res[0] = c;
	res[1] = '\0';
	return (res);
}

char	*prep_str(t_printer *ps, char **prefix)
{
	char	*raw_str;

	(void)prefix;
	raw_str = va_arg(ps->args, char *);
	if (!raw_str)
		raw_str = "(null)";
	return (ft_strdup(raw_str));
}
