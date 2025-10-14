/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+
	+:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+
	+#+        */
/*                                                +#+#+#+#+#+
	+#+           */
/*   Created: 2025/05/19 22:34:31 by imel-haj          #+#    #+#             */
/*   Updated: 2025/07/02 18:59:59 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_builtin(char *cmd)
{
	return (!ft_strcmp(cmd, "cd") || !ft_strcmp(cmd, "pwd") || !ft_strcmp(cmd,
			"exit") || !ft_strcmp(cmd, "echo") || !ft_strcmp(cmd, "export")
		|| !ft_strcmp(cmd, "unset") || !ft_strcmp(cmd, "env"));
}

int	execute_builtin(t_cmnd *cmd, t_env **env_list)
{
	if (!cmd || !cmd->args || !cmd->args[0])
		return (1);
	if (ft_strcmp(cmd->args[0], "cd") == 0)
		exit_s(builtin_cd(cmd, env_list));
	else if (ft_strcmp(cmd->args[0], "pwd") == 0)
		exit_s(builtin_pwd(*env_list));
	else if (ft_strcmp(cmd->args[0], "exit") == 0)
		exit_s(builtin_exit(cmd->args));
	else if (ft_strcmp(cmd->args[0], "echo") == 0)
		exit_s(builtin_echo(cmd->args));
	else if (ft_strcmp(cmd->args[0], "export") == 0)
		exit_s(builtin_export(cmd, env_list));
	else if (ft_strcmp(cmd->args[0], "unset") == 0)
		exit_s(builtin_unset(env_list, cmd));
	else if (ft_strcmp(cmd->args[0], "env") == 0)
		exit_s(builtin_env(cmd, *env_list));
	return (0);
}
