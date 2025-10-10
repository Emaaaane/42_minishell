/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_syntax_name.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 17:02:26 by hacharka          #+#    #+#             */
/*   Updated: 2025/10/07 16:13:24 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	first_char_cases(char *str)
{
	if (str[0] == '-' && str[1])
		printf("minishell$: export: -%c: invalid option\n", str[1]);
	else
		printf("minishell$: export: `%s': not a valid identifier\n", str);
}

int	check_syntax_name(char *str)
{
	int	i;

	if (!ft_isalpha(str[0]) && str[0] != '_' && str[0] != '$')
	{
		first_char_cases(str);
		exit_s(1);
		return (1);
	}
	i = 1;
	while (str[i])
	{
		if (str[i] == '+' && str[i + 1] == '=')
			i++;
		else if (str[i] == '=')
			break ;
		else if (!ft_isalnum(str[i]) && str[i] != '_')
		{
			printf("minishell$: export: `%s': not a valid identifier\n", str);
			exit_s(1);
			return (1);
		}
		else
			i++;
	}
	return (0);
}
