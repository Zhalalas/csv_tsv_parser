#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *csvtsv_strdup_local(const char *src)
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

char **split_line(char *line, char delimiter, int trim_whitespace, size_t *count)
{
    size_t capacity = 10;
    char **tokens = malloc(capacity * sizeof(char *));
    if (tokens == NULL)
        return NULL;

    size_t token_count = 0;
    size_t i = 0;
    size_t len = strlen(line);

    while (i < len)
    {
        // Skip leading delimiters
        while (i < len && line[i] == delimiter)
        {
            i++;
        }
        if (i >= len)
            break;

        char *field_start;
        if (line[i] == '"')
        {
            i++;
            field_start = &line[i];
            size_t field_len = 0;
            while (i < len && line[i] != '"')
            {
                if (line[i] == '"' && i + 1 < len && line[i + 1] == '"')
                {
                    line[field_start - line + field_len++] = '"';
                    i += 2;
                }
                else
                {
                    line[field_start - line + field_len++] = line[i++];
                }
            }
            if (i < len)
            {
                line[field_start - line + field_len] = '\0';
                i++;
            }
            if (trim_whitespace)
            {
                while (field_len > 0 && (field_start[field_len - 1] == ' ' || field_start[field_len - 1] == '\t'))
                {
                    field_start[--field_len] = '\0';
                }
                while (*field_start == ' ' || *field_start == '\t')
                {
                    field_start++;
                }
            }
        }
        else
        {
            field_start = &line[i];
            size_t field_len = 0;
            while (i < len && line[i] != delimiter && line[i] != '"')
            {
                field_len++;
                i++;
            }
            if (i < len)
            {
                line[i] = '\0';
                i++;
            }
            if (trim_whitespace)
            {
                while (field_len > 0 && (field_start[field_len - 1] == ' ' || field_start[field_len - 1] == '\t'))
                {
                    field_start[--field_len] = '\0';
                }
                while (*field_start == ' ' || *field_start == '\t')
                {
                    field_start++;
                }
            }
        }

        if (token_count >= capacity)
        {
            capacity *= 2;
            char **new_tokens = realloc(tokens, capacity * sizeof(char *));
            if (new_tokens == NULL)
            {
                for (size_t j = 0; j < token_count; j++)
                {
                    free(tokens[j]);
                }
                free(tokens);
                return NULL;
            }
            tokens = new_tokens;
        }
        tokens[token_count++] = csvtsv_strdup_local(field_start);
    }

    *count = token_count;
    return tokens;
}