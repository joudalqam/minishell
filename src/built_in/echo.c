/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabu-shr <rabu-shr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/06 14:35:05 by jalqam            #+#    #+#             */
/*   Updated: 2025/05/30 18:46:25 by rabu-shr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	valid_echo_arg(char *arg)
{
	int	j;

	j = 1;
	if (arg[0] != '-')
		return (0);
	while (arg[j] == 'e' || arg[j] == 'E' || arg[j] == 'n')
		j++;
	return (arg[j] == '\0');
}

void	echo_command(t_cmd *cmds, t_env *env)
{
	int	i;
	int	no_newline;

	if (!cmds || !cmds->args)
		return ;
	i = 1;
	no_newline = 0;
	while (cmds->args[i] && valid_echo_arg(cmds->args[i]))
	{
		no_newline = 1;
		i++;
	}
	while (cmds->args[i])
	{
		ft_putstr_fd(cmds->args[i], STDOUT_FILENO);
		if (cmds->args[i + 1])
			ft_putchar_fd(' ', STDOUT_FILENO);
		i++;
	}
	if (!no_newline)
		ft_putchar_fd('\n', STDOUT_FILENO);
	env->exit_status = 0;
}
