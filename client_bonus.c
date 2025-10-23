/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: azghibat <azghibat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:19:46 by azghibat          #+#    #+#             */
/*   Updated: 2025/03/27 16:36:40 by azghibat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_bonus.h"

volatile int	g_received = 0;

void	handle_ack(int sig)
{
	if (sig == SIGUSR1)
		g_received = 1;
	else if (sig == SIGUSR2)
		g_received = 2;
}

void	setup_signal_handlers(void)
{
	struct sigaction	sa;

	sa.sa_handler = handle_ack;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);
	if (sigaction(SIGUSR1, &sa, NULL) == -1
		|| sigaction(SIGUSR2, &sa, NULL) == -1)
	{
		ft_putstr_fd("Error setting up signal handlers\n", 2);
		exit(EXIT_FAILURE);
	}
}

void	send_char(pid_t server_pid, char c)
{
	int	bit;

	bit = 7;
	while (bit >= 0)
	{
		g_received = 0;
		if ((c >> bit) & 1)
			ft_exit_fail(server_pid, SIGUSR2);
		else
			ft_exit_fail(server_pid, SIGUSR1);
		usleep(500);
		bit--;
	}
}

void	send_string(pid_t server_pid, char *str)
{
	while (*str)
		send_char(server_pid, *str++);
	send_char(server_pid, '\0');
	while (g_received != 2)
		usleep(100);
}

int	main(int ac, char **av)
{
	pid_t	server_pid;

	if (ac != 3)
	{
		ft_putstr_fd("try this: ./client_bonus [server_pid] [message]\n", 2);
		return (EXIT_FAILURE);
	}
	server_pid = ft_atoi(av[1]);
	if (server_pid <= 0)
	{
		ft_putstr_fd("Invalid PID\n", 2);
		return (EXIT_FAILURE);
	}
	setup_signal_handlers();
	ft_putstr_fd("sending the message to the server ...\n", 1);
	send_string(server_pid, av[2]);
	ft_putstr_fd("message sent successfully\n", 1);
	return (0);
}
