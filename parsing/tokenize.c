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


void	print_result(t_token *tokens)
{
	t_token	*tmp = tokens;
	while (tmp)
	{
		if (tmp->token_type == WORD && tmp->q_type == GENERAL)
			printf("token: {%s}{Word}{GENERAL}flag: %d\n", tmp->value, tmp->space);
		else if (tmp->token_type == WORD && tmp->q_type == DOUBLE)
			printf("token: {%s}{Word}{DOUBLE}flag: %d\n", tmp->value, tmp->space);
		else if (tmp->token_type == WORD && tmp->q_type == SINGLE)
			printf("token: {%s}{Word}{SINGLE}flag: %d\n", tmp->value, tmp->space);
		else if (tmp->token_type == PIPE)
			printf("token: {%s}{PIPE}\n", tmp->value);
		else if (tmp->token_type == REDIC_OUT)
			printf("token: {%s}{REDIR_OUT}\n", tmp->value);
		else if (tmp->token_type == REDIR_IN)
			printf("token: {%s}{REDIR_IN}\n", tmp->value);
		else if (tmp->token_type == HEREDOC)
			printf("token: {%s}{HEREDOC}\n", tmp->value);
		else if (tmp->token_type == APPEND)
			printf("token: {%s}{APPEND}\n", tmp->value);
		else if (tmp->token_type == AND)
			printf("token: {%s}{AND}\n", tmp->value);
		else
			printf("token: {%s}{UNKNOWN}\n", tmp->value);
		// printf("Adress of token : %p (%s)\n", tmp->value, tmp->value);
		tmp  = tmp->next_token;
	}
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
	//print_result(tokens);
    return tokens;
}


