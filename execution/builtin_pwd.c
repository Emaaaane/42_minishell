/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_pwd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 17:55:46 by imel-haj          #+#    #+#             */
/*   Updated: 2025/06/19 17:18:13 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int builtin_pwd(t_env *env_list) 
{
    (void)env_list;
    char *cwd;
    
    cwd = getcwd(NULL, 0);
    if (cwd == NULL) {
        perror("minishell: pwd");
        return 1;
    }
    printf("%s\n", cwd);
    free(cwd);
    return 0;
}
