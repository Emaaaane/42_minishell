/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 17:19:51 by imel-haj          #+#    #+#             */
/*   Updated: 2025/10/06 18:53:06 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static bool	is_n_flag(char *s)
{
	int	j;

	if (!s || s[0] != '-' || s[1] != 'n')
		return (false);
	j = 2;
	while (s[j] == 'n')
		j++;
	return (s[j] == '\0');
}

int	builtin_echo(char **arg)
{
	int		i;
	bool	new_line;

	i = 1;
	new_line = true;
	while (arg[i] && is_n_flag(arg[i]))
	{
		new_line = false;
		i++;
	}
	while (arg[i])
	{
		write(1, arg[i], ft_strlen(arg[i]));
		if (arg[i + 1])
			write(1, " ", 1);
		i++;
	}
	if (new_line)
		write(1, "\n", 1);
	return (0);
}
