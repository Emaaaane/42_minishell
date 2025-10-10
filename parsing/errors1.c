/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 14:56:29 by hacharka          #+#    #+#             */
/*   Updated: 2025/10/09 16:26:33 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	print_error(char *msg, char *detail, int code)
{
	write(2, "minishell: ", 11);
	if (msg)
		write(2, msg, ft_strlen(msg));
	if (detail)
	{
		write(2, detail, ft_strlen(detail));
		write(2, "'", 1);
	}
	write(2, "\n", 1);
	return (code);
}

int	invalide_redirection(char *seq, int len)
{
	if (len > 3 && seq[len - 1] == seq[len - 2])
	{
		if (seq[len - 1] == '<')
			exit_s(print_error("syntax error near unexpected token `<<'", NULL,
					258));
		else
			exit_s(print_error("syntax error near unexpected token `>>'", NULL,
					258));
	}
	else
	{
		if (seq[len - 1] == '<')
			exit_s(print_error("syntax error near unexpected token `<'", NULL,
					258));
		else
			exit_s(print_error("syntax error near unexpected token `>'", NULL,
					258));
	}
	return (1);
}

int	is_redirection(char *seq)
{
	return (ft_strcmp(seq, "<") == 0 || ft_strcmp(seq, ">") == 0
		|| ft_strcmp(seq, "<<") == 0 || ft_strcmp(seq, ">>") == 0
		|| ft_strcmp(seq, "<>") == 0);
}

int	skip_quotes(char *input, int i)
{
	char	quote;

	quote = input[i];
	i++;
	while (input[i] && input[i] != quote)
		i++;
	if (input[i] == quote)
		i++;
	return (i);
}

int	red_error(char *input, int *i, char *seq)
{
	char	token[3];

	token[0] = input[*i];
	token[2] = '\0';
	if (input[*i + 1] && is_redi(input[*i + 1]))
		token[1] = input[*i + 1];
	free(seq);
	exit_s(print_error("syntax error near unexpected token `", token, 258));
	return (1);
}
