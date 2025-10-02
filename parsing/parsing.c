/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: Invalid date        by                   #+#    #+#             */
/*   Updated: 2025/10/01 16:33:27 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
		return;
	if (!*head)
	{
		*head = node;
		return;
	}
	tmp = *head;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = node;
	node->prev = tmp;
}

void	print_command(t_cmnd *command)
{
	t_cmnd	*tem = command;
	int j = 0;
	while(tem)
	{
		printf("commande %d:", j);
		int i = 0;
		while (tem->args[i])
		{
			printf("args {%s}\n", tem->args[i]);
			i++;
		}
		t_redirect	*red = tem->red;
		while (red)
		{
			if (red->type == HEREDOC)
				printf("redirection : %d and the delemitor : %s expand_in_body: %d  ambiguous_red: %d\n", red->type, red->file, red->expand_in_body, red->ambiguous_red);
			else
				printf("redirection : %d and the file : %s expand_in_body: %d ambiguous_red: %d\n", red->type, red->file, red->expand_in_body, red->ambiguous_red);
			red = red->next;
		}
		tem = tem->next;
		j++;
	}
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
		while (tmp && tmp->token_type != PIPE && tmp->token_type != AND)
			tmp = tmp->next_token;
		if (tmp && (tmp->token_type == PIPE || tmp->token_type == AND))
			tmp = tmp->next_token;
	}
	//print_command(command);
	return (command);
}


