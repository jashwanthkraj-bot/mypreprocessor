#include <stdio.h>
#include <string.h>
#include "file_inclusion.h"

int get_include_filename(char line[], char filename[])
{
    char *start;
    char *end;
    int length;

    start = strchr(line, '"');

    if(start == NULL)
        start = strchr(line, '<');

    if(start == NULL)
        return 0;

    if(*start == '"')
        end = strchr(start + 1, '"');
    else
        end = strchr(start + 1, '>');

    if(end == NULL)
        return 0;

    length = end - start - 1;

    strncpy(filename, start + 1, length);
    filename[length] = '\0';

    return 1;
}
