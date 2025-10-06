/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 18:33:38 by imel-haj          #+#    #+#             */
/*   Updated: 2025/10/04 19:06:33 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	builtin_env(t_cmnd *cmd, t_env *list_env)
{
	t_env	*tmp;

	(void)cmd;
	tmp = list_env;
	while (tmp != NULL)
	{
		if (tmp->value != NULL && tmp->exported == 1)
			printf("%s=%s\n", tmp->key, tmp->value);
		tmp = tmp->next;
	}
	return (0);
}
