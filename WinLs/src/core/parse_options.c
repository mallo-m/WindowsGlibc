/*
* Parses option flags only
*
* Returns:
* -1 : Invalid option detected
* \d : How many arguments are to be skipped, as they hold options flags
*/

#include "WinLs.h"
#include "Glibc.h"

SIZE_T CORE_parse_options(int ac, char **av)
{
	int i;
	SIZE_T n;

	i = 1;
	g_flags = LS_MODE_ONE;
	while (i < ac)
	{
		if (drunk_strcmp(av[i], "--") == 0)
			return (i + 1);

		if (*(av[i]) != '-')
			break;
		av[i]++;
		while (*(av[i]) != '\0')
		{
			if ((n = drunk_strrchr("alRrtdG1Ss", *(av[i]))) == (SIZE_T)-1)
			{
				printf("[!] Illegal option: %c\n", *(av[i]));
				return (0);
			}
			g_flags |= (1 << n);
			if (n == LsList)
				g_flags &= ~LS_MODE_ONE;
			if (n == LsOne)
				g_flags &= ~LS_MODE_LIST;
			av[i]++;
		}
		i++;
	}
	return (i);
}
