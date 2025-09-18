/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_up_pipes.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabu-shr <rabu-shr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 18:06:21 by jalqam            #+#    #+#             */
/*   Updated: 2025/06/21 11:47:34 by rabu-shr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	clean_fds(t_fork_data *fork_data)
{
	if (fork_data->fd[0] != -1)
		close(fork_data->fd[0]);
	if (fork_data->fd[1] != -1)
		close(fork_data->fd[1]);
	if (fork_data->prev_pipe[0] != -1)
		close(fork_data->prev_pipe[0]);
	if (fork_data->prev_pipe[1] != -1)
		close(fork_data->prev_pipe[1]);
}

int	setup_child_fd_in(t_cmd *cmd, t_fork_data *fork_data)
{
	if (cmd->temp || cmd->infile)
	{
		if (handle_input_redirection(cmd))
			return (1);
	}
	else if (fork_data->index > 0 && fork_data->prev_pipe[0] != -1)
	{
		if (dup2(fork_data->prev_pipe[0], STDIN_FILENO) == -1)
		{
			perror("dup2 pipe input");
			return (1);
		}
		close(fork_data->prev_pipe[0]);
	}
	return (0);
}

static void	handle_path_error(t_cmd *cmd, t_env *env, t_token *tokens)
{
	char	*temp;
	char	*tmp;

	temp = ft_strdup("minishell: ");
	if (!temp)
		cleanup_and_exit(tokens, cmd, env, 1);
	tmp = ft_strjoin(temp, cmd->args[0]);
	free(temp);
	if (!tmp)
		cleanup_and_exit(tokens, cmd, env, 1);
	clean_files(cmd);
	temp = ft_strjoin(tmp, ": command not found\n");
	free(tmp);
	if (!temp)
		cleanup_and_exit(tokens, cmd, env, 1);
	write(2, temp, ft_strlen(temp));
	if (cmd->args[0][0] != '.')
		env->exit_status = 127;
	free(temp);
	cleanup_and_exit(tokens, cmd, env, 127);
}

char	*resolve_and_validate_path(t_cmd *cmd, t_env *env, t_token *tokens)
{
	char	*path;

	if (!cmd->args || !cmd->args[0])
	{
		env->exit_status = 127;
		cleanup_and_exit(tokens, cmd, env, 127);
	}
	path = get_path_from_env(cmd->args[0], env);
	if (!path)
		handle_path_error(cmd, env, tokens);
	return (path);
}

void	check_for_pipe(t_token *token, t_env *env)
{
	while (token)
	{
		if (ft_strcmp(token->value, "|") == 0)
		{
			env->has_pipe = 1;
			break ;
		}
		token = token->next;
	}
}
