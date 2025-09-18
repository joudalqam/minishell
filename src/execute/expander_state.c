/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_state.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabu-shr <rabu-shr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 18:04:49 by jalqam            #+#    #+#             */
/*   Updated: 2025/06/21 13:04:46 by rabu-shr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	*handle_dollar_param_zero(int *i)
{
	(*i)++;
	return (ft_strdup("minishell"));
}

static char	*handle_dollar_param_digits(char *str, int *i)
{
	int	start;

	(*i)++;
	start = *i;
	while (str[*i] && ft_isdigit(str[*i]))
		(*i)++;
	return (ft_substr(str, start, *i - start));
}

char	*handle_dollar_param(char *str, int *i)
{
	int	len;

	len = ft_strlen(str);
	if (*i < len && str[*i] == '$' && str[*i + 1])
	{
		(*i)++;
		if (str[*i] == '\0')
			return (NULL);
		if (str[*i] == '0')
			return (handle_dollar_param_zero(i));
		if (str[*i] && str[*i + 1] && ft_isdigit(str[*i + 1]))
			return (handle_dollar_param_digits(str, i));
		(*i)--;
	}
	return (NULL);
}

void	handle_child_builtin(t_fork_data *data)
{
	if (is_builtin_commands(data->cmd))
	{
		if (data->cmd->infile)
			data->cmd->fd_in = open(data->cmd->infile, O_RDONLY);
		handle_builtin_execution(data->cmd, data->env, data->tokens);
		cleanup_and_exit(data->tokens, data->cmd,
			data->env, data->env->exit_status);
	}
}

void	handle_child_process(t_fork_data *data)
{
	signal_handler(1);
	if (process_execution_redirections(data->tokens, data->cmd, data->env))
	{
		clean_fds(data);
		cleanup_and_exit(data->tokens, data->cmd, data->env, 1);
	}
	if (setup_child_fds(data->cmd, data))
		cleanup_and_exit(data->tokens, data->cmd, data->env, 1);
	handle_child_builtin(data);
	execute_child_command(data->cmd, data->env, data->tokens);
}
