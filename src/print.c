/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 18:08:13 by tomecker          #+#    #+#             */
/*   Updated: 2025/12/20 20:16:06 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"

void	print_layout(t_printer *ps, char *content, char *prefix)
{
	int	content_len;
	int	prefix_len;

	content_len = ft_strlen(content);
	if (ps->is_char && content[0] == '\0')
		content_len++;
	prefix_len = ft_strlen(prefix);
	safe_write(prefix, prefix_len, ps);
	safe_write(content, content_len, ps);
}
