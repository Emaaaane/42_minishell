/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 16:51:50 by hacharka          #+#    #+#             */
/*   Updated: 2025/10/06 18:47:30 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	isquotes(char *line)
{
	int	i;
	int	quotes;

	i = 0;
	quotes = 0;
	while (line[i])
	{
		if (line[i] == 34 || line[i] == 39)
			quotes++;
		i++;
	}
	return (quotes);
}

void	add_list(t_cmnd **head, t_cmnd *node)
{
	t_cmnd	*tmp;

	if (!node)
		return ;
	if (!*head)
	{
		*head = node;
		return ;
	}
	tmp = *head;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = node;
	node->prev = tmp;
}

t_cmnd	*parser(t_token *tokens, t_env *env)
{
	t_cmnd	*command;
	t_cmnd	*new;
	t_token	*tmp;

	command = NULL;
	new = NULL;
	tmp = NULL;
	if (!tokens)
		return (NULL);
	tmp = tokens;
	while (tmp)
	{
		new = commande_node(tmp, env);
		if (!new)
			return (NULL);
		add_list(&command, new);
		while (tmp && tmp->token_type != PIPE)
			tmp = tmp->next_token;
		if (tmp && (tmp->token_type == PIPE))
			tmp = tmp->next_token;
	}
	return (command);
}
