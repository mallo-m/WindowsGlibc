#ifndef GLIBC_H
# define GLIBC_H

# include <windows.h>
# include <stdio.h>
# include <stdint.h>
# include <string.h>
# include <stdlib.h>

const int drunk_strcmp(const char* s1, const char* s2);
SIZE_T drunk_strrchr(const char *s, int c);
const char* drunk_strcpy(char* dest, const char* src);
const char* drunk_strcat(char* dest, const char* src);

#endif

