/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper_functions.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 16:21:24 by hacharka          #+#    #+#             */
/*   Updated: 2025/09/29 20:27:29 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	exit_status(int i, char **ret)
{
	char	*tmp;
	char	*new_ret;

	// tmp = ft_itoa(g_exit_status);
	tmp = NULL;
	new_ret = ft_strjoin_free(*ret, tmp);
	*ret = new_ret;
	i += 2;
	return (i);
}

char	*search_in_env(t_env *env, char	*value)
{
	t_env	*tmp;
	char	*replace;

	replace = NULL;
	tmp = env;
	while (tmp)
	{
		if (ft_strcmp(value, tmp->key) == 0)
		{
			replace = ft_strdup(tmp->value);
			break ;
		}
		tmp = tmp->next;
	}
	if (!replace)
		replace = ft_strdup("");
	return (replace);
}

char	*replace_value(char *str, int *i, t_env *env)
{
	char	*key;
	char	*val;
	int		start;
	int		len;

	len = 0;
	start = *i;
	while (str[start + len] && (ft_isalnum(str[start + len]) || str[start + len] == '_'))
		len++;
	if (len == 0)
		return ft_strdup(""); 
	key = ft_substr(str, start, len);
	val = search_in_env(env, key); 
	*i += len;
	free(key);
	return val;
}

int	variable_expansion(char *str, int i, char **ret, t_env *env)
{
	char	*tmp;
	char	*new_ret;
	
	i++;
	tmp = replace_value(str, &i, env);
	if (tmp)
	{
		new_ret = ft_strjoin_free(*ret, tmp);
		*ret = new_ret;
	}
	return (i);
}
