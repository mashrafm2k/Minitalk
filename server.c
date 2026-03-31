/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moashraf <moashraf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 16:54:57 by moashraf          #+#    #+#             */
/*   Updated: 2026/03/31 17:01:45 by moashraf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static void	print_pid(void)
{
	char	buffer[12];
	pid_t	pid;
	int		i;

	pid = getpid();
	i = 10;
	buffer[11] = '\n';
	buffer[10] = '\0';
	if (pid == 0)
		buffer[i--] = '0';
	while (pid > 0)
	{
		buffer[i--] = (pid % 10) + '0';
		pid /= 10;
	}
	write(1, "Server PID: ", 12);
	write(1, &buffer[i + 1], 11 - i);
}

static void	reset_state(unsigned char *c, int *bit, pid_t *client_pid,
			pid_t new_pid)
{
	*client_pid = new_pid;
	*bit = 0;
	*c = 0;
}

static void	handle_signal(int sig, siginfo_t *info, void *context)
{
	static unsigned char	c;
	static int				bit;
	static pid_t			client_pid;

	(void)context;
	if (client_pid != info->si_pid)
		reset_state(&c, &bit, &client_pid, info->si_pid);
	if (sig == SIGUSR2)
		c |= (1 << (7 - bit));
	bit++;
	if (bit == 8)
	{
		if (c == '\0')
		{
			write(1, "\n", 1);
			kill(client_pid, SIGUSR2);
		}
		else
			write(1, &c, 1);
		bit = 0;
		c = 0;
	}
	kill(client_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	sa;

	print_pid();
	sa.sa_sigaction = handle_signal;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_SIGINFO;
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	while (1)
		pause();
	return (0);
}
