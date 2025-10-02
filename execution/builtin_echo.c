/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 17:19:51 by imel-haj          #+#    #+#             */
/*   Updated: 2025/09/30 17:19:52 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include "../minishell.h"

void builtin_echo(char **arg)
{
    int i;
    bool new_line;
    i =1;
    new_line = true;
    while(arg[i] && ft_strncmp(arg[i], "-n", 2) == 0)
    {
        int j;
        j = 2;
        while(arg[i][j] == 'n')
            j++;
        if(arg[i][j] != '\0')
            break;
        i++;
        new_line = false;
    } 
    while(arg[i])
    {
        write(1, arg[i], ft_strlen(arg[i]));
        if(arg[i + 1])
            write(1, " ", 1);
        i++;
    }
    if(new_line)
        write(1, "\n", 1);    
}
