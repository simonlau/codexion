#include "codexion.h"

int	main(int argc, char **argv)
{
	t_config	config;

	memset(&config, 0, sizeof(config));
	if (parse_args(argc, argv, &config))
		return (1);
	return (run_simulation(&config));
}
