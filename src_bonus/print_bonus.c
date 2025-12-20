/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 18:08:13 by tomecker          #+#    #+#             */
/*   Updated: 2025/12/20 19:24:41 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf_bonus.h"

#if defined(__APPLE__)

void	print_invalid_specifier(const char *str, int i, t_printer *ps)
{
	safe_write(str, i + 1, ps);
}
#elif defined(__linux)

void	print_invalid_specifier(const char *str, int i, t_printer *ps)
{
	safe_write("%", 1, ps);
	safe_write(str, i + 1, ps);
}
#endif

void	print_repeated_char(t_printer *ps, char c, int count)
{
	char	buffer[64];

	if (count <= 0)
		return ;
	ft_memset(buffer, c, 64);
	while (count > 64)
	{
		safe_write(buffer, 64, ps);
		count -= 64;
	}
	safe_write(buffer, count, ps);
}

void	print_padding(t_printer *ps, int content_size, char fill)
{
	int	padding_count;

	padding_count = ps->flags.width - content_size;
	print_repeated_char(ps, fill, padding_count);
}

void	print_layout(t_printer *ps, char *content, char *prefix)
{
	int	content_len;
	int	prefix_len;
	int	zeros;

	if (ps->flags.is_char && content[0] == '\0')
		content_len = 1;
	else
		content_len = ft_strlen(content);
	prefix_len = ft_strlen(prefix);
	zeros = 0;
	if (ps->flags.is_numeric && ps->flags.dot
		&& ps->flags.precision > content_len)
		zeros = ps->flags.precision - content_len;
	if (!ps->flags.minus && (!ps->flags.zero
			|| (ps->flags.is_numeric && ps->flags.dot)))
		print_padding(ps, content_len + prefix_len + zeros, ' ');
	safe_write(prefix, prefix_len, ps);
	if (!ps->flags.minus && ps->flags.zero
		&& (!ps->flags.is_numeric || !ps->flags.dot))
		print_padding(ps, content_len + prefix_len, '0');
	print_repeated_char(ps, '0', zeros);
	safe_write(content, content_len, ps);
	if (ps->flags.minus)
		print_padding(ps, content_len + prefix_len + zeros, ' ');
}
