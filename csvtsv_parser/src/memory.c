#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"

void csvtsv_free_fields(char **fields, size_t count)
{
    if (fields == NULL)
        return;
    for (size_t i = 0; i < count; i++)
    {
        free(fields[i]);
    }
    free(fields);
}
char *csvtsv_strdup(const char *src)
{
    if (src == NULL)
        return NULL;
    size_t len = strlen(src);
    char *dst = malloc(len + 1);
    if (dst == NULL)
        return NULL;
    memcpy(dst, src, len + 1);
    return dst;
}