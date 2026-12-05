/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_striteri.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 17:53:31 by aldel-lu          #+#    #+#             */
/*   Updated: 2025/11/29 17:53:32 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_striteri(char *s, void (*f)(unsigned int, char*))
{
	unsigned int	i;

	i = 0;
	if (s == NULL || f == NULL)
		return ;
	while (s[i] != '\0')
	{
		f(i, &s[i]);
		i++;
	}
}

/*void	ft_tolower(unsigned int c)
{
	if (c > 64 && c < 91)
		c = c + 32;
	//return (c);
}

int	main(void)
{
	char	*str = "AAAAA";

	printf("%s\n", ft_striteri(str, ft_tolower));
	return 0;
}*/
