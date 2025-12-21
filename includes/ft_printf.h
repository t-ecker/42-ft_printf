/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 16:27:21 by tecker            #+#    #+#             */
/*   Updated: 2025/12/21 09:24:51 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>
# include <stdbool.h>
# include "../libft/libft.h"

# define SPECIFIERS "cspdiuxX%"
# define HEX_LOWER "0123456789abcdef"
# define HEX_UPPER "0123456789ABCDEF"

typedef struct s_printer
{
	va_list	args;
	int		len;
	bool	error;
	bool	is_char;
}	t_printer;

typedef char	*(*t_function_ptr)(t_printer *ps, char **prefix);

char	*prep_nbr(t_printer *ps, char **prefix);
char	*prep_pointer(t_printer *ps, char **prefix);
char	*prep_nbr_unsigned(t_printer *ps, char **prefix);
char	*prep_str(t_printer *ps, char **prefix);
char	*prep_hex(t_printer *ps, char **prefix);
char	*prep_hex_upper(t_printer *ps, char **prefix);
char	*prep_char(t_printer *ps, char **prefix);
char	*prep_percent(t_printer *ps, char **prefix);
int		ft_printf(const char *a, ...);

int		process_var(t_printer *ps, const char c);
void	safe_write(const char *str, int len, t_printer *ps);
void	print_layout(t_printer *ps, char *content, char *prefix);
void	handle_percent_at_end(t_printer *ps);

#endif