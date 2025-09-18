/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabu-shr <rabu-shr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 16:14:40 by rabu-shr          #+#    #+#             */
/*   Updated: 2025/06/21 13:06:08 by rabu-shr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	process_execution_redirections(t_token *tokens, t_cmd *cmd, t_env *env)
{
	t_token	*current;
	t_token	*temp;

	current = tokens;
	if (cmd->f == 1)
		return (1);
	while (current)
	{
		if (current->value && is_redirect(current->value))
		{
			temp = current;
			initredirction(temp, cmd, env);
			if (current->next)
				current = current->next->next;
			else
				break ;
		}
		else
			current = current->next;
	}
	if (cmd->fd_in != -1)
		close(cmd->fd_in);
	return (0);
}

int	init_fork(t_fork_data *data)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
		return (1);
	if (pid == 0)
		handle_child_process(data);
	data->cmd->pid = pid;
	return (0);
}

void	execute_child_command(t_cmd *cmd, t_env *env, t_token *tokens)
{
	char	*path;
	char	**envp;
	int		flag;

	if (is_builtin_commands(cmd))
	{
		flag = 0;
		builtin_commands(cmd, env, &flag);
		cleanup_and_exit(tokens, cmd, env, env->exit_status);
	}
	path = resolve_and_validate_path(cmd, env, tokens);
	envp = env_to_array(env);
	if (!envp)
	{
		free(path);
		cleanup_and_exit(tokens, cmd, env, 1);
	}
	execve(path, cmd->args, envp);
	perror("execve");
	free(path);
	ft_free(envp);
	cleanup_and_exit(tokens, cmd, env, 126);
}

int	handle_fork_process(t_fork_data *fork_data, t_cmd *cmd, t_env *env,
		t_token *tokens)
{
	t_pipe_fds	pipes;
	int			error;

	error = init_fork(fork_data);
	if (error)
	{
		pipes.fd[0] = fork_data->fd[0];
		pipes.fd[1] = fork_data->fd[1];
		pipes.prev_pipe[0] = fork_data->prev_pipe[0];
		pipes.prev_pipe[1] = fork_data->prev_pipe[1];
		return (handle_fork_error(cmd, env, tokens, &pipes));
	}
	return (0);
}
