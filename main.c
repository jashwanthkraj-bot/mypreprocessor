#include <stdio.h>
#include <string.h>
#include "comment_removal.h"
#include "file_inclusion.h"
#include "macro_handler.h"

int main(int argc, char *argv[])
{
	FILE *fp;
	FILE *out;
	FILE *include_fp;
	char include_file[100];
	char include_line[200];
	char output_file[100], line[200];

	if(argc != 2)
	{
		printf("Usage: ./mypreprocessor <filename.c>\n");
		return 0;
	}

	fp = fopen(argv[1], "r");

	if(fp == NULL)
	{
		printf("Unable to open input file\n");
		return 0;
	}

	strcpy(output_file, argv[1]);

	output_file[strlen(output_file) - 1] = 'i';

	out = fopen(output_file, "w");

	if(out == NULL)
	{
		printf("Unable to create output file\n");
		fclose(fp);
		return 0;
	}

	while(fgets(line, sizeof(line), fp) != NULL)
	{
		remove_comment(line);

		if(strncmp(line, "#define", 7) == 0)
		{
			define_macro(line);
			continue;
		}

		if(strncmp(line, "#include", 8) == 0)
		{
			if(get_include_filename(line, include_file))
			{
				/* First, search in the current directory */
				include_fp = fopen(include_file, "r");

				/* For angle-bracket includes, try /usr/include */
				if(include_fp == NULL && strchr(line, '<') != NULL)
				{
					char path[200];

					snprintf(path, sizeof(path), "/usr/include/%s",
							include_file);

					include_fp = fopen(path, "r");
				}

				if(include_fp != NULL)
				{
					while(fgets(include_line, sizeof(include_line),
								include_fp) != NULL)
					{
						remove_comment(include_line);
						expand_macros(include_line);
						fputs(include_line, out);
					}

					fclose(include_fp);
				}
				else
				{
					printf("Unable to open include file: %s\n",
							include_file);
					fputs(line, out);
				}
			}
			else
			{
				fputs(line, out);
			}
		}
		else
		{
			expand_macros(line);
			fputs(line, out);
		}
	}
	printf("process completed\n");

	fclose(fp);
	fclose(out);

	return 0;
}

