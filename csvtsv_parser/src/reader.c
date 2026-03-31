#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

FILE *csvtsv_open_file(const char *filename)
{
    FILE *x = fopen(filename, "r");
    return x;
}

char *csvtsv_read_line(FILE *fp)
{
    size_t capacity = 128;
    char *line = malloc(capacity);
    if (line == NULL)
        return NULL;

    size_t len = 0;
    int ch;
    while ((ch = fgetc(fp)) != EOF && ch != '\n')
    {
        if (len + 1 >= capacity)
        {
            capacity *= 2;
            char *new_line = realloc(line, capacity);
            if (new_line == NULL)
            {
                free(line);
                return NULL;
            }
            line = new_line;
        }
        line[len++] = ch;
    }
    if (len == 0 && ch == EOF)
    {
        free(line);
        return NULL;
    }
    line[len] = '\0';
    return line;
}
