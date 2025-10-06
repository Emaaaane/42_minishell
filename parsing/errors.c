/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 17:15:01 by hacharka          #+#    #+#             */
/*   Updated: 2025/06/27 23:05:55 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_redi(char *input, int *i)
{
	int		start;
	char	*seq;

	start = *i;
	while (input[*i] && is_redi(input[*i]))
		(*i)++;
	seq = ft_substr(input, start, *i - start);
	if (ft_strcmp(seq, "><") == 0)
		return (free(seq), 
			exit_s(print_error("syntax error near unexpected token `<'",
					258)), 1);
	if (is_redirection(seq))
	{
		free(seq);
		while (input[*i] && ft_isspace(input[*i]))
			(*i)++;
		if (!input[*i] || is_redi(input[*i]))
			return (exit_s(print_error("syntax error near unexpected token \
			`newline'", 258)), 1);
		return (0);
	}
	if (*i - start > 2 && invalide_redirection(seq, *i - start))
		return (1);
	free(seq);
	return (0);
}

int	check_quotes(char *input)
{
	char	quote;
	int		i;

	i = 0;
	quote = 0;
	while (input[i])
	{
		if ((input[i] == '\'' || input[i] == '"'))
		{
			if (quote == 0)
				quote = input[i];
			else if (quote == input[i])
				quote = 0;
		}
		(i)++;
	}
	if (quote != 0)
	{
		exit_s(print_error("syntax error: unclosed quote", 258));
		return (1);
	}
	return (0);
}

int	check_pipe(char *input, int *i)
{
	(*i)++;
	while (ft_isspace(input[*i]))
		(*i)++;
	if (!input[*i] || input[*i] == '|'
		|| (input[*i] == '>' && input[(*i) + 1] == '<'))
	{
		exit_s(print_error("syntax error near unexpected token `|'", 258));
		return (1);
	}
	return (0);
}

int	check_start(char *input, int i)
{
	if (input[i] == '|')
		return (exit_s(print_error("syntax error near \
		unexpected token `|'", 258)), 1);
	else if (input[i] == '&')
		return (exit_s(print_error("syntax error near \
		unexpected token `&'", 258)), 1);
	else if (input[i] == '!')
		return (exit_s(print_error("syntax error near \
		unexpected token `newline'", 258)), 1);
	else if (input[i] == ';')
		return (exit_s(print_error("syntax error near \
		unexpected token `;'", 258)), 1);
	else if (input[i] == ')')
		return (exit_s(print_error("syntax error near \
		unexpected token `;'", 258)), 1);
	return (0);
}

int	check_syntax(char *input)
{
	int	i;

	if (!input)
		return (1);
	i = 0;
	while (ft_isspace(input[i]))
		i++;
	if (check_start(input, i))
		return (1);
	if (check_quotes(input))
		return (1);
	while (input[i])
	{
		if (is_redi(input[i]) && check_redi(input, &i))
			return (1);
		else if (input[i] == '|' && check_pipe(input, &i))
			return (1);
		i++;
	}
	return (0);
}
