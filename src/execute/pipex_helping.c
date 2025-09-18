/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_helping.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabu-shr <rabu-shr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 15:59:47 by jalqam            #+#    #+#             */
/*   Updated: 2025/06/21 13:06:27 by rabu-shr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	handle_wait_status(t_env *env, int status)
{
	if (WIFEXITED(status))
		env->exit_status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
		env->exit_status = WTERMSIG(status) + 128;
	else
		env->exit_status = 1;
	return (0);
}

int	setup_child_fds(t_cmd *cmd, t_fork_data *fork_data)
{
	if (fork_data->cmd && fork_data->cmd->cmd_count > 1)
		close_other_fds(fork_data->cmd, cmd);
	if (setup_child_fd_in(cmd, fork_data))
		return (1);
	if (cmd->fd_out != -1)
	{
		if (dup2(cmd->fd_out, STDOUT_FILENO) == -1)
		{
			perror("dup2 output redirection");
			return (1);
		}
		close(cmd->fd_out);
	}
	else if (fork_data->index < cmd->cmd_count - 1 && fork_data->fd[1] != -1)
	{
		if (dup2(fork_data->fd[1], STDOUT_FILENO) == -1)
		{
			perror("dup2 pipe output");
			return (1);
		}
		close(fork_data->fd[1]);
	}
	clean_fds(fork_data);
	return (0);
}

int	initialize_fork_data(t_fork_data *fork_data, t_cmd *cmd, t_env *env,
		t_token *tokens)
{
	fork_data->fd[0] = -1;
	fork_data->fd[1] = -1;
	if (setup_pipe(fork_data->fd, fork_data->index, cmd->cmd_count))
	{
		close_prev_pipe(fork_data->prev_pipe);
		cleanup_and_exit(tokens, cmd, env, 1);
		return (1);
	}
	fork_data->cmd = cmd;
	fork_data->env = env;
	fork_data->tokens = tokens;
	return (0);
}

int	execute_commands_pip(t_cmd *cmd, t_env *env, t_token *tokens,
		int prev_pipe[2])
{
	t_cmd		*temp;
	t_fork_data	fork_data;

	fork_data.index = 0;
	fork_data.prev_pipe = prev_pipe;
	temp = cmd;
	while (fork_data.index < cmd->cmd_count && temp)
	{
		if (initialize_fork_data(&fork_data, temp, env, tokens))
			return (1);
		if (handle_fork_process(&fork_data, cmd, env, tokens))
			return (1);
		if (fork_data.index > 0)
			close_prev_pipe(prev_pipe);
		update_pipes(fork_data.fd, prev_pipe, fork_data.index == cmd->cmd_count
			- 1);
		temp = temp->next;
		fork_data.index++;
	}
	return (fork_data.index);
}

int	get_cmd_execution(t_cmd *cmd, t_env *env, t_token *tokens)
{
	int	prev_pipe[2];
	int	i;
	int	status;

	prev_pipe[0] = -1;
	prev_pipe[1] = -1;
	if (!cmd)
		return (1);
	i = execute_commands_pip(cmd, env, tokens, prev_pipe);
	if (i <= 0)
		return (1);
	signal_handler(3);
	while (i-- > 0)
		waitpid(-1, &status, 0);
	handle_wait_status(env, status);
	cleanup_heredocs(cmd);
	return (env->exit_status);
}
