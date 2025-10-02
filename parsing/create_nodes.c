/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_nodes.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 21:28:06 by hacharka          #+#    #+#             */
/*   Updated: 2025/06/30 21:34:24 by hacharka         ###   ########.fr       */
/*   Updated: 2025/06/30 21:34:24 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	new_list(t_token **current, char **words)
{
	int	i;

	i = 1;
	while (words[i])
	{
		insert_token_after(current, ft_strdup(words[i]));
		*current = (*current)->next_token;
		i++;
	}
	free_args(words);
}

void	word_spliting(t_token **current, char *expanded)
{
	char	**words = NULL;

	if ((*current)->q_type == GENERAL)
	{
		if (ft_strcmp(expanded, ""))
		{
			words = ft_split(expanded, ' ');
			if(words == NULL)
				return ;
			free(expanded);
			if (words[0])
			{
				free((*current)->value);
				(*current)->value = ft_strdup(words[0]);
			}
			new_list(current, words);
		}
		else
		{
			free((*current)->value);
			(*current)->value = ft_strdup("");
		}
	}
	else
		(*current)->value = expanded;
}

t_token	*expand_redirection(t_token *current, t_env *env, char *expanded, int *flag)
{
	char	**words;

	if (ft_strcmp(current->value, "<<") == 0)
		return (current = skip_delimiter(current));
	else
	{
		if (should_expand(current->next_token))
		{
			*flag = 1;
			expanded = expand_var(current->next_token->value, env);
			words = ft_split(expanded, ' ');
			if (ft_strcmp(expanded, "") == 0 || words[1])
			{
				current->next_token->ambiguous_red = 1;
				return (current = current->next_token->next_token);
			}
			else
			{
				current->next_token->ambiguous_red = 0;
				return (current = current->next_token);
			}
		}
		else
			return (current = current->next_token);
	}
}

void	expand_variable(t_token **tmp, t_env *env, int *flag)
{
	t_token *current;
	char *expanded;

	current = *tmp;
	*flag = 0;
	while (current && current->token_type != PIPE && current->token_type != AND)
	{
		if (isredirection(current))
			current = expand_redirection(current, env, expanded, flag);
		else if (!isredirection(current) && should_expand(current))
		{
			*flag = 1;
			expanded = expand_var(current->value, env);
			word_spliting(&current, expanded);
			current = current->next_token;
		}
		else
			current = current->next_token;
	}
}
