/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: azghibat <azghibat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:17:51 by azghibat          #+#    #+#             */
/*   Updated: 2025/03/21 09:18:38 by azghibat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static void	process_signal(int sig, int *character)
{
	if (sig == SIGUSR1)
		*character = (*character << 1);
	else if (sig == SIGUSR2)
		*character = (*character << 1) | 1;
}

static void	handle_complete_char(int *bit, int *character)
{
	if (*character == 0)
		ft_putstr_fd("\n", 1);
	else
		write(1, character, 1);
	*bit = 0;
	*character = 0;
}

void	signal_handler(int sig, siginfo_t *info, void *context)
{
	static int	bit;
	static int	character;

	(void)info;
	(void)context;
	process_signal(sig, &character);
	bit++;
	if (bit == 8)
		handle_complete_char(&bit, &character);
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
