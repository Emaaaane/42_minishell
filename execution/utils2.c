/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 17:14:19 by imel-haj          #+#    #+#             */
/*   Updated: 2025/10/10 16:28:19 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	check_env(t_env **env_list, char **envp)
{
	char	cwd[PATH_MAX];

	if (!envp || !envp[0])
	{
		add_env(env_list,
			ft_strdup("PATH"),
			ft_strdup("/usr/gnu/bin:/usr/local/bin:/bin:/usr/bin:.:"
				"/Applications/Visual Studio Code.app/Contents/Resources/"
				"app/bin"),
			1);
		if (getcwd(cwd, sizeof(cwd)))
			add_env(env_list, ft_strdup("PWD"), ft_strdup(cwd), 1);
		add_env(env_list, ft_strdup("SHLVL"), ft_strdup("1"), 1);
		add_env(env_list, ft_strdup("_"), ft_strdup("/usr/bin/env"), 1);
	}
}

void	disable_echoctl(void)
{
	struct termios	term;

	tcgetattr(STDIN_FILENO, &term);
	term.c_lflag &= ~ECHOCTL;
	tcsetattr(STDIN_FILENO, TCSANOW, &term);
}

void	enable_echoctl(void)
{
	struct termios	term;

	tcgetattr(STDIN_FILENO, &term);
	term.c_lflag |= ECHOCTL;
	tcsetattr(STDIN_FILENO, TCSANOW, &term);
}
