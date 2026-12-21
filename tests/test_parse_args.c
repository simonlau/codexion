#include "codexion.h"
#include "tst.h"

tstsuite("parse_args")
{
	t_config	config;
	char		*argv2[] = {(char *)"./codexion", (char *)"3", (char *)"500",
				(char *)"200", (char *)"100", (char *)"150", (char *)"2",
				(char *)"50", (char *)"fifo", NULL};
	char		*argv1[] = {(char *)"./codexion", NULL};

	tstcase("Scheduler enum")
	{
		tstexpect(FIFO == 0, "FIFO is the first scheduler value");
		tstexpect(EDF == 1, "EDF is the second scheduler value");
	}
	tstcase("parse_args rejects a wrong argument count")
	{
		tstsection("rejects wrong count")
		{
			memset(&config, 0, sizeof(config));
			tstexpect(parse_args(1, argv1, &config) == false,
				"argc != 9 must be rejected");
		}
		tstsection("accepts the expected argument count")
		{
			memset(&config, 0, sizeof(config));
			tstexpect(parse_args(9, argv2, &config) == true,
				"placeholder parser accepts 8 arguments");
			tstexpect(config.number_of_coders == 3, "actual: %d",
				config.number_of_coders);
			tstexpect(config.time_to_burnout == 500, "actual: %ld",
				config.time_to_burnout);
			tstexpect(config.time_to_compile == 200, "actual: %ld",
				config.time_to_compile);
			tstexpect(config.time_to_debug == 100, "actual: %ld",
				config.time_to_debug);
			tstexpect(config.time_to_refactor == 150, "actual: %ld",
				config.time_to_refactor);
			tstexpect(config.number_of_compiles_required == 2, "actual: %d",
				config.number_of_compiles_required);
			tstexpect(config.dongle_cooldown == 50, "actual: %ld",
				config.dongle_cooldown);
			tstexpect(config.scheduler == FIFO, "actual: %u", config.scheduler);
		}
	}
}
