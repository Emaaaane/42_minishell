/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_syntax_name.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 17:02:26 by hacharka          #+#    #+#             */
/*   Updated: 2025/09/20 17:12:46 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	first_char_cases(char *str)
{
	if (str[0] == '-' && str[1])
		printf("minishell$: export: -%c: invalid option\n", str[1]);
	else if (str[0] == '!')
	{
		if (str[1] == '=' || !str[1])
			printf("minishell$: export: `%s': not a valid identifier\n", str);
		else
			printf("minishell$: %s: event not found\n", str + 0);
	}
	else
		printf("minishell$: export: `%s': not a valid identifier\n", str);
}

int	valide_key(char *str)
{
	int	i;

	i = 1;
	while (str[i] && str[i] != '=')
	{
		if (str[i] == '+' && str[i + 1] == '=')
			i++;
		else if (str[i] == '!' && str[i + 1] != '=')
		{
			printf("minishell$: %s: event not found\n", str + i);
			return (0);
		}
		else if (!ft_isalnum(str[i]) && str[i] != '_')
		{
			printf("minishell$: export: `%s': not a valid identifier\n", str);
			return (0);
		}
		else
			i++;
	}
	return (1);
}

int	check_syntax_name(char *str)
{
	int	i;

	if (!ft_isalpha(str[0]) && str[0] != '_' && str[0] != '$')
	{
		first_char_cases(str);
		return (1);
	}
	i = 1;
	if (!valide_key(str))
		return (1);
	while (str[i])
	{
		if (str[i] == '!')
		{
			printf("minishell$: %s: event not found\n", str + i);
			return (1);
		}
		i++;
	}
	return (0);
}
