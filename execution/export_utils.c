/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 17:17:06 by imel-haj          #+#    #+#             */
/*   Updated: 2025/10/06 17:03:47 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_env	*find_in_env_list(t_env *env_list, char *name)
{
	while (env_list)
	{
		if (ft_strcmp(env_list->key, name) == 0)
			return (env_list);
		env_list = env_list->next;
	}
	return (NULL);
}

void	print_export_list(t_env *env_list)
{
	while (env_list)
	{
		if (env_list->exported == 1)
		{
			if (env_list->value)
				printf("declare -x %s=\"%s\"\n", env_list->key,
					env_list->value);
			else
				printf("declare -x %s\n", env_list->key);
		}
		env_list = env_list->next;
	}
}

int	split_by_delimiter(char *input, const char *delimiter, char **key,
		char **value)
{
	char	*delim_pos;
	size_t	key_len;

	delim_pos = ft_strnstr(input, delimiter, ft_strlen(input));
	if (!delim_pos)
		return (0);
	key_len = delim_pos - input;
	*key = ft_substr(input, 0, key_len);
	if (!*key)
		return (-1);
	*value = ft_strdup(delim_pos + ft_strlen(delimiter));
	if (!*value)
	{
		free(*key);
		return (-1);
	}
	return (1);
}

void	concat_value(t_params *params, char *key, char *value)
{
	t_env	*node;
	char	*joined;

	if (split_by_delimiter(params->arg, "+=", &key, &value))
	{
		node = find_in_env_list((*params->env_list), key);
		if (node && node->value)
		{
			joined = ft_strjoin(node->value, value);
			update_env(params->env_list, key, joined);
			free(joined);
		}
		else
			add_env(params->env_list, key, value, params->exported);
		free(key);
		free(value);
	}
}

void	export_equal(t_params *params, char *key, char *value)
{
	if (split_by_delimiter(params->arg, "=", &key, &value))
	{
		if (find_in_env_list((*params->env_list), key))
			update_env(params->env_list, key, value);
		else
			add_env(params->env_list, key, value, params->exported);
		free(key);
		free(value);
	}
}
