#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "macro_handler.h"

struct Macro macros[MAX_MACROS];
int macro_count = 0;

void define_macro(char line[])
{
    char name[50];
    char argument[50];
    char value[100];
    char *p;
    int i = 0;

    p = line + 7;

    while(isspace((unsigned char)*p))
        p++;

    if(sscanf(p, "%49[^ (]", name) != 1)
        return;

    p += strlen(name);

    if(*p == '(')
    {
        p++;

        while(*p != ')' && *p != '\0' && i < 49)
        {
            if(!isspace((unsigned char)*p))
                argument[i++] = *p;
            p++;
        }

        argument[i] = '\0';

        if(*p == ')')
            p++;

        while(isspace((unsigned char)*p))
            p++;

        if(macro_count < MAX_MACROS)
        {
            strcpy(macros[macro_count].name, name);
            strcpy(macros[macro_count].argument, argument);
            strcpy(macros[macro_count].value, p);
            macros[macro_count].value[
                strcspn(macros[macro_count].value, "\n")] = '\0';
            macros[macro_count].function_like = 1;
            macro_count++;
        }
    }
    else
    {
        while(isspace((unsigned char)*p))
            p++;

        strncpy(value, p, sizeof(value) - 1);
        value[sizeof(value) - 1] = '\0';
        value[strcspn(value, "\n")] = '\0';

        if(macro_count < MAX_MACROS)
        {
            strcpy(macros[macro_count].name, name);
            strcpy(macros[macro_count].value, value);
            macros[macro_count].argument[0] = '\0';
            macros[macro_count].function_like = 0;
            macro_count++;
        }
    }
}
void expand_macros(char line[])
{
    char result[1000];
    char temp[1000];
    char argument_value[100];
    char *p, *start, *end;
    int i, j, k;

    for(i = 0; i < macro_count; i++)
    {
        result[0] = '\0';
        p = line;

        while(*p != '\0')
        {
            if(macros[i].function_like == 0)
            {
                j = strlen(macros[i].name);

                if(strncmp(p, macros[i].name, j) == 0 &&
                   (p == line ||
                    !(isalnum((unsigned char)p[-1]) || p[-1] == '_')) &&
                   !(isalnum((unsigned char)p[j]) || p[j] == '_'))
                {
                    strcat(result, macros[i].value);
                    p += j;
                }
                else
                {
                    j = strlen(result);
                    result[j] = *p++;
                    result[j + 1] = '\0';
                }
            }
            else
            {
                j = strlen(macros[i].name);

                if(strncmp(p, macros[i].name, j) == 0 &&
                   p[j] == '(')
                {
                    start = p + j + 1;
                    end = strchr(start, ')');

                    if(end != NULL)
                    {
                        k = end - start;

                        if(k < (int)sizeof(argument_value))
                        {
                            strncpy(argument_value, start, k);
                            argument_value[k] = '\0';

                            strcpy(temp, macros[i].value);

                            /* Replace every occurrence of the parameter */
                            while((char *)strstr(temp,
                                      macros[i].argument) != NULL)
                            {
                                char replacement[1000];
                                char *pos;
                                int before;

                                pos = strstr(temp, macros[i].argument);
                                before = pos - temp;

                                strncpy(replacement, temp, before);
                                replacement[before] = '\0';

                                strcat(replacement, argument_value);
                                strcat(replacement,
                                    pos + strlen(macros[i].argument));

                                strcpy(temp, replacement);
                            }

                            strcat(result, temp);
                            p = end + 1;
                        }
                        else
                        {
                            j = strlen(result);
                            result[j] = *p++;
                            result[j + 1] = '\0';
                        }
                    }
                    else
                    {
                        j = strlen(result);
                        result[j] = *p++;
                        result[j + 1] = '\0';
                    }
                }
                else
                {
                    j = strlen(result);
                    result[j] = *p++;
                    result[j + 1] = '\0';
                }
            }
        }

        strcpy(line, result);
    }
}
