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

// int g_exit_status = 0;

// void	handler(int sig)
// {
// 	(void)sig;
// 	write(1, "\n", 1);
// 	rl_on_new_line();
// 	rl_replace_line("", 0);
// 	rl_redisplay();
// 	// return ;
// }
void    ll()
{
	system("leaks minishell");
}

int main(int ac, char **av, char **env)
{
    char    *input;
    t_token *tokens;
    t_cmnd  *cmd_list;
    t_env   *list_env;
    
    (void)ac;
    (void)av;
    tokens = NULL;
    list_env = init_env_from_envp(env);
    //atexit(ll);
    while (1)
    {
        signals_main();
        input = readline("minishell$ ");
        if (!input)
        {
            printf("exit\n");
            break;
        }
        add_history(input);	
        if (check_syntax(input))
        {
            free(input);
            continue;
        }
        free_tkns(&tokens);
        tokens = tokenize(input);
        cmd_list = parser(tokens,list_env);
        if (cmd_list)
        {
            execute_commands(cmd_list, list_env);
            free_commandes(&cmd_list);
        }
        free(input);
    }
    free_env(list_env);
    // rl_clear_history();
    return (0);
}

