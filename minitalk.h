/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: azghibat <azghibat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:12:31 by azghibat          #+#    #+#             */
/*   Updated: 2025/03/27 15:40:18 by azghibat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# include <signal.h>
# include <unistd.h>
# include <stdlib.h>
# include <limits.h>

void	signal_handler(int sig, siginfo_t *info, void *context);
void	setup_signal_handler(void);
void	ft_putnbr_fd(int n, int fd);
void	ft_putstr_fd(char *s, int fd);
int		ft_atoi(const char *str);
void	send_char(pid_t server_pid, char c);
void	send_string(pid_t server_pid, char *str);
void	ft_send_signal(pid_t server_pid, int signal);

#endif