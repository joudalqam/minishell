/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabu-shr <rabu-shr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 18:15:26 by jalqam            #+#    #+#             */
/*   Updated: 2025/06/21 12:50:41 by rabu-shr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	define_word(t_token *token)
{
	t_token	*temp;
	int		flag;

	temp = token;
	flag = 1;
	while (temp)
	{
		if (temp->type == WORD)
		{
			if (flag == 1 || flag == PIPE)
				temp->type = COMMAND;
			else if (flag == REDIRECT_IN)
				temp->type = INFILE;
			else if (flag == REDIRECT_OUT || flag == APPEND)
				temp->type = OUTFILE;
			else
				temp->type = ARGS;
			flag = 0;
		}
		else if (temp->type == PIPE || temp->type == REDIRECT_IN
			|| temp->type == REDIRECT_OUT || temp->type == APPEND)
			flag = temp->type;
		temp = temp->next;
	}
}

int	cleanup_temp_and_return(t_cmd *cmd, int ret)
{
	if (cmd->fd_in != -1)
	{
		close(cmd->fd_in);
		cmd->fd_in = -1;
	}
	cleanup_heredoc_files_two(cmd);
	cleanup_temp_file(cmd);
	return (ret);
}

void	finalize_heredoc_open(t_cmd *cmd)
{
	if (cmd->fd_in != -1)
	{
		close(cmd->fd_in);
		cmd->fd_in = -1;
	}
	if (cmd->heredocs)
	{
		cmd->fd_in = open(cmd->heredocs->filename, O_RDONLY);
	}
}

int	finalize_heredoc_signal(t_cmd *cmd, t_env *env, int ret)
{
	if (g_signals_status == 130)
	{
		env->exit_status = g_signals_status;
		g_signals_status = 0;
	}
	ret = cleanup_temp_and_return(cmd, 1);
	if (cmd->fd_in != -1)
	{
		close(cmd->fd_in);
		cmd->fd_in = -1;
	}
	return (ret);
}

int	finalize_heredoc(t_cmd *cmd, t_env *env, int result)
{
	finalize_heredoc_open(cmd);
	if (cmd->heredocs && cmd->fd_in == -1)
		return (cleanup_temp_and_return(cmd, 1));
	if (result || g_signals_status == 130)
		return (finalize_heredoc_signal(cmd, env, 1));
	return (0);
}
