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

int	print_error(char *msg, char *detail, int code)
{
	write(2, "minishell: ", 11);
	if (msg)
		write(2, msg, ft_strlen(msg));
	if (detail)
		write(2, detail, ft_strlen(detail));
	write(2, "\n", 1);
	return (code);   
}
int	invalide_redirection(char *seq, int len)
{
	 if (seq[0] == '<' && len >= 2)
		print_error(NULL, " syntax error near unexpected token `<<'", 258);
	else if (seq[0] == '>' && len >= 2)
		print_error(NULL, " syntax error near unexpected token `>>'", 258);
	else if (seq[0] == '<' && seq[1] == '>')
		print_error(NULL, " syntax error near unexpected token `<>'", 258);
	else
		print_error(NULL, " syntax error near unexpected token `newline'", 258);
	free(seq);
	return (1);
}
int	is_redirection(char *seq)
{
	return (ft_strcmp(seq, "<") == 0 || ft_strcmp(seq, ">") == 0 ||
		ft_strcmp(seq, "<<") == 0 || ft_strcmp(seq, ">>") == 0 ||
		ft_strcmp(seq, "<>") == 0);
}

int	check_redi(char *input, int *i)
{
	int	start;

	start = *i;
	while (input[*i] && is_redi(input[*i]))
		(*i)++;
	int len = *i - start;
	char *seq = ft_substr(input, start, len);
	if (ft_strcmp(seq, "><") == 0)
	{
		free(seq);
		return (print_error(NULL, "syntax error near unexpected token `<'", 258), 1);
	}
	if (is_redirection(seq))
	{
		free(seq);
		while (input[*i] && ft_isspace(input[*i]))
			(*i)++;
		if (!input[*i] || is_redi(input[*i]))
			return (print_error(NULL, "syntax error near unexpected token `newline'", 258), 1);
		return (0);
	}
	if (len > 2 && invalide_redirection(seq, len))
		return (1);
	free(seq);
	return (0);
}

int	check_quotes(char *input, int *i)
{
	char	quote;

	quote = 0;
	while (input[*i])
	{
		if ((input[*i] == '\'' || input[*i] == '"'))
		{
			if (quote == 0)
				quote = input[*i];
			else if (quote == input[*i])
				quote = 0;
		}
		(*i)++;
	}
	if (quote != 0)
	{
		print_error(NULL, "syntax error: unclosed quote", 258);
		return (1);
	}
	return (0);
}

int	check_pipe(char *input, int *i)
{
	(*i)++;
	while (ft_isspace(input[*i]))
		(*i)++;
	if (!input[*i] || input[*i] == '|' || (input[*i] == '>' && input[(*i) + 1] == '<'))
	{
		print_error(NULL, "syntax error near unexpected token `|'", 258);
		return (1);
	}
	return (0);
}
int	check_and(char *input, int *i)
{
	(*i)++;
	if (!input[*i + 1] || input[*i + 1] == '&')
	{
		print_error(NULL, "syntax error near unexpected token `&'", 258);
		return (1);
	}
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
	if (input[i] == '|' || input[i] == '&')
	{
		if (input[i] == '|')
			print_error(NULL, "syntax error near unexpected token `|'", 258);
		else
			print_error(NULL, "syntax error near unexpected token `&'", 258);
		return (1);
	}
	while (input[i])
	{
		if (is_redi(input[i]) && check_redi(input, &i))
			return (1);
		else if (input[i] == '|' && check_pipe(input, &i))
			return (1);
		else if (is_quotes(input[i]) && check_quotes(input, &i))
			return (1);
		else if (input[i] == '&' && check_and(input, &i))
			return (1);
		else
		{
			if (!input[i])
				break ;
			i++;
		}
	}
	return (0);
}
