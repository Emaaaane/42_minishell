/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 15:53:41 by hacharka          #+#    #+#             */
/*   Updated: 2025/06/28 19:34:07 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	if(!s)
		return 0;
	while (s[len] != '\0')
		len++;
	return (len);
}

int	ft_len(char **args)
{
	int len;

	len = 0;
	while (args[len])
	{
		len++;
	}
	return (len);
}