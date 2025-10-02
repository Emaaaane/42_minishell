/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_path.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 18:32:15 by imel-haj          #+#    #+#             */
/*   Updated: 2025/09/30 18:32:15 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include "../minishell.h"

char *get_path(t_env *env, char *key)
{
	t_env	*tmp;

	if (!env || !key)
		return (NULL);
	tmp = env;
	while (tmp)
	{
		if (!ft_strcmp(tmp->key, key))
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}

char	**find_in_paths(t_env *env)
{
	char	*path;

	path = get_path(env, "PATH");
	if (!path)
		return (NULL);
	return (ft_split(path, ':'));
}
char	**env_list_to_array(t_env *env_list)
{
	int		len;
	t_env	*tmp;
	int		i;
	char	*join;
	char	**envp;

	i = 0;
	len = list_size(env_list);
	tmp = env_list;
	envp = malloc(sizeof (char *) * (len + 1));
	if (!envp)
		error_message(errno, NULL, NULL);
	while (tmp)
	{
		if (tmp->exported)
			join = ft_strjoin(tmp->key, "=");
		else
			join = ft_strdup(tmp->key);
		envp[i++] = ft_strjoin(join, tmp->value);
		if (join)
			free(join);
		tmp = tmp->next;
	}
	envp[i] = NULL;
	return (envp);
}

bool	check_directory(char *path)
{
	struct stat	path_stat;

	if (stat(path, &path_stat) != 0)
		return (false);
	if (S_ISDIR(path_stat.st_mode))
		return (true);
	return (false);
}

char	*check_if_exist_path(t_cmnd *cmd,t_env *env)
{
	char	**full_path;

	full_path = NULL;
	if (ft_strchr(cmd->args[0], '/'))
	{
		if (access(cmd->args[0], F_OK) == 0 && access(cmd->args[0], X_OK) == -1)
			return (error_message(errno = EACCES, cmd->args[0], NULL), NULL);
		if (check_directory(cmd->args[0]))
			return (error_message(errno = EISDIR, cmd->args[0], NULL), NULL);
		if (!access(cmd->args[0], X_OK))
			return (ft_strdup(cmd->args[0]));
		if (access(cmd->args[0], F_OK))
			return (error_message(errno, cmd->args[0], NULL),NULL);
	}
	full_path = find_in_paths(env);
	if (!full_path)
	{
		if (!access(cmd->args[0], X_OK))
			return (ft_strdup(cmd->args[0]));
		else
			error_message(errno, cmd->args[0], NULL);
	}
	return (get_executable_paths(full_path, cmd->args[0]));
}
