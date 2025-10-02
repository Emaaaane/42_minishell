/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_unset.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+
	+:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+
	+#+        */
/*                                                +#+#+#+#+#+
	+#+           */
/*   Created: 2025/06/29 18:42:17 by imel-haj          #+#    #+#             */
/*   Updated: 2025/06/30 21:20:53 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"


int	is_valid_identifier(char *str)
{
	int i;
	if (!str || (!ft_isalpha(str[0]) && str[0] != '_'))
	{
		if (str[0] == '-' && str[1])
			printf("minishell$: export: -%c: invalid option\n", str[1]);
		else
			printf("minishell$: unset: `%s': not a valid identifier\n", str);
		return (0);
	}
	i = 1;
	while (str[i])
	{
		if (str[i] == '!')
		{
			printf("minishell$: %s: event not found\n", str + i);
			return (0);
		}
		else if (!ft_isalnum(str[i]) && str[i] != '_')
		{
			printf("minishell$: unset: `%s': not a valid identifier\n", str);
			return (0);
		}
		i++;
	}
	return (1);
}

static void	delete_env_node(t_env **env_list, char *key)
{
	t_env *cur = *env_list;
	t_env *prev = NULL;
	t_env *to_delete;

	while (cur)
	{
		if (ft_strcmp(cur->key, key) == 0)
		{
			to_delete = cur;
			if (!prev)
				*env_list = cur->next;
			else
				prev->next = cur->next;

			free(to_delete->key);
			free(to_delete->value);
			free(to_delete);
			return ;
		}
		prev = cur;
		cur = cur->next;
	}
}

void	builtin_unset(t_env **env_list, t_cmnd *cmd)
{
	int i = 1;

	while (cmd->args[i])
	{
		if (!is_valid_identifier(cmd->args[i]))
		{
			i++;
			continue ;
		}
		else if (is_valid_identifier(cmd->args[i]))
			delete_env_node(env_list, cmd->args[i]);
		i++;
	}
}




// void	export_with_args(t_cmnd *cmd, t_env **env_list, char *key, char *value,
// 		int exported)
// {
// 	int i;
// 	char *arg;
// 	char *expand;
// 	int len;

// 	i = 0;
// 	expand = NULL;
// 	len = ft_len(cmd->args);
// 	if (ft_strcmp(cmd->args[0], "export") == 0)
// 		i = 1;
// 	else
// 		i = 0;
// 	//is_exported(cmd);
// 	while (i < len)
// 	{
// 		arg = cmd->args[i];
// 		if (check_syntax_name(arg))
// 		{
// 			i++;
// 			continue;
// 		}
// 		if (arg[0] == '$')
// 		{
// 			expand = expand_var(arg, *env_list);
// 			arg = expand;
// 		}
// 		if (is_plus_before_first_equal(arg))
// 			concat_value(env_list, arg, key, value, exported);
// 		else if (ft_strchr(arg, '='))
// 			export_equal(env_list, arg, key, value, exported);
// 		else
// 		{
// 			key = ft_strdup(arg);
// 			if (find_in_env_list(*env_list, key))
// 			{
// 				free(key);
// 				i++;
// 				continue ;
// 			}
// 			add_env(env_list, key, NULL, exported);
// 			free(key);
// 		}
// 		i++;
// 	}
// }
