/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 21:24:17 by hacharka          #+#    #+#             */
/*   Updated: 2025/06/30 19:10:36 by hacharka         ###   ########.fr       */
/*   Updated: 2025/06/30 19:10:36 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_type	get_token_type(char *value)
{
	if (ft_strcmp(value, "|") == 0)
		return PIPE;
	else if (ft_strcmp(value, "&&") == 0)
		return AND;
	else if (ft_strcmp(value, ">") == 0)
		return REDIC_OUT;
	else if (ft_strcmp(value, "<") == 0)
		return REDIR_IN;
	else if (ft_strcmp(value, ">>") == 0)
		return APPEND;
	else if (ft_strcmp(value, "<<") == 0)
		return HEREDOC;
	else
		return WORD;
}


void	get_quote_type(char quote, t_token **tokens)
{
	t_token	*last;

	last = *tokens;
	while (last->next_token)
		last = last->next_token;
	if (quote == '"')
		last->q_type = DOUBLE;
	else if (quote == '\'')
		last->q_type = SINGLE;
	else
		last->q_type = GENERAL;
}


int	args(t_token *data)
{
	t_token	*tmp;
	int		args;

	tmp = data;
	args = 0;
	while (tmp)
	{
		if (tmp->token_type == WORD)
			args++;
		tmp = tmp->next_token;
	}
	return (args);
}

t_token	*join_remaining(t_token *current, char **arg)
{
	char	*joined;

	current = current->next_token;
	joined = ft_strjoin(*arg, current->value);
	if (*arg)
		free(*arg);
	*arg = joined;
	return (current);
}


t_token	*join_tokens(t_token *tmp, t_cmnd **node, int *i)
{
	char	*arg;
	char	*joined;
	t_token	*current;

	arg = ft_strdup(tmp->value);
	current = tmp;
	while (current->next_token && current->next_token->space == 0
		&& current->next_token->token_type != PIPE
		&& !isredirection(current->next_token)
		&& current->next_token->token_type != AND)
	{
		current = current->next_token;
		joined = ft_strjoin(arg, current->value);
		free(arg);
		arg = joined;
	}
	if (current->next_token && current->next_token->token_type != PIPE
		&& !isredirection(current->next_token)
		&& current->next_token->token_type != AND)
		current = join_remaining(current, &arg);
	(*node)->args[(*i)++] = arg;
	return (current->next_token);
}
