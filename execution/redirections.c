/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 17:53:27 by imel-haj          #+#    #+#             */
/*   Updated: 2025/09/29 21:51:05 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

bool setup_pipe(t_cmnd *cmd)
{
    if (cmd->fd_inout[1] != STDOUT_FILENO && cmd->fd_pipe[1] > 0)
    {
        close(cmd->fd_pipe[1]);
        cmd->fd_pipe[1] = -1;
    }
    else if (cmd->fd_inout[1] == STDOUT_FILENO && cmd->next && cmd->fd_pipe[1] > 0)
        cmd->fd_inout[1] = cmd->fd_pipe[1];
    if (cmd->prev && cmd->fd_inout[0] == STDIN_FILENO)
        cmd->fd_inout[0] = cmd->prev->fd_pipe[0];
    if (cmd->fd_pipe[0] > 0)
        close(cmd->fd_pipe[0]);
    return (true);
}
bool dup_std_fds(t_cmnd *cmd)
{
    if (cmd->fd_inout[0] != STDIN_FILENO)
    {
        if (dup2(cmd->fd_inout[0], STDIN_FILENO) == -1)
        {
            close(cmd->fd_inout[0]);
            return (strerror(errno), false);
        }
        close(cmd->fd_inout[0]);
    }
    if (cmd->fd_inout[1] != STDOUT_FILENO)
    {
        if (dup2(cmd->fd_inout[1], STDOUT_FILENO) == -1)
        {
            close(cmd->fd_inout[1]);
            return (strerror(errno), false);
        }
        close(cmd->fd_inout[1]);
    }
    return (true);
}

bool set_input(t_cmnd *cmd, t_redirect *red)
{
    if(red->ambiguous_red == 1)
        return(error_message(-1,red->file,NULL),false);
    if (cmd->fd_inout[0] != STDIN_FILENO && cmd->fd_inout[0] != cmd->fd_hrd[0])
        close(cmd->fd_inout[0]);
    if (red->type == REDIR_IN)
    {
        cmd->fd_inout[0] = open(red->file, O_RDONLY, 0777);
        if (cmd->fd_inout[0] == -1)
            return (perror(red->file), false);
    }
    else
        cmd->fd_inout[0] = cmd->fd_hrd[0];
    return (true);
}

bool set_output(t_cmnd *cmd, t_redirect *red)
{
    if(red->ambiguous_red == 1)
        return(error_message(-1,red->file,NULL),false);
    if (cmd->fd_inout[1] != STDOUT_FILENO)
    {
        close(cmd->fd_inout[1]);
        cmd->fd_inout[1] = -1;
    }
    if (red->type == REDIC_OUT)
    {
        cmd->fd_inout[1] = open(red->file, O_CREAT | O_TRUNC | O_RDWR, 0777);
        if (cmd->fd_inout[1] == -1)
            return (perror(red->file), false);
    }
    else
    {
        cmd->fd_inout[1] = open(red->file, O_CREAT | O_APPEND | O_RDWR, 0777);
        if (cmd->fd_inout[1] == -1)
            return (perror(red->file), false);
    }
    return (true);
}

bool handle_redirections(t_cmnd *cmd)
{
    t_redirect *red;

    red = cmd->red;
    cmd->fd_inout[0] = STDIN_FILENO;
    cmd->fd_inout[1] = STDOUT_FILENO;
    while (red)
    {
        if (red->type == REDIR_IN || red->type == HEREDOC)
            if (!set_input(cmd, red))
                return (false);
        if (red->type == REDIC_OUT || red->type == APPEND)
            if (!set_output(cmd, red))
                return (false);
        red = red->next;
    }
    if (cmd->fd_inout[0] != cmd->fd_hrd[0])
    {
        close(cmd->fd_hrd[0]);
        cmd->fd_hrd[0] = -1;
    }
    return (true);
}
