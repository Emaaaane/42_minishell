/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 14:56:29 by hacharka          #+#    #+#             */
/*   Updated: 2025/10/06 18:52:47 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	print_error(char *msg, int code)
{
	write(2, "minishell: ", 11);
	if (msg)
		write(2, msg, ft_strlen(msg));
	write(2, "\n", 1);
	return (code);
}

int	invalide_redirection(char *seq, int len)
{
	if (seq[0] == '<' && len >= 2)
		exit_s(print_error(" syntax error near unexpected token `<<'", 258));
	else if (seq[0] == '>' && len >= 2)
		exit_s(print_error(" syntax error near unexpected token `>>'", 258));
	else if (seq[0] == '<' && seq[1] == '>')
		exit_s(print_error(" syntax error near unexpected token `<>'", 258));
	else
		exit_s(print_error(" syntax error near \
		unexpected token `newline'", 258));
	free(seq);
	return (1);
}

int	is_redirection(char *seq)
{
	return (ft_strcmp(seq, "<") == 0 || ft_strcmp(seq, ">") == 0
		|| ft_strcmp(seq, "<<") == 0 || ft_strcmp(seq, ">>") == 0
		|| ft_strcmp(seq, "<>") == 0);
}
