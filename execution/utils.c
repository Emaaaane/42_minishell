/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 18:18:46 by imel-haj          #+#    #+#             */
/*   Updated: 2025/10/03 18:59:31 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	list_size(t_env *list)
{
	int		i;
	t_env	*tmp;

	i = 0;
	tmp = list;
	while (tmp)
	{
		i++;
		tmp = tmp->next;
	}
	return (i);
}

void	is_expand(char *arg, t_env **env_list, char *expand)
{
	if (arg[0] == '$')
	{
		expand = expand_var(arg, *env_list);
		arg = expand;
	}
}

void	file_error(int error_num, char *file_name, char *cmd)
{
	ft_putstr_fd("minishell: ", 2);
	if (cmd)
	{
		ft_putstr_fd(cmd, 2);
		ft_putstr_fd(": ", 2);
	}
	if (error_num == -1)
	{
		ft_putstr_fd(file_name, 2);
		return (ft_putstr_fd(": ambiguous redirect\n", 2));
	}
	if (error_num == EACCES)
		return (perror(file_name));
	if (error_num == ENOENT)
		return (perror(file_name));
	if (error_num == EEXIST)
		return (perror(file_name));
	if (error_num == EISDIR)
		return (perror(file_name));
	if (error_num == ENOTDIR)
		return (perror(file_name));
}

void	error_message(int error_num, char *message, char *cmd)
{
	if (error_num == EACCES || error_num == ENOENT || error_num == EEXIST
		|| error_num == EISDIR || error_num == ENOTDIR || error_num == -1)
		return (file_error(error_num, message, cmd));
	else if (error_num == ENOMEM)
		return (perror("minishell"));
	else if (error_num == EINVAL)
		return (perror("minishell"));
	else if (error_num == ENOSPC)
		return (perror("minishell"));
	else if (error_num == EIO)
		return (perror("minishell"));
	else if (error_num == EPIPE)
		return (perror("minishell"));
	else if (error_num == EROFS)
		return (perror("minishell"));
	else if (error_num == ELOOP)
		return (perror("minishell"));
}

int	status_scan(int *status)
{
	if (WIFSIGNALED(*status))
	{
		if (WTERMSIG(*status) == SIGINT)
		{
			write(1, "\n", 1);
			return (130);
		}
		else if (WTERMSIG(*status) == SIGQUIT)
		{
			write(1, "Quit: 3\n", 8);
			return (131);
		}
	}
	return (0);
}
