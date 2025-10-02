/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fds.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 17:53:20 by imel-haj          #+#    #+#             */
/*   Updated: 2025/10/01 18:13:25 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void init_fds(t_cmnd *cmd)
{
    t_cmnd *tmp;

    tmp = cmd;
    while (tmp)
    {
        tmp->fd_hrd[0] = -1;
        tmp->fd_hrd[1] = -1; 
        tmp->fd_inout[0] = -1;
        tmp->fd_inout[1] = -1;
        tmp->fd_pipe[0] = -1;
        tmp->fd_pipe[1] = -1;
        tmp = tmp->next;
    }
}

void close_fds(int *fd)
{
    if(*fd > 0)
    {
        close(*fd);
        *fd = -1;
    }
}

bool init_shell(t_cmnd *cmd)
{
    cmd->std_back[0] = dup(STDIN_FILENO);
    cmd->std_back[1] = dup(STDOUT_FILENO);
    if (cmd->std_back[0] == -1 || cmd->std_back[1] == -1)
        return (strerror(errno), false);
    return (true);
}

bool reset_shell(t_cmnd *cmd)
{
    if (dup2(cmd->std_back[0], STDIN_FILENO) == -1)
        return (strerror(errno), false);
    if (dup2(cmd->std_back[1], STDOUT_FILENO) == -1)
        return (strerror(errno), false);
    close(cmd->std_back[0]);
    close(cmd->std_back[1]);
    return (true);
}
