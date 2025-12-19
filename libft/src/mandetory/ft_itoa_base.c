/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa_base.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tomecker <tomecker@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/09 18:32:53 by tecker            #+#    #+#             */
/*   Updated: 2025/12/19 20:40:34 by tomecker         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libft.h"

// returns a string containing the unsigned int n

static int	get_baselen(unsigned long n, int base_size)
{
	int	len;

	len = 0;
	if (n == 0)
		return (1);
	while (n != 0)
	{
		n /= base_size;
		len++;
	}
	return (len);
}

char	*ft_itoa_base(unsigned long n, char *base)
{
	char	*str;
	int		len;
	int		base_size;

	base_size = ft_strlen(base);
	len = get_baselen(n, base_size);
	str = (char *)malloc(sizeof(char) * (len + 1));
	if (!str)
		return (NULL);
	str[len] = '\0';
	if (n == 0)
		str[0] = base[0];
	while (n != 0)
	{
		str[--len] = base[n % base_size];
		n /= base_size;
	}
	return (str);
}
// #include <stdio.h>
// int main(void)
// {
//    int number = 2147483648123;
//     printf("%s\n", ft_utoa(number));
//     return (1);
// }