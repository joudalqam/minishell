/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_execute.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabu-shr <rabu-shr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 13:08:40 by rabu-shr          #+#    #+#             */
/*   Updated: 2025/06/18 15:23:31 by rabu-shr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	cleanup_and_force_exit(t_cmd *cmds, t_env *env, t_token *token,
		int exit_code)
{
	if (env->pwd)
		free(env->pwd);
	free_tokens(token);
	free_commands(cmds);
	free_env_list(env);
	exit(exit_code);
}

static void	handle_numeric_error(t_cmd *cmds, t_env *env, t_token *token)
{
	ft_putstr_fd("minishell: exit: ", STDERR_FILENO);
	ft_putstr_fd(cmds->args[1], STDERR_FILENO);
	ft_putendl_fd(": numeric argument required", STDERR_FILENO);
	cleanup_and_force_exit(cmds, env, token, 2);
}

void	exit_command(t_cmd *cmds, t_env *env, t_token *token)
{
	int	exit_code;

	ft_putendl_fd("exit", STDOUT_FILENO);
	exit_code = env->exit_status;
	if (cmds->args[1])
	{
		if (!ft_isnumeric(cmds->args[1]))
			handle_numeric_error(cmds, env, token);
		if (cmds->args[2])
		{
			ft_putendl_fd("minishell: exit: too many arguments", STDERR_FILENO);
			env->exit_status = 1;
			return ;
		}
		exit_code = ft_atoi(cmds->args[1]);
	}
	cleanup_and_force_exit(cmds, env, token, exit_code);
}
