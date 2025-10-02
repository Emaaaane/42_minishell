/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 18:33:38 by imel-haj          #+#    #+#             */
/*   Updated: 2025/07/02 20:52:50 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int builtin_env(t_cmnd *cmd , t_env *list_env)
{
    (void)cmd;
    // if(!list_env)
    //     return 0;
    for (t_env *tmp = list_env; tmp != NULL; tmp = tmp->next)
    {
        if (tmp->value != NULL && tmp->exported == 1)
           printf("%s=%s\n", tmp->key, tmp->value);
    }
    // g_exit_status = 0;
    return (0);
}
