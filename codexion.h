#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>

typedef enum
{
	false,
	true
}				e_bool;

typedef enum e_scheduler
{
	FIFO,
	EDF
}				t_scheduler;

typedef struct s_config
{
	int			number_of_coders;
	long		time_to_burnout;
	long		time_to_compile;
	long		time_to_debug;
	long		time_to_refactor;
	int			number_of_compiles_required;
	long		dongle_cooldown;
	t_scheduler	scheduler;
}				t_config;

int				parse_args(int argc, char **argv, t_config *config);
int				run_simulation(t_config *config);

#endif
