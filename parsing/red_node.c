/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   red_node.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 17:32:08 by hacharka          #+#    #+#             */
/*   Updated: 2025/10/04 16:54:04 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_redirect	*redirect_node(t_type red, char *file, int quoted,
		int ambiguous_red)
{
	t_redirect	*node;

	node = malloc(sizeof(t_redirect));
	if (!node)
		return (NULL);
	node->type = red;
	if (node->type == HEREDOC && quoted == 0)
		node->expand_in_body = 1;
	else
		node->expand_in_body = 0;
	node->file = ft_strdup(file);
	free(file);
	node->ambiguous_red = ambiguous_red;
	node->next = NULL;
	return (node);
}

void	append_redir(t_redirect **head, t_redirect *new)
{
	t_redirect	*tmp;

	if (!*head)
		*head = new;
	else
	{
		tmp = *head;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new;
	}
}

t_token	*skip_delimiter(t_token *current)
{
	current = current->next_token;
	while (current && current->space == 0 && current->token_type == WORD)
		current = current->next_token;
	return (current);
}

void	insert_token_after(t_token **current, char *word)
{
	t_token	*new_node;

	new_node = create_node(word);
	new_node->token_type = WORD;
	if (!(*current)->next_token)
		new_node->space = 0;
	else
		new_node->space = 1;
	(*current)->space = 1;
	new_node->next_token = (*current)->next_token;
	(*current)->next_token = new_node;
}
