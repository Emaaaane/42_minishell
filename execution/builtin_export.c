/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 20:24:52 by imel-haj          #+#    #+#             */
/*   Updated: 2025/10/06 18:36:45 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_plus_before_first_equal(const char *str)
{
	int	i;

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

int	process_export_arg(t_params *params)
{
	char	*expand;
	char	*key;
	char	*value;

	expand = NULL;
	key = NULL;
	value = NULL;
	is_expand(params->arg, params->env_list, expand);
	if (is_plus_before_first_equal(params->arg))
		concat_value(params, key, value);
	else if (ft_strchr(params->arg, '='))
		export_equal(params, key, value);
	else
	{
		key = ft_strdup(params->arg);
		if (find_in_env_list((*params->env_list), key))
		{
			free(key);
			return (1);
		}
		add_env(params->env_list, key, NULL, params->exported);
		free(key);
	}
	return (0);
}

void	export_with_args(t_cmnd *cmd, t_env **env_list, int exported)
{
	int			i;
	int			len;
	t_params	params;

	i = 1;
	len = ft_len(cmd->args);
	params.env_list = env_list;
	params.exported = exported;
	while (i < len)
	{
		params.arg = cmd->args[i];
		if (check_syntax_name(params.arg))
		{
			i++;
			continue ;
		}
		process_export_arg(&params);
		i++;
	}
}

int	builtin_export(t_cmnd *cmd, t_env **env_list)
{
	if (!cmd->args[1])
	{
		print_export_list(*env_list);
		return (1);
	}
	export_with_args(cmd, env_list, 1);
	return (0);
}
