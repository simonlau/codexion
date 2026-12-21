#include "codexion.h"

/*
** Placeholder implementation.
** TODO: validate every argument (positive integers, fifo or edf).
*/

static void	print_usage(const char *program)
{
	fprintf(stderr,
			"Usage: %s number_of_coders time_to_burnout "
			"time_to_compile time_to_debug time_to_refactor "
			"number_of_compiles_required dongle_cooldown scheduler (fifo|edf)\n",
			program);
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
	return (true);
}
