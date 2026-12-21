#include "codexion.h"
#include "tst.h"

tstsuite("parse_args")
{
	char		*argv1[] = {(char *)"./codexion", NULL};
	t_config	config;
	char		*argv2[] = {(char *)"./codexion", (char *)"3", (char *)"500",
				(char *)"200", (char *)"100", (char *)"100", (char *)"2",
				(char *)"50", (char *)"fifo", NULL};

	tstcase("Scheduler enum")
	{
		tstexpect(FIFO == 0, "FIFO is the first scheduler value");
		tstexpect(EDF == 1, "EDF is the second scheduler value");
	}
	tstcase("parse_args rejects a wrong argument count")
	{
		memset(&config, 0, sizeof(config));
		tstexpect(parse_args(1, argv1, &config) == 1,
			"argc != 9 must be rejected");
	}
	tstcase("parse_args accepts the expected argument count")
	{
		memset(&config, 0, sizeof(config));
		tstexpect(parse_args(9, argv2, &config) == 0,
			"placeholder parser accepts 8 arguments");
	}
}
