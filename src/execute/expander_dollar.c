/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_dollar.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabu-shr <rabu-shr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 13:11:26 by rabu-shr          #+#    #+#             */
/*   Updated: 2025/06/21 13:05:55 by rabu-shr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	init_expander(t_expander *s, t_token *token)
{
	s->in_squotes = 0;
	s->in_dquotes = 0;
	s->result = ft_strdup("");
	if (!s->result)
		return (0);
	s->str = token->value;
	s->i = 0;
	return (1);
}

static char	*handle_char_expansion(t_expander *s)
{
	s->temp = s->result;
	s->result = ft_strjoin_char(s->result, s->str[s->i++]);
	free(s->temp);
	if (!s->result)
		return (NULL);
	return (s->result);
}

static char	*process_expansions(t_expander *s, t_env *env)
{
	int	ret;

	ret = 0;
	while (s->str[s->i])
	{
		if ((s->str[s->i] == '\'' && !s->in_dquotes) || (s->str[s->i] == '"'
				&& !s->in_squotes))
		{
			handle_quotes_sec(s);
			continue ;
		}
		ret = handle_dollar_expansion(s, env);
		if (ret == 1)
			continue ;
		else if (ret == -1)
			return (NULL);
		if (!handle_char_expansion(s))
			return (NULL);
	}
	return (s->result);
}

char	*handle_dollar_expander(t_token *token, t_env *env)
{
	t_expander	s;

	if (!init_expander(&s, token))
		return (NULL);
	return (process_expansions(&s, env));
}
