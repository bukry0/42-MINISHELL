/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bcili <bcili@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 03:21:03 by bcili             #+#    #+#             */
/*   Updated: 2025/08/31 03:24:07 by bcili            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	close_target_file(int *target_file)
{
	if (*target_file > 1)
	{
		if (close(*target_file) == -1)
			printf("Error while attempting to close a file\n");
	}
	return (0);
}

static int	assign_target_file(t_cmddat *cmd_struct, int redir_index,
	int **target_file)
{
	int	type;

	type = get_type(cmd_struct->parsed_command[redir_index]);
	if (type == 1)
		*target_file = &(cmd_struct->infile);
	else if (type == 3 || type == 4)
		*target_file = &(cmd_struct->outfile);
	else
		return (1);
	return (0);
}

int	open_file(t_cmddat *cmd_struct, int redir_index,
	int open_flags, int permission_mode)
{
	int		*target_file;
	char	*filename;

	if (assign_target_file(cmd_struct, redir_index, &target_file))
		return (1);
	close_target_file(target_file);
	filename = cmd_struct->parsed_command[redir_index + 1];
	if (!filename)
		return (syntax_error(NULL, filename), 1);
	if (permission_mode != 0)
		*target_file = open(filename, open_flags, permission_mode);
	else
		*target_file = open(filename, open_flags);
	if (*target_file == -1)
	{
		g_exitstatus = 1;
		return (print_err_msg(filename, "No such file or directory"), 1);
	}
	return (0);
}
