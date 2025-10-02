/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_external.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 14:28:14 by imel-haj          #+#    #+#             */
/*   Updated: 2025/10/02 10:13:31 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_executable_paths(char **path, char *cmd)
{
	int		i;
	char	*join;
	char	*tmp;

	i = 0;
	if (path && *cmd)
	{
		while (path[i])
		{
			join = ft_strjoin("/", cmd);
			tmp = ft_strdup(join);
			free(join);
			join = ft_strjoin(path[i], tmp);
			free(tmp);
			if (access(join, X_OK) == 0)
				return (join);
			i++;
		}
		free(join);
	}
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(cmd, 2);
	ft_putstr_fd(": command not found\n", 2);
	return (NULL);
}

bool	wait_and_exit(int last_pid)
{
	int	status;
	int	pid;

	pid = 1;
	while (pid > 0)
	{
		pid = wait(&status);
		if (pid == -1)
			continue ;
		if (pid == last_pid)
		{
			if (WIFEXITED(status))
			{
				exit_s(WEXITSTATUS(status));
				if (exit_s(-1) == 1)
					return (true);
			}
			else if (WIFSIGNALED(status))
			{
				exit_s(status_scan(&status));
			}
		}
	}
	return (false);
}
void	child_process(t_env *env, t_cmnd *cmd)
{
	char	*path;
	char	**envp;

	path = NULL;
	envp = NULL;
	if (!handle_redirections(cmd))
		exit(1);
	if (!setup_pipe(cmd))
		exit(1);
	if (!dup_std_fds(cmd))
		exit(1);
	if (is_builtin(cmd->args[0]))
		return (execute_builtin(cmd, env), exit(0));
	else
	{
		path = check_if_exist_path(cmd, env);
		if (!path)
			exit(127);
		envp = env_list_to_array(env);
		if (execve(path, cmd->args, envp) == -1)
			return (error_message(errno, cmd->args[0], NULL),
				free(path), free_strarray(&envp), exit(1));
	}
}

void	parent_process(t_cmnd *cmd)
{
	if (cmd->fd_pipe[1] > 0)
		close(cmd->fd_pipe[1]);
	if (cmd->fd_hrd[0] > 0)
		close(cmd->fd_hrd[0]);
	if (cmd->prev)
	{
		if (cmd->prev->fd_pipe[0] > 0)
		{
			close(cmd->prev->fd_pipe[0]);
			cmd->prev->fd_pipe[0] = -1;
		}
		if (cmd->prev->prev)
		{
			if (cmd->prev->prev->fd_pipe[0] > 0)
			{
				close(cmd->prev->prev->fd_pipe[0]);
				cmd->prev->prev->fd_pipe[0] = -1;
			}
		}
	}
}


void	execute_pipeline(t_cmnd *cmd_list, t_env *env_list)
{
	int		fork_pid;

	while (cmd_list)
	{
		if (cmd_list->next)
			if (pipe(cmd_list->fd_pipe) == -1)
				return ;
		fork_pid = fork();
		if (fork_pid < 0)
		{
			perror("FORK_FAILD");
			close_fds(cmd_list->fd_pipe);
			return ;
		}
		if (fork_pid == 0)
		{
			set_signals_child();
			child_process(env_list, cmd_list);
		}
		if (fork_pid > 0)
			parent_process(cmd_list);
		cmd_list = cmd_list->next;
	}
	wait_and_exit(fork_pid);
}
