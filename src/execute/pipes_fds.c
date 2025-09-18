/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_fds.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabu-shr <rabu-shr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 12:23:18 by rabu-shr          #+#    #+#             */
/*   Updated: 2025/05/29 12:13:25 by rabu-shr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	setup_pipe(int fd[2], int i, int cmd_count)
{
	if (i < cmd_count - 1)
	{
		if (pipe(fd) == -1)
		{
			perror("Pipe error");
			return (1);
		}
	}
	else
	{
		fd[0] = -1;
		fd[1] = -1;
	}
	return (0);
}

void	close_pipe_fds(int fd[2])
{
	if (fd[0] != -1)
	{
		close(fd[0]);
		fd[0] = -1;
	}
	if (fd[1] != -1)
	{
		close(fd[1]);
		fd[1] = -1;
	}
}

void	close_prev_pipe(int *prev_pipe)
{
	if (prev_pipe[0] != -1)
	{
		close(prev_pipe[0]);
		prev_pipe[0] = -1;
	}
	if (prev_pipe[1] != -1)
	{
		close(prev_pipe[1]);
		prev_pipe[1] = -1;
	}
}

int	handle_fork_error(t_cmd *cmd, t_env *env, t_token *tokens,
		t_pipe_fds *pipes)
{
	close_pipe_fds(pipes->fd);
	close_prev_pipe(pipes->prev_pipe);
	if (cmd->fd_in != -1)
	{
		close(cmd->fd_in);
		cmd->fd_in = -1;
	}
	if (cmd->fd_out != -1)
	{
		close(cmd->fd_out);
		cmd->fd_out = -1;
	}
	if (cmd->args && cmd->args[0])
		free(cmd->args[0]);
	cleanup_and_exit(tokens, cmd, env, 1);
	cmd->error = 1;
	return (1);
}

void	update_pipes(int fd[2], int prev_pipe[2], int is_last)
{
	if (!is_last)
	{
		close_prev_pipe(prev_pipe);
		prev_pipe[0] = fd[0];
		prev_pipe[1] = fd[1];
	}
	else
	{
		close_pipe_fds(fd);
		close_prev_pipe(prev_pipe);
	}
}
