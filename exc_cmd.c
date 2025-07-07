/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exc_cmd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoakouh <ayoakouh@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/20 21:21:52 by ayoakouh          #+#    #+#             */
/*   Updated: 2025/07/03 10:24:07 by ayoakouh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_absolute_path(t_cmd *cmd, char **help, int flag)
{
	if (flag == 1)
	{
		fork_to_child(cmd, help);
	}
	else
	{
		check_directory(cmd);
		if (access(cmd->args[0], X_OK) == 0)
		{
			execve(cmd->args[0], cmd->args, help);
			cmd->data.exit_status = get_or_set(SET, 0);
		}
		else
			ft_print_error(cmd, 0);
	}
}

int	check_access(t_cmd *cmd, char *helper, char **env_array)
{
	struct stat	err;

	if (access(helper, F_OK) == 0)
	{
		if (!stat(cmd->args[0], &err))
		{
			if (S_ISDIR(err.st_mode))
				return (1);
		}
		if ((access(helper, X_OK) != -1))
			execve(helper, cmd->args, env_array);
		else
			ft_print_error(cmd, 0);
	}
	return (0);
}

void	ft_execute_path_command(t_cmd *cmd, char **env_array, char **split_path)
{
	char	*tmp;
	char	*helper;
	int		i;

	i = -1;
	while (split_path[++i])
	{
		tmp = ft_strjoin(split_path[i], "/");
		helper = ft_strjoin(tmp, cmd->args[0]);
		free(tmp);
		if (!helper)
		{
			free(tmp);
			continue ;
		}
		if (check_access(cmd, helper, env_array) == 1)
			continue ;
		free(helper);
	}
	ft_free_split(split_path);
	write_error(cmd);
}

void	handle_child(t_cmd *cmd, t_env *env_list, char *env[])
{
	char	*path;
	char	**split_path;

	restart_setting_term();
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	path = check_path(&env_list);
	if (!path || !*path)
	{
		if_path_null(&cmd, env);
		return ;
	}
	else
	{
		split_path = ft_split(path, ':');
		if (!split_path)
			return ;
		check_is_derctory(cmd, path);
		ft_execute_path_command(cmd, env, split_path);
		ft_free_split(split_path);
	}
}

void	ft_excute_commands(t_cmd *cmd, t_env **env_list, int flag)
{
	char	**env_doble;
	pid_t	child_pid;

	signal(SIGINT, SIG_IGN);
	if (!cmd->args || !cmd->args[0])
		return ;
	env_doble = convert_env_list(env_list);
	if (ft_strchr(cmd->args[0], '/'))
	{
		handle_absolute_path(cmd, env_doble, flag);
		free_split_str(env_doble);
		return ;
	}
	if (flag == 1)
	{
		child_pid = fork();
		if (child_pid == 0)
			handle_child(cmd, *env_list, env_doble);
		else if (child_pid > 0)
			wait_for_children(cmd, child_pid);
	}
	else
		handle_child(cmd, *env_list, env_doble);
	free_split_str(env_doble);
}
