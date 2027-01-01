#ifndef MACRO_HANDLER_H
#define MACRO_HANDLER_H

#define MAX_MACROS 100

struct Macro
{
    char name[50];
    char value[100];
    char argument[50];
    int function_like;
};

extern struct Macro macros[MAX_MACROS];
extern int macro_count;

void define_macro(char line[]);
void expand_macros(char line[]);

#endif
