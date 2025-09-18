/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_cmd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabu-shr <rabu-shr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 14:20:20 by rabu-shr          #+#    #+#             */
/*   Updated: 2025/06/20 18:56:00 by rabu-shr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*process_first_arg(t_token *token, t_env *env)
{
	char	*processed_value;

	processed_value = NULL;
	expander_main(token, env);
	processed_value = ft_strdup(token->value);
	if (!processed_value)
		return (NULL);
	return (processed_value);
}

char	*process_non_first_arg(t_token *token)
{
	char	*processed_value;

	processed_value = NULL;
	if (ft_strchr(token->value, '\'') && ft_strchr(token->value, '"'))
	{
		processed_value = handle_mixed_quotes(token);
		if (!processed_value)
			return (NULL);
	}
	else
	{
		processed_value = ft_strdup(token->value);
		if (!processed_value)
			return (NULL);
	}
	return (processed_value);
}

void	cleanup_heredoc_files(t_cmd *cmd)
{
	t_heredoc	*current;
	t_heredoc	*next;

	if (cmd->fd_in != -1)
	{
		close(cmd->fd_in);
		cmd->fd_in = -1;
	}
	current = cmd->heredocs;
	while (current)
	{
		next = current->next;
		if (access(current->filename, F_OK) == 0)
			unlink(current->filename);
		free(current->filename);
		free(current->delimiter);
		free(current);
		current = next;
	}
	cmd->heredocs = NULL;
}

int	open_heredoc_fd(t_cmd *cmd)
{
	t_heredoc	*current;

	if (cmd->fd_in != -1)
	{
		close(cmd->fd_in);
		cmd->fd_in = -1;
	}
	current = cmd->heredocs;
	if (current)
	{
		cmd->fd_in = open(current->filename, O_RDONLY);
		if (cmd->fd_in == -1)
			return (cleanup_temp_and_return(cmd, 1));
	}
	return (0);
}
