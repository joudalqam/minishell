/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoce_processer.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabu-shr <rabu-shr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 13:39:42 by rabu-shr          #+#    #+#             */
/*   Updated: 2025/06/21 13:05:11 by rabu-shr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	write_heredoc_line(int fd, char *buffer, int quoted, t_env *env)
{
	if (!quoted)
		write_heredoc_expanded(fd, buffer, NULL, env);
	else
	{
		write(fd, buffer, ft_strlen(buffer));
		write(fd, "\n", 1);
	}
	free(buffer);
}

int	check_heredoc_exit(char *buffer, t_env *env)
{
	if (!buffer || g_signals_status == 130)
	{
		if (buffer)
			free(buffer);
		env->exit_status = 130;
		env->reset_flag = 1;
		dup2(STDOUT_FILENO, STDIN_FILENO);
		return (1);
	}
	return (0);
}

void	cleanup_heredoc_files_two(t_cmd *cmd)
{
	t_heredoc	*current;
	t_heredoc	*next;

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

void	cleanup_temp_file(t_cmd *cmd)
{
	if (cmd->temp)
	{
		free(cmd->temp);
		cmd->temp = NULL;
	}
}
