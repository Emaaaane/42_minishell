/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 10:19:04 by imel-haj          #+#    #+#             */
/*   Updated: 2025/07/03 20:28:37 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	disable_echoctl(void)
{
	struct termios	term;

	tcgetattr (STDIN_FILENO, &term);
	term.c_lflag &= ~ECHOCTL;
	tcsetattr (STDIN_FILENO, TCSANOW, &term);
}

void	enable_echoctl(void)
{
	struct termios	term;

	tcgetattr (STDIN_FILENO, &term);
	term.c_lflag |= ECHOCTL;
	tcsetattr (STDIN_FILENO, TCSANOW, &term);
}

t_env	*set_env(int ac, char **av, char **env)
{
	t_env	*list;

	(void)ac;
	(void)av;
	return (list = init_env_from_envp(env));
}

void	parse_cmnd(char *input, t_env *list_env)
{
	t_token	*tokens;
	t_cmnd	*cmd_list;

	tokens = tokenize(input);
	cmd_list = parser(tokens, list_env);
	if (cmd_list)
	{
		execute_commands(cmd_list, list_env);
		free_commandes(&cmd_list);
	}
	free_tkns(&tokens);
	free(input);
}

int	main(int ac, char **av, char **env)
{
	char	*input;
	t_env	*list_env;

	list_env = set_env(ac, av, env);
	while (1)
	{
		disable_echoctl();
		signals_main();
		input = readline("minishell$ ");
		if (!input)
		{
			printf("exit\n");
			break ;
		}
		enable_echoctl();
		add_history(input);
		if (check_syntax(input))
		{
			free(input);
			continue ;
		}
		parse_cmnd(input, list_env);
	}
	free_env(list_env);
	rl_clear_history();
}
