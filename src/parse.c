/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 16:27:21 by tecker            #+#    #+#             */
/*   Updated: 2025/12/19 18:11:06 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

int get_function_index(char specifier)
{
	char *ptr_to_spec;

	ptr_to_spec = ft_strchr(SPECIFIERS, specifier);
	return (ptr_to_spec - SPECIFIERS);
}

void apply_layout(t_printer *ps, char *content, char *prefix)
{
	
}

void	process_specifier(t_printer *ps, char specifier)
{
	static t_function_ptr prep_func_array[9] = {prep_char, prep_str, prep_pointer, prep_nbr, prep_nbr, prep_nbr_unsigned, prep_hex, prep_hex_upper, prep_percent};
	int index;
	char *content;
	char *prefix;
	
	prefix = "";
	index = get_function_index(specifier);
	content = prep_func_array[index](ps, &prefix);
	apply_layout(ps, content, prefix);
	free(content);
}	

int process_var(t_printer *ps, const char *str)
{
	int i;

	i = -1;
	ft_memset(&ps->flags, 0, sizeof(t_flags));
	ps->flags.precision = -1;
	while (str[++i] && !ft_strchr(SPECIFIERS, str[i]))
	{
		if (str[i] == '-')
			ps->flags.minus = true;
		else if (str[i] == '0')
			ps->flags.zero = true;
		else if (str[i] == '.')
		{
			ps->flags.dot = true;
			ps->flags.precision = 0;
		}
		else if (str[i] == '#')
			ps->flags.hash = true;
		else if (str[i] == ' ')
			ps->flags.space = true;
		else if (str[i] == '+')
			ps->flags.plus = true;
		else if (ft_isdigit(str[i]))
		{
			if (ps->flags.dot)
				ps->flags.precision = ps->flags.precision * 10 + (str[i] - '0');
			else
				ps->flags.width = ps->flags.width * 10 + (str[i] - '0');
		}
	}
	if (ft_strchr(SPECIFIERS, str[i]))
		process_specifier(ps, str[i]);
	return (i);
}
