/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moashraf <moashraf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 16:54:20 by moashraf          #+#    #+#             */
/*   Updated: 2026/03/31 21:06:04 by moashraf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# define _POSIX_C_SOURCE 200809L
# include <signal.h>
# include <unistd.h>
# include <stdlib.h>
# include <sys/types.h>

void	send_char(pid_t pid, unsigned char c);

#endif