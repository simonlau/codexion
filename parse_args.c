/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: simonlau <simonlau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 14:34:35 by simonlau          #+#    #+#             */
/*   Updated: 2026/12/21 14:55:01 by simonlau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Placeholder implementation.
** TODO: validate every argument (positive integers, fifo or edf).
*/

static void	print_usage(const char *program)
{
	const char	*msg;

	msg = "fill in the proper parameters";
	fprintf(stderr, msg, program);
}

static int	parse_positive_int(const char *int_val)
{
	int	val;

	val = atoi(int_val);
	return (val);
}

static int	parse_positive_long(const char *long_val)
{
	long	val;

	val = atoi(long_val);
	return (val);
}

static int	parse_scheduler(const char *scheduler_val)
{
	(void)(scheduler_val);
	return (FIFO);
}

int	parse_args(int argc, char **argv, t_config *config)
{
	(void)argv;
	(void)config;
	if (argc != 9)
	{
		print_usage(argv[0]);
		return (false);
	}
	config->number_of_coders = parse_positive_int(argv[1]);
	config->time_to_burnout = parse_positive_long(argv[2]);
	config->time_to_compile = parse_positive_long(argv[3]);
	config->time_to_debug = parse_positive_long(argv[4]);
	config->time_to_refactor = parse_positive_long(argv[5]);
	config->number_of_compiles_required = parse_positive_int(argv[6]);
	config->dongle_cooldown = parse_positive_long(argv[7]);
	config->scheduler = parse_scheduler(argv[8]);
	return (true);
}
