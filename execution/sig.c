/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sig.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 17:53:24 by imel-haj          #+#    #+#             */
/*   Updated: 2025/09/30 15:53:45 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../minishell.h"


int	exit_s(int status)
{
	static int	exit_status;

	if (status == -1)
		return (exit_status);
	exit_status = status;
	return (exit_status);
}
static void sigint_handler(int signal)
{
    (void)signal;
    write(1, "\n", 1);
    rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
	exit_s(1);
}
    
void	signals_main(void)
{
	signal(SIGINT, sigint_handler);
	signal(SIGQUIT, SIG_IGN);
}

void	signal_herdoc(int signal)
{
	(void)signal;
	write(1, "\n", 1);
	exit(1);
}

void	set_signals_child(void)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
}
