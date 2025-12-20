/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tecker <tecker@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 16:27:21 by tecker            #+#    #+#             */
/*   Updated: 2025/12/20 21:17:18 by tecker           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"

int	get_function_index(char specifier)
{
	char	*ptr_to_spec;

	ptr_to_spec = ft_strchr(SPECIFIERS, specifier);
	return (ptr_to_spec - SPECIFIERS);
}

void	process_specifier(t_printer *ps, char specifier)
{
	static t_function_ptr	prep_func_array[9] = {prep_char, prep_str, \
			prep_pointer, prep_nbr, prep_nbr, \
			prep_nbr_unsigned, prep_hex, prep_hex_upper, prep_percent};
	int						index;
	char					*content;
	char					*prefix;

	prefix = "";
	index = get_function_index(specifier);
	content = prep_func_array[index](ps, &prefix);
	if (content)
	{
		print_layout(ps, content, prefix);
		free(content);
	}
	else
	{
		ps->error = true;
		ps->len = -1;
	}
}

int	process_var(t_printer *ps, const char c)
{
	ps->is_char = false;
	if (c && ft_strchr(SPECIFIERS, c))
	{
		process_specifier(ps, c);
		return (0);
	}
	ps->error = true;
	ps->len = -1;
	return (-1);
}
