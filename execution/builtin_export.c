/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+
	+:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+
	+#+        */
/*                                                +#+#+#+#+#+
	+#+           */
/*   Created: 2025/06/12 20:24:52 by imel-haj          #+#    #+#             */
/*   Updated: 2025/07/02 20:25:44 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_plus_before_first_equal(const char *str)
{
	int i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '=')
		{
			if (i > 0 && str[i - 1] == '+')
				return (1);
			else
				return (0);
		}
		i++;
	}
	return (0);
}
void	is_exported(t_cmnd *cmd)
{
	int i;

	if (ft_strcmp(cmd->args[0], "export") == 0)
		i = 1;
	else
		i = 0;
}
// void	add_unique_env_var(int i, t_env **env_list, char *key, char *arg,
// 		int exported)
// {
// 	key = ft_strdup(arg);
// 	if (find_in_env_list(*env_list, key))
// 	{
// 		free(key);
// 		i++;
// 		continue ;
// 	}
// 	add_env(env_list, key, NULL, exported);
// 	free(key);
// }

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


int	process_export_arg(t_env **env_list, char *arg, char **key, char **value, int exported)
{
	char *expand;

	expand = NULL;
	if (arg[0] == '$')
	{
		expand = expand_var(arg, *env_list);
		arg = expand;
	}
	if (is_plus_before_first_equal(arg))
		concat_value(env_list, arg, *key, *value, exported);
	else if (ft_strchr(arg, '='))
		export_equal(env_list, arg, *key, *value, exported);
	else
	{
		*key = ft_strdup(arg);
		if (find_in_env_list(*env_list, *key))
		{
			free(*key);
			return (1);
		}
		add_env(env_list, *key, NULL, exported);
		free(*key);
	}
	return(0);
}

void	export_with_args(t_cmnd *cmd, t_env **env_list, char *key, char *value, int exported)
{
	int		i;
	int		len;
	char *arg;

	i = 0;
	len = ft_len(cmd->args);
	is_exported(cmd);
	while (i < len)
	{
		arg = cmd->args[i];
		if (check_syntax_name(arg))
		{
			i++;
			continue;
		}
		process_export_arg(env_list,arg, &key, &value, exported);
		i++;
	}
}
void	builtin_export(t_cmnd *cmd, t_env **env_list)
{
	char *key;
	char *value;

	key = NULL;
	value = NULL;
	if (!cmd->args[1])
	{
		print_export_list(*env_list);
		return ;
	}
	export_with_args(cmd, env_list, key, value, 1);
}
