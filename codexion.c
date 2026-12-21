/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: simonlau <simonlau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 14:34:25 by simonlau          #+#    #+#             */
/*   Updated: 2026/12/21 14:34:26 by simonlau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_config	config;

	memset(&config, 0, sizeof(config));
	if (parse_args(argc, argv, &config))
		return (EXIT_SUCCESS);
	return (run_simulation(&config));
}
