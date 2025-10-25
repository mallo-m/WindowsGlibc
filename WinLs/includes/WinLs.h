#ifndef WIN_LS_H
# define WIN_LS_H

# include <windows.h>
# include <minwinbase.h>

enum LsOptions
{
	LsAll = 0,
	LsList = 1,
	LsRecurse = 2,
	LsReverse = 3,
	LsTimesort = 4,
	LsDirectory = 5,
	LsOne = 6,
	LsSizeSort = 7,
	LsHumanreadable = 8
};

# define LS_MODE_ALL (1UL<<LsAll)
# define LS_MODE_LIST (1UL<<LsList)
# define LS_MODE_RECURSE (1UL<<LsRecurse)
# define LS_MODE_REVERSE (1UL<<LsReverse)
# define LS_MODE_TIMESORT (1UL<<LsTimesort)
# define LS_MODE_DIRECTORY (1UL<<LsDirectory)
# define LS_MODE_ONE (1UL<<LsOne)
# define LS_SIZESORT (1UL<<LsSizeSort)
# define LS_HUMAN (1UL<<LsHumanReadable)

enum WinLsFiletype
{
	TypeRegularfile = 0,
	TypeDirectory = 1
};

typedef struct _WINLS_TARGET
{
	char *name;
	char *owner;
	enum WinLsFiletype type;
	SIZE_T size;
	SYSTEMTIME lastWriteTime;
	struct _WINLS_TARGET *next;
} WINLS_TARGET, *PWINLS_TARGET;

SIZE_T CORE_parse_options(int ac, char **av);
PWINLS_TARGET CORE_prepare_targets(int argc, SIZE_T options_cnt, char **argv);

void DISPLAY_TARGETS_regular_files(PWINLS_TARGET targets);
void DISPLAY_TARGETS_directories(PWINLS_TARGET targets);
void DISPLAY_folder_contents(char *folder_path);

extern unsigned int g_flags;
extern unsigned int g_hasdirectories;
extern unsigned int g_hasfiles;

#endif

