/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tecker <tecker@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 16:27:21 by tecker            #+#    #+#             */
/*   Updated: 2025/12/20 16:35:10 by tecker           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

int get_function_index(char specifier)
{
	char *ptr_to_spec;

	ptr_to_spec = ft_strchr(SPECIFIERS, specifier);
	return (ptr_to_spec - SPECIFIERS);
}

void	print_padding(t_printer *ps, int content_size, char fill)
{
	int padding_needed;
	
	padding_needed = ps->flags.width - content_size;
	while(padding_needed-- > 0)
		safe_write(&fill, 1, ps);
}

void print_layout(t_printer *ps, char *content, char *prefix)
{
	int content_len;
	int prefix_len;
	int zeros;
	int tmp_zeros;

	if (ps->flags.is_char && content[0] == '\0')
		content_len = 1;
	else
		content_len = ft_strlen(content);
	prefix_len = ft_strlen(prefix);
	zeros = 0;
	if (ps->flags.is_numeric && ps->flags.dot && ps->flags.precision > content_len)
		zeros = ps->flags.precision - content_len;
	tmp_zeros = zeros;
	if (!ps->flags.minus && (!ps->flags.zero || (ps->flags.is_numeric && ps->flags.dot)))
		print_padding(ps, content_len + prefix_len + zeros, ' ');
	safe_write(prefix, prefix_len, ps);
	if (!ps->flags.minus && ps->flags.zero && (!ps->flags.is_numeric || !ps->flags.dot))
		print_padding(ps, content_len + prefix_len, '0');
	while(tmp_zeros-- > 0)
		safe_write("0", 1, ps);
	safe_write(content, content_len, ps);
	if (ps->flags.minus)
		print_padding(ps, content_len + prefix_len + zeros, ' ');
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
		else if (str[i] == '0' && !ps->flags.width && !ps->flags.dot)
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
		else
		{
			# if defined(__linux__)
			safe_write("%", 1, &ps);
			# endif
			safe_write(str, i + 1, ps);
			return (i);
		}
	}
	if (str[i] && ft_strchr(SPECIFIERS, str[i]))
		process_specifier(ps, str[i]);
	else
        i--;
	return (i);
}

// ft_printf("%100.1d, %100.1d, %100.1d, 
// 	%100.1d, %100.1d, %100.1d, %100.1d, %100.1d", 0, 5, -1, -10, 
// 	100, -1862, INT_MIN, INT_MAX)

// ft_printf("%100.1i, %100.1i, %100.1i, 
// 	%100.1i, %100.1i, %100.1i, %100.1i, %100.1i", 0, 5, -1, -10, 
// 	100, -1862, INT_MIN, INT_MAX)