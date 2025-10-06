/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_memory.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 20:58:55 by hacharka          #+#    #+#             */
/*   Updated: 2025/07/03 18:13:29 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_commandes(t_cmnd **command)
{
	t_cmnd		*tmp;
	t_redirect	*rd;

	while (*command)
	{
		tmp = *command;
		*command = (*command)->next;
		free_args(tmp->args);
		while (tmp->red)
		{
			rd = tmp->red;
			tmp->red = tmp->red->next;
			if (rd->file)
				free(rd->file);
			free(rd);
		}
		free(tmp);
	}
}

void	free_tkns(t_token **tkns)
{
	t_token	*tmp;

	while (*tkns)
	{
		tmp = *tkns;
		*tkns = (*tkns)->next_token;
		if (tmp->value)
			free(tmp->value);
		free(tmp);
	}
}

void	free_args(char	**args)
{
	int	i;

	i = 0;
	while (args[i])
	{
		free(args[i]);
		i++;
	}
	free(args);
}

void	free_env(t_env *env)
{
	t_env	*tmp;

	while (env)
	{
		tmp = env;
		free(tmp->key);
		free(tmp->value);
		env = env->next;
		free(tmp);
	}
}

void	free_strarray(char ***ptr)
{
	int	r;

	if (!ptr || !*ptr)
		return ;
	r = 0;
	while ((*ptr)[r])
		free((*ptr)[r++]);
	free(*ptr);
	*ptr = NULL;
}
