/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operators.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-haj <imel-haj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 17:49:48 by hacharka          #+#    #+#             */
/*   Updated: 2025/06/19 18:07:40 by imel-haj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_quotes(char c)
{
	if (c == '\'' || c == '"')
		return (1);
	return (0);
}

int	is_redi(char c)
{
	if (c == '>' || c == '<')
		return (1);
	return (0);
}

int	isoperator(t_type tkns)
{
	if (!tkns)
		return (0);
	if (tkns == PIPE || tkns == REDIC_OUT
		|| tkns == REDIR_IN || tkns == HEREDOC || tkns == APPEND)
		return (1);
	return (0);
}

int	isredirection(t_token *tkns)
{
	if (tkns->token_type == REDIC_OUT || tkns->token_type == REDIR_IN
		|| tkns->token_type == HEREDOC || tkns->token_type == APPEND)
		return (1);
	return (0);
}
