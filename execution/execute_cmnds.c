/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_cmnds.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 13:43:36 by imel-haj          #+#    #+#             */
/*   Updated: 2025/09/30 20:21:32 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void execute_commands(t_cmnd *cmd, t_env *env_list)
{
        signal(SIGINT, SIG_IGN);
		if(!handle_heredoc(cmd))
            return ;
        if(is_builtin(cmd->args[0]) && !cmd->next)
        {
            init_shell(cmd);
            if(!handle_redirections(cmd))
                return ;
            if(!dup_std_fds(cmd))
                return(reset_shell(cmd),
                 close_fds(&cmd->fd_hrd[0]));
            execute_builtin(cmd, env_list);
            reset_shell(cmd);
        }
        else
            execute_pipeline(cmd, env_list);
}
