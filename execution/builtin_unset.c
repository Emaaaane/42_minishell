/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_unset.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 15:49:01 by imel-haj          #+#    #+#             */
/*   Updated: 2025/10/13 11:36:14 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_valid_identifier(char *str)
{
	int	i;

	if (!str || (!ft_isalpha(str[0]) && str[0] != '_'))
	{
		if (str[0] == '-' && str[1])
			printf("minishell$: export: -%c: invalid option\n", str[1]);
		else
			printf("minishell$: unset: `%s': not a valid identifier\n", str);
		exit_s(1);
		return (0);
	}
	i = 1;
	while (str[i])
	{
		if (str[i] == '!')
			return (printf("minishell$: %s: event not found\n", str + i),
				exit_s(1), 0);
		else if (!ft_isalnum(str[i]) && str[i] != '_')
			return (printf("minishell$: unset: `%s': not a valid identifier\n",
					str), exit_s(1), 0);
		i++;
	}
	return (1);
}

static void	delete_env_node(t_env **env, const char *key)
{
	t_env	*prev;
	t_env	*current;

	prev = NULL;
	current = *env;
	while (current)
	{
		if (ft_strcmp(current->key, key) == 0)
		{
			if (prev)
				prev->next = current->next;
			else
				*env = current->next;
			free(current->key);
			free(current->value);
			free(current);
			return ;
		}
		prev = current;
		current = current->next;
	}
}

int	builtin_unset(t_env **env_list, t_cmnd *cmd)
{
	int	i;

	i = 1;
	while (cmd->args[i])
	{
		if (is_valid_identifier(cmd->args[i]))
			delete_env_node(env_list, cmd->args[i]);
		i++;
	}
	return (0);
}
