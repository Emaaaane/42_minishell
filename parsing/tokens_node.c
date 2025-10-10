/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens_node.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 17:33:33 by hacharka          #+#    #+#             */
/*   Updated: 2025/10/04 17:11:34 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	init_quoted_token(char quote, char *data, t_token **node)
{
	(*node)->q_type = get_quote_type(quote);
	(*node)->value = ft_substr(data, 1, ft_strlen(data) - 2);
	(*node)->token_type = get_token_type((*node)->value);
	free(data);
}

t_token	*create_node(char *data)
{
	t_token	*node;
	char	quote;

	node = malloc(sizeof(t_token));
	if (!node)
		return (NULL);
	if (ft_strchr(data, '$'))
		node->expanded = 1;
	else
		node->expanded = 0;
	quote = set_quotes(data);
	if ((quote == '\'' || quote == '"') && data[0] == quote && data[strlen(data)
			- 1] == quote)
		init_quoted_token(quote, data, &node);
	else
	{
		node->value = data;
		node->q_type = get_quote_type(quote);
		node->token_type = get_token_type(data);
	}
	node->next_token = NULL;
	return (node);
}
