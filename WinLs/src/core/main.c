#include <windows.h>
#include <minwindef.h>
#include <stdio.h>

#include "WinLs.h"
#include "fileapi.h"
#include "handleapi.h"
#include "minwinbase.h"
#include "timezoneapi.h"
#include "winnt.h"

unsigned int g_flags = 0;
unsigned int g_hasdirectories = 0;
unsigned int g_hasfiles = 0;

int main(int argc, char **argv)
{
	SIZE_T options_cnt;
	PWINLS_TARGET targets;

	options_cnt = CORE_parse_options(argc, argv);
	if (options_cnt == 0)
		return (1);
	printf("[+] Parsed %lld arguments, g_flags=0x%x\n", options_cnt, g_flags);
	targets = CORE_prepare_targets(argc, options_cnt, argv);
	if (targets == NULL)
	{
		printf("[!] Unexpected error while preparing targets\n");
		return (1);
	}

	DISPLAY_TARGETS_regular_files(targets);
	if (g_hasfiles && g_hasdirectories && (!(g_flags & LS_MODE_DIRECTORY))) { printf("\n"); }
	DISPLAY_TARGETS_directories(targets);
	
	return (0);
}

