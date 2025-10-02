/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 18:17:20 by imel-haj          #+#    #+#             */
/*   Updated: 2025/10/01 18:13:31 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"


void read_process(t_cmnd *cmd, char *dilemeter)
{
    char *input;

    close(cmd->fd_hrd[0]); 
    while (1)
    {
        input = readline("> ");
        if (!input)
            break;
        if (ft_strcmp(input, dilemeter) == 0)
        {
            free(input);
            break;
        }
        ft_putstr_fd(input, cmd->fd_hrd[1]);
        ft_putstr_fd(" \n", cmd->fd_hrd[1]);
        free(input);
    }
    close(cmd->fd_hrd[1]);
}

bool heredoc_process(t_cmnd *cmd, char *dilemiter)
{
    pid_t fork_pid;

    fork_pid = fork();
    if (fork_pid < 0)
    {
        close_fds(&cmd->fd_hrd[0]);
        close_fds(&cmd->fd_hrd[1]);
        return (error_message(errno,NULL,NULL), false);
    }
    if (fork_pid == 0)
    {
		signal(SIGINT, signal_herdoc);
        read_process(cmd, dilemiter);
        free_commandes(&cmd);
        exit(0);
    }
    if (fork_pid > 0)
    {
        close_fds(&cmd->fd_hrd[1]);
        waitpid(fork_pid, NULL, 0);
    }
    return (true);
}

bool	handle_heredoc(t_cmnd *cmd)
{
	t_redirect	*red;

	init_fds(cmd);
	while (cmd)
	{
		red = cmd->red;
		while (red)
		{
			if (red->type == HEREDOC)
			{
				if (cmd->fd_hrd[0] > 0)
					close_fds(&cmd->fd_hrd[0]);
				if(pipe(cmd->fd_hrd) == -1)
					return(strerror(errno),false);
				if(!heredoc_process(cmd, red->file))
					return (close_fds(&cmd->fd_hrd[0]),
					 close_fds(&cmd->fd_hrd[1]), false);
			}
			red = red->next;
		}
		cmd = cmd->next;
	}
	return(true);
}
