/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 10:34:28 by hacharka          #+#    #+#             */
/*   Updated: 2025/09/11 10:34:28 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	split_operator(char *input, t_token **tokens)
{
	int		i;
	char	op;

	i = 1;
	op = input[0];
	if (input[0] && input[1] && input[0] == input[1])
		i = 2;
	add_to_tokens_with_space(tokens, ft_substr(input, 0, i), 1);
	return (i);
}

int	split_the_red(char *input, t_token **tokens)
{
	int		i;
	char	*val;
	int		space;

	i = 0;
	space = 0;
	if (input[i] == '>' || input[i] == '<')
	{
		i++;
		if (input[i] == input[i - 1])
			i++;
	}
	val = ft_substr(input, 0, i);
	while (ft_isspace(input[i]))
	{
		space = 1;
		i++;
	}
	add_to_tokens_with_space(tokens, val, space);
	return i;
}

int	split_quotes(char *input, t_token **tokens)
{
	int		i;
	char	quote;
	char	*val;
	int		space;

	space = 0;
	quote = input[0];
	i = 1;
	while (input[i] && input[i] != quote)
		i++;
	if (input[i] == quote)
		i++;
	val = ft_substr(input, 0, i);
	while (input[i] && ft_isspace(input[i]))
	{
		space = 1;
		i++;
	}
	add_to_tokens_with_space(tokens, val, space);
	return i;
}

int	split_words(char *input, t_token **tokens)
{
	int		i;
	int		space;
	char	*val;

	i = 0;
	space = 0;
	while (input[i] && !ft_isspace(input[i]) &&
		   input[i] != '"' && input[i] != '\'' &&
		   input[i] != '>' && input[i] != '<' &&
		   input[i] != '|' && input[i] != '&')
	{
		i++;
	}
	val = ft_substr(input, 0, i);
	while (input[i] && ft_isspace(input[i]))
	{
		space = 1;
		i++;
	}
	add_to_tokens_with_space(tokens, val, space);
	return i;
}
