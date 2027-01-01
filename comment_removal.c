#include <stdio.h>
#include "comment_removal.h"

int inside_comment = 0;

void remove_comment(char line[])
{
    int i = 0;
    int j = 0;

    while(line[i] != '\0')
    {
        if(inside_comment == 1)
        {
            if(line[i] == '*' && line[i + 1] == '/')
            {
                inside_comment = 0;
                i = i + 2;
            }
            else
            {
                i++;
            }
        }
        else
        {
            if(line[i] == '/' && line[i + 1] == '/')
            {
                break;
            }
            else if(line[i] == '/' && line[i + 1] == '*')
            {
                inside_comment = 1;
                i = i + 2;
            }
            else
            {
                line[j] = line[i];
                i++;
                j++;
            }
        }
    }

    line[j] = '\0';
}
