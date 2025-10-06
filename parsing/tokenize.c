/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 19:27:56 by hacharka          #+#    #+#             */
/*   Updated: 2025/06/30 20:55:55 by hacharka         ###   ########.fr       */
/*   Updated: 2025/06/30 20:55:55 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	add_to_list(t_token **head, t_token *node)
{
	t_token	*tmp;

	if (!*head)
		*head = node;
	else
	{
		tmp = *head;
		while (tmp->next_token)
			tmp = tmp->next_token;
		tmp->next_token = node;
	}
}

char	set_quotes(char *s)
{
	char	quote;
	int		i;

	i = 0;
	quote = 0;
	while (s[i])
	{
		if (s[i] == '\'' || s[i] == '"')
			quote = s[i];
		i++;
	}
	return (quote);
}

void	add_to_tokens(t_token **list, char *value)
{
	t_token	*new_node;

	new_node = create_node(value);
	add_to_list(list, new_node);
}

void	add_to_tokens_with_space(t_token **tokens, char *val, int has_space)
{
	t_token	*new;

	new = create_node(val);
	new->space = has_space;
	add_to_list(tokens, new);
}

t_token	*tokenize(char *input)
{
	t_token	*tokens;
	int		i;

	tokens = NULL;
	i = 0;
	while (input[i])
	{
		if (input[i] == '"' || input[i] == '\'')
			i += split_quotes(&input[i], &tokens);
		else if (input[i] == '>' || input[i] == '<')
			i += split_the_red(&input[i], &tokens);
		else if (input[i] == '|' || (input[i] == '&' && input[i + 1] == '&'))
			i += split_operator(&input[i], &tokens);
		else if (!ft_isspace(input[i]))
			i += split_words(&input[i], &tokens);
		else
			i++;
	}
	return (tokens);
}
