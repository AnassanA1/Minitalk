/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: azghibat <azghibat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:20:33 by azghibat          #+#    #+#             */
/*   Updated: 2025/03/27 16:15:04 by azghibat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_bonus.h"

static void	process_signal(int sig, int *character)
{
	if (sig == SIGUSR1)
		*character = (*character << 1);
	else if (sig == SIGUSR2)
		*character = (*character << 1) | 1;
}

static void	handle_complete_char(int *bit, int *character, pid_t *client_pid)
{
	if (*character == 0)
	{
		ft_putstr_fd("\n", 1);
		kill(*client_pid, SIGUSR2);
		*client_pid = 0;
	}
	else
		write(1, character, 1);
	*bit = 0;
	*character = 0;
}

void	signal_handler(int sig, siginfo_t *info, void *context)
{
	static int		bit;
	static int		character;
	static pid_t	client_pid;

	(void)context;
	if (client_pid == 0)
		client_pid = info->si_pid;
	process_signal(sig, &character);
	bit++;
	if (bit == 8)
		handle_complete_char(&bit, &character, &client_pid);
	if (client_pid != 0)
		kill(info->si_pid, SIGUSR1);
}

void	setup_signal_handler(void)
{
	struct sigaction	sa;

	sa.sa_sigaction = signal_handler;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	if (sigaction(SIGUSR1, &sa, NULL) == -1
		|| sigaction(SIGUSR2, &sa, NULL) == -1)
	{
		ft_putstr_fd("Error setting up signal handler\n", 2);
		exit(EXIT_FAILURE);
	}
}

int	main(void)
{
	ft_putstr_fd("Server PID: ", 1);
	ft_putnbr_fd(getpid(), 1);
	ft_putstr_fd("\n", 1);
	setup_signal_handler();
	while (1)
		pause();
	return (0);
}
