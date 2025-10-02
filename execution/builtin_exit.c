/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 18:28:09 by imel-haj          #+#    #+#             */
/*   Updated: 2025/06/19 22:47:43 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void builtin_exit(char **args)
{
    long status = 0;

    printf("exit\n");

    if (args[1])
    {
        if (!is_numeric(args[1]))
        {
            fprintf(stderr, "minishell: exit: %s: numeric argument required\n", args[1]);
            exit(255);
        }
        else if (args[2])
        {
            fprintf(stderr, "minishell: exit: too many arguments\n");
            return;
        }
        else
        {
            status = atol(args[1]);
            exit((int)((status % 256 + 256) % 256));
        }
    }
    else
        exit(0);
}
