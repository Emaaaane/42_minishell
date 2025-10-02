/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_variable.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 20:27:50 by hacharka          #+#    #+#             */
/*   Updated: 2025/07/03 20:42:32 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	should_expand(t_token *data)
{
	if (data->q_type == SINGLE)
		return (0);
	else if (ft_strchr(data->value, '$'))
		return (1);
	return (0);
}
int	invalide_variable(char *str)
{
	int	i;

	if (!str || (!ft_isalpha(str[0]) && str[0] != '_' && str[0] != '$'))
		return (1);
	i = 1;
	while (str[i] && str[i] != '=')
	{
		if (str[i] == '+' && str[i + 1] == '=')
			i++;
		else if (!ft_isalpha(str[i]) && !ft_isdigit(str[i]) && str[i] != '_')
			return (1);
		else
			i++;
	}
	return (0);
}

char	*ft_strjoin_free(char *s1, char *s2)
{
	char	*ret;

	ret = ft_strjoin(s1, s2);
	free(s1);
	free(s2);
	return (ret);
}
char	*set_the_rest(char *str, int i, char *ret)
{
	char	*val;
	char	*tmp;

	val = malloc(2);
	val[0] = str[i];
	val[1] = '\0';
	tmp = ft_strjoin_free(ret, val);
	return tmp;
}

char *expand_var(char *str, t_env *env)
{
	char	*ret;
	int		i;

	ret = ft_strdup("");
	i = 0;
	while (str[i])
	{
		if (str[i] == '$')
		{
			if (str[i] == '$' &&  str[i + 1] && str[i + 1] == '?')
				i = exit_status(i, &ret);
			else if (str[i] == '$' &&  str[i + 1] && (ft_isalnum(str[i + 1]) || str[i + 1] == '_'))
				i = variable_expansion(str, i, &ret, env);
			else
				i++;
		}
		else
		{
			ret = set_the_rest(str, i, ret);
			i++;
		}
	}
	return ret;
}
