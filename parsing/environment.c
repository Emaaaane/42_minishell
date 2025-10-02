/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+        
	+:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+      
	+#+        */
/*                                                +#+#+#+#+#+  
	+#+           */
/*   Created: 2025/05/31 18:04:15 by hacharka          #+#    #+#             */
/*   Updated: 2025/07/02 16:38:44 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"


t_env	*new_env_var(char *key, char *value, int exported)
{
	t_env *node;

	node = malloc(sizeof(t_env));
	if (!node)
		return (NULL);
	node->key = ft_strdup(key);
	node->exported = exported;
	if (value)
		node->value = ft_strdup(value);
	else
		node->value = NULL;
	node->next = NULL;
	return (node);
}

void	add_env(t_env **env_list, char *key, char *value, int exported)
{
	t_env *new;
	t_env *tmp;

	new = new_env_var(key, value, exported);
	if (!new)
		return ;
	if (*env_list == NULL)
	{
		*env_list = new;
		return ;
	}
	tmp = *env_list;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

void	update_env(t_env **env_list, char *key, char *value)
{
	t_env *tmp = *env_list;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0)
		{
			free(tmp->value);
			tmp->value = ft_strdup(value);
			return ;
		}
		tmp = tmp->next;
	}
	add_env(env_list, key, value, 1);
}
static void	check_env(t_env **env_list)
{
	char cwd[PATH_MAX];
	if (getcwd(cwd, sizeof(cwd)))
		add_env(env_list, ft_strdup("PWD"), ft_strdup(cwd), 1);
	add_env(env_list, ft_strdup("SHLVL"), ft_strdup("1"), 1);
	add_env(env_list, ft_strdup("_"), ft_strdup("/usr/bin/env"), 1);
}

t_env	*init_env_from_envp(char **envp)
{
	t_env *env_list;
	char *key;
	char *value;
	char *equal_sign;
	int i;

	env_list = NULL;
	i = 0;

	if (!envp || !envp[0])
	{
		check_env(&env_list);
		return (env_list);
	}
	while (envp[i])
	{
		equal_sign = ft_strchr(envp[i], '=');
		if (!equal_sign)
		{
			i++;
			continue ;
		}
		*equal_sign = '\0';
		key = envp[i];
		value = equal_sign + 1;
		add_env(&env_list, key, value, 1);
		*equal_sign = '=';
		i++;
	}
	return (env_list);
}
