/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 17:19:37 by imel-haj          #+#    #+#             */
/*   Updated: 2025/09/30 17:19:37 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../minishell.h"

char *check_env_value(char *key , t_env **env_list)
{
	if (ft_strcmp(key, "PWD") == 0 )
	{
		char *cwd = getcwd(NULL, 0);
		if (cwd)
		{
			add_env(env_list, "PWD", cwd, 1); 
			free(cwd);
			return (get_env_value("PWD", env_list));
		}
	}
    if (ft_strcmp(key, "OLDPWD") == 0)
	{
		char *cwd = getcwd(NULL, 0);
		if (cwd)
		{
			add_env(env_list, "OLDPWD", cwd, 1); 
			free(cwd);
			return (get_env_value("OLDPWD", env_list));
		}
	}
	return NULL;
}

char	*get_env_value(char *key, t_env **env_list)
{
	t_env *tmp = *env_list;
	while (tmp != NULL)
	{
		if (ft_strcmp(tmp->key, key) == 0)
			return (tmp->value);
		tmp = tmp->next;
	}
	check_env_value(key, env_list);
	return (NULL);
}

static int err_targ(char *target)
{
	if (chdir(target) != 0)
	{
		printf("minishell: cd: %s: %s\n", target, strerror(errno));
		return (1);
	}
	return 0;
}
static char *get_cd_target(t_cmnd *cmd, t_env **env_list)
{
    char *target;

    if (!cmd->args[1] || cmd->args[1][0] == '\0')
    {
        target = get_env_value("HOME", env_list);
        if (!target)
        {
            ft_putstr_fd("minishell: cd: HOME not set\n", 2);
            return (NULL);
        }
    }
    else if (!ft_strcmp(cmd->args[1], "-"))
    {
        target = get_env_value("OLDPWD", env_list);
        if (target)
            printf("%s\n", target);
    }
    else
        target = cmd->args[1];
    return (target);
}


int builtin_cd(t_cmnd *cmd, t_env **env_list)
{
    char *target;
    char *old_pwd;
    char *new_pwd;

    old_pwd = getcwd(NULL, 0);
    if (!old_pwd)
	{
		printf("minishell: cd: %s\n", strerror(errno));
		return (1);
	}
    target = get_cd_target(cmd, env_list);
    if (!target)
        return (1);
    if (err_targ(target) != 0)
        return (1);
    new_pwd = getcwd(NULL, 0);
    if (!new_pwd)
	{
		printf("minishell: cd: %s\n", strerror(errno));
		return (1);
	}
    update_env(env_list, "OLDPWD", old_pwd);
    update_env(env_list, "PWD", new_pwd);

    return (0);
}
