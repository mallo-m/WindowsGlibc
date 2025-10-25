#include "WinLs.h"
#include <stdio.h>

// Display all file-type targets
void DISPLAY_TARGETS_regular_files(PWINLS_TARGET targets)
{
	DWORD fileAttr;

	while (targets != NULL)
	{
		if (targets->type == TypeRegularfile)
		{
			fileAttr = GetFileAttributesA(targets->name);
			printf(
				"-%c%c%c%c%c%-5s %.2d/%.2d/%.2d %.2d:%.2d	%15lld %s\n",
				(fileAttr & FILE_ATTRIBUTE_ARCHIVE ? 'a' : '-'),
				(fileAttr & FILE_ATTRIBUTE_READONLY ? 'r' : '-'),
				(fileAttr & FILE_ATTRIBUTE_HIDDEN ? 'h' : '-'),
				(fileAttr & FILE_ATTRIBUTE_SYSTEM ? 's' : '-'),
				(fileAttr & FILE_ATTRIBUTE_REPARSE_POINT ? 'l' : '-'),
				"",
				targets->lastWriteTime.wDay, targets->lastWriteTime.wMonth, targets->lastWriteTime.wYear,
				targets->lastWriteTime.wHour, targets->lastWriteTime.wMinute,
				targets->size,
				targets->name
			);
		}
		targets = targets->next;
	}
}

// Display all directory-type targets
void DISPLAY_TARGETS_directories(PWINLS_TARGET targets)
{
	DWORD fileAttr;

	while (targets != NULL)
	{
		if (targets->type == TypeDirectory)
		{
			if (g_flags & LS_MODE_DIRECTORY)
			{
				fileAttr = GetFileAttributesA(targets->name);
				printf(
					"d%c%c%c%c%c%-5s %.2d/%.2d/%.2d %.2d:%.2d	%15s %s\n",
					(fileAttr & FILE_ATTRIBUTE_ARCHIVE ? 'a' : '-'),
					(fileAttr & FILE_ATTRIBUTE_READONLY ? 'r' : '-'),
					(fileAttr & FILE_ATTRIBUTE_HIDDEN ? 'h' : '-'),
					(fileAttr & FILE_ATTRIBUTE_SYSTEM ? 's' : '-'),
					(fileAttr & FILE_ATTRIBUTE_REPARSE_POINT ? 'l' : '-'),
					"",
					targets->lastWriteTime.wDay, targets->lastWriteTime.wMonth, targets->lastWriteTime.wYear,
					targets->lastWriteTime.wHour, targets->lastWriteTime.wMinute,
					"<DIR>",
					targets->name
				);

			}
			else {
				DISPLAY_folder_contents(targets->name);
			}
		}
		targets = targets->next;
	}
}

