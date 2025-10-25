#include "WinLs.h"
#include <stdio.h>

PWINLS_TARGET CORE_prepare_targets(int argc, SIZE_T options_cnt, char **argv)
{
	WIN32_FIND_DATA ffd;
	HANDLE hFind;
	PWINLS_TARGET targets;
	PWINLS_TARGET current;
	LARGE_INTEGER fileSize;

	targets = NULL;
	while (options_cnt < (SIZE_T)argc)
	{
		hFind = FindFirstFileA(argv[options_cnt], &ffd);
		if (hFind == INVALID_HANDLE_VALUE)
		{
			printf("[!] %s: cannot access '%s': No such file or directory\n", "winls", argv[options_cnt]);
			goto nextelem;
		}

		current = (PWINLS_TARGET)malloc(sizeof(WINLS_TARGET));
		current->name = argv[options_cnt];
		current->owner = "UNKNOWN\n";
		current->size = 0;
		FileTimeToSystemTime((FILETIME *)&ffd.ftLastWriteTime, (LPSYSTEMTIME)&(current->lastWriteTime));
		if (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			//printf("[+] %s is directory\n", argv[options_cnt]);
			current->type = TypeDirectory;
			g_hasdirectories = 1;
		}
		else {
			//printf("[+] %s is a regular file\n", argv[options_cnt]);
			current->type = TypeRegularfile;
			fileSize.LowPart = ffd.nFileSizeLow;
			fileSize.HighPart = ffd.nFileSizeHigh;
			current->size = (SIZE_T)fileSize.QuadPart;
			g_hasfiles = 1;
		}
		current->next = targets;
		targets = current;
	nextelem:
		FindClose(hFind);
		options_cnt++;
	}
	return (targets);
}
