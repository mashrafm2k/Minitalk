/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moashraf <moashraf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 16:54:34 by moashraf          #+#    #+#             */
/*   Updated: 2026/03/31 17:00:46 by moashraf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static volatile sig_atomic_t	g_state = 0;

#define ACK_BIT  1
#define DONE_BIT 2

static void	handle_ack(int sig)
{
	if (sig == SIGUSR1)
		g_state |= ACK_BIT;
	else if (sig == SIGUSR2)
		g_state |= DONE_BIT;
}

static pid_t	ft_atoi_pid(const char *str)
{
	pid_t	result;
	int		i;

	result = 0;
	i = 0;
	if (!str[i])
		exit(1);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			exit(1);
		result = result * 10 + (str[i] - '0');
		i++;
	}
	return (result);
}

void	send_char(pid_t pid, unsigned char c)
{
	int			bit;
	sigset_t	mask;
	sigset_t	oldmask;

	sigemptyset(&mask);
	sigaddset(&mask, SIGUSR1);
	sigprocmask(SIG_BLOCK, &mask, &oldmask);
	bit = 7;
	while (bit >= 0)
	{
		g_state &= ~ACK_BIT;
		if ((c >> bit) & 1)
			kill(pid, SIGUSR2);
		else
			kill(pid, SIGUSR1);
		while (!(g_state & ACK_BIT))
			sigsuspend(&oldmask);
		bit--;
	}
	sigprocmask(SIG_SETMASK, &oldmask, NULL);
}

static void	send_message(pid_t pid, const unsigned char *msg)
{
	int	i;

	i = 0;
	while (msg[i])
		send_char(pid, msg[i++]);
	send_char(pid, '\0');
}

int	main(int argc, char **argv)
{
	struct sigaction	sa;
	pid_t				pid;

	if (argc != 3)
		return (1);
	sa.sa_handler = handle_ack;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	pid = ft_atoi_pid(argv[1]);
	if (kill(pid, 0) == -1)
	{
		write(2, "Error: Invalid PID\n", 19);
		return (1);
	}
	send_message(pid, (unsigned char *)argv[2]);
	while (!(g_state & DONE_BIT))
		pause();
	write(1, "Message received by server\n", 27);
	return (0);
}
