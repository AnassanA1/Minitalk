/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: azghibat <azghibat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:14:54 by azghibat          #+#    #+#             */
/*   Updated: 2025/03/27 16:15:39 by azghibat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	ft_send_signal(pid_t server_pid, int signal)
{
	if (kill(server_pid, signal) == -1)
	{
		ft_putstr_fd("Error sending the signal\n", 2);
		exit(EXIT_FAILURE);
	}
}

void	send_char(pid_t server_pid, char c)
{
	int	bit;

	bit = 7;
	while (bit >= 0)
	{
		if ((c >> bit) & 1)
			ft_send_signal(server_pid, SIGUSR2);
		else
			ft_send_signal(server_pid, SIGUSR1);
		usleep(500);
		bit--;
	}
}

void	send_string(pid_t server_pid, char *str)
{
	while (*str)
		send_char(server_pid, *str++);
	send_char(server_pid, '\0');
}

int	main(int ac, char **av)
{
	pid_t	server_pid;

	if (ac != 3)
	{
		ft_putstr_fd("try this: ./client [server_pid] [message]\n", 2);
		return (EXIT_FAILURE);
	}
	server_pid = ft_atoi(av[1]);
	if (server_pid <= 0)
	{
		ft_putstr_fd("Invalid PID\n", 2);
		return (EXIT_FAILURE);
	}
	ft_putstr_fd("sending the message to the server ...\n", 1);
	send_string(server_pid, av[2]);
	ft_putstr_fd("message sent successfully\n", 1);
	return (0);
}
