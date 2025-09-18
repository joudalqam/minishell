/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_execution.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabu-shr <rabu-shr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 17:45:30 by rabu-shr          #+#    #+#             */
/*   Updated: 2025/06/18 14:45:02 by rabu-shr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	cleanup_heredocs(t_cmd *temp)
{
	while (temp)
	{
		if (temp->flag_heredoc && temp->temp)
		{
			if (temp->fd_in != -1)
				close(temp->fd_in);
			unlink(temp->temp);
			free(temp->temp);
			temp->temp = NULL;
		}
		temp = temp->next;
	}
}

void	wait_for_children(int count)
{
	while (count-- > 0)
		waitpid(-1, NULL, 0);
}

void	cleanup_resources(t_env *env, t_token *tokens, t_cmd *cmd)
{
	if (env->pwd)
		free(env->pwd);
	if (env)
		free_env_list(env);
	if (tokens)
		free_tokens(tokens);
	if (cmd)
		free_commands(cmd);
	exit(1);
}

int	open_input_file(t_cmd *cmd)
{
	if (!cmd->infile)
		return (0);
	cmd->fd_in = open(cmd->infile, O_RDONLY);
	if (cmd->fd_in == -1)
	{
		perror(cmd->infile);
		return (1);
	}
	return (0);
}

int	setup_input_redirection(t_cmd *cmd)
{
	if (cmd->fd_in == -1)
		return (0);
	if (dup2(cmd->fd_in, STDIN_FILENO) == -1)
	{
		perror("dup2");
		close(cmd->fd_in);
		cmd->fd_in = -1;
		return (1);
	}
	close(cmd->fd_in);
	cmd->fd_in = -1;
	return (0);
}
