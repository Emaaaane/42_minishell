/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmnd_node.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 14:34:58 by hacharka          #+#    #+#             */
/*   Updated: 2025/09/30 17:00:56 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_token	*join_redir_tokens(t_token *start, char **out, int *quoted)
{
	char	*result;
	t_token	*cur;
	char	*piece;
	char	*new_res;

	result = ft_strdup("");
	cur = start;
	*quoted = 1;
	while (cur && cur->token_type == WORD && cur->space == 0)
	{
		piece = ft_strdup(cur->value);
		if (cur->q_type != GENERAL)
			*quoted = 0;
		new_res = ft_strjoin(result, piece);
		free(result);
		free(piece);
		result = new_res;
		cur = cur->next_token;
	}
	*out = result;
	return cur;
}

t_token	*handle_redirection(t_token *tmp, char **filename,
							int *quoted, t_cmnd **node)
{
	t_token *next;
	int		ambiguous_red;
	t_token	*start;

	start = tmp->next_token;
	ambiguous_red = start->ambiguous_red;
	if (start->space == 1)
	{
		*filename = ft_strdup(start->value);
		if (start->q_type == GENERAL)
			*quoted = 1;
		else
			*quoted = 0;
		next = tmp->next_token->next_token;
	}
	else
		next = join_redir_tokens(tmp->next_token, filename, quoted);
	append_redir(&(*node)->red,
				 redirect_node(tmp->token_type, *filename, *quoted, ambiguous_red));
	return (next);
}

t_token	*handle_regular_token(t_token *tmp, t_cmnd **node, int *i)
{
	char	*val;

	val = tmp->value;
	(*node)->args[(*i)++] = ft_strdup(val);
	tmp = tmp->next_token;
	return (tmp);
}

void	arguments(t_token *data, t_cmnd **node)
{
	t_token	*tmp;
	char	*filename;
	int		i;
	int		quoted;

	tmp = data;
	i = 0;
	while (tmp && tmp->token_type != PIPE && tmp->token_type != AND)
	{
		if (ft_strcmp(tmp->value, "$") == 0 && tmp->next_token && tmp->next_token->q_type != GENERAL)
			tmp = tmp->next_token;
		if (isredirection(tmp) && tmp->next_token)
		{
			tmp = handle_redirection(tmp, &filename, &quoted, node);
			if (!tmp)
				break;
			continue ;
		}
		if (tmp->space == 0)
			tmp = join_tokens(tmp, node, &i);
		else
			tmp = handle_regular_token(tmp, node, &i);
	}
	(*node)->args[i] = NULL;
}

t_cmnd	*commande_node(t_token *data, t_env *env)
{
	t_cmnd	*node;
	int		flag;

	node = malloc(sizeof(t_cmnd));
	if (!node)
		return (NULL);
	if (!data || data->token_type == PIPE || data->token_type == AND)
		return NULL;
	node->red = NULL;
	node->next = NULL;
	node->prev = NULL;
	expand_variable(&data, env, &flag);
	node->args = malloc(sizeof(char *) * (args(data) + 1));
	if (!node->args)
		return (NULL);
	node->expanded = flag;
	arguments(data, &node);
	return (node);
}
