#define  _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>

#include "parser.h"

void parse_program(const char *filename)
{
    FILE * fp;
    char * line = NULL;
    size_t len = 0;
    size_t read;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        exit(EXIT_FAILURE);
    }

    while ((read = getline(&line, &len, fp)) != (long unsigned int)-1) 
    {
        printf("Retrieved line of length %zu:\n", read);
        printf("%s", line);
    }

    fclose(fp);
    if (line)
    {
        free(line);
    }
}
