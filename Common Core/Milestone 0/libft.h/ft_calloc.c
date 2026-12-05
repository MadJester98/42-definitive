/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/05 15:47:22 by aldel-lu          #+#    #+#             */
/*   Updated: 2025/12/05 15:47:23 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*ptr;

	if (size != 0 && nmemb > __SIZE_MAX__ / size)
		return (NULL);
	ptr = malloc(nmemb * size);
	if (!ptr)
		return (NULL);
	ft_bzero(ptr, nmemb * size);
	return (ptr);
}

/*int	main(int argc, char** argv)
{
	int	*ar;
	int	i = 0;
	int c = atoi(argv[1]);

	if (argc == 2)
	{
		ar = (int *)ft_calloc(atoi(argv[1]), sizeof(int));
		while (i < c)
		{
			printf("%d\n", ar[i]);
			i++;
		}
	}
	return 0;
}*/
