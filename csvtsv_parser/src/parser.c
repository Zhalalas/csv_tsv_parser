#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include "parser.h"
#include "types.h"

char *csvtsv_read_line(FILE *fp);
void trim_newline(char *line);
char **split_line(char *line, char delimiter, int trim_whitespace, size_t *count);
void csvtsv_free_fields(char **fields, size_t count);

const char *csvtsv_get_cell(const csvtsv_table_t *table, size_t row, size_t col)
{
    if (table == NULL)
        return NULL;
    if (row >= table->rows || col >= table->cols)
        return NULL;
    if (table->data == NULL || table->data[row] == NULL || table->data[row][col] == NULL)
        return NULL;
    return table->data[row][col];
}

const char *csvtsv_get_header(const csvtsv_table_t *table, size_t col)
{
    if (table == NULL)
        return NULL;
    if (table->header == NULL || col >= table->cols)
        return NULL;
    return table->header[col];
}

const char *csvtsv_error_string(csvtsv_error_t err)
{
    switch (err)
    {
    case CSVTSV_OK:
        return "No error";
    case CSVTSV_ERR_OPEN_FILE:
        return "Failed to open file";
    case CSVTSV_ERR_READ_FILE:
        return "Failed to read file";
    case CSVTSV_ERR_INVALID_ARGUMENT:
        return "Invalid argument";
    case CSVTSV_ERR_MEMORY:
        return "Memory allocation failed";
    case CSVTSV_ERR_INCONSISTENT_COLUMNS:
        return "Inconsistent number of columns in rows";
    default:
        return "Unknown error";
    }
}

void csvtsv_free_table(csvtsv_table_t *table)
{
    if (table == NULL)
        return;

    if (table->data != NULL)
    {
        for (size_t i = 0; i < table->rows; i++)
        {
            csvtsv_free_fields(table->data[i], table->cols);
        }
        free(table->data);
    }

    if (table->header)
    {
        csvtsv_free_fields(table->header, table->cols);
    }

    table->rows = 0;
    table->cols = 0;
    table->data = NULL;
    table->header = NULL;
}

csvtsv_error_t csvtsv_parse_file(const char *filename,
                                 const csvtsv_config_t *config,
                                 csvtsv_table_t *out_table)
{
    if (filename == NULL || config == NULL || out_table == NULL)
        return CSVTSV_ERR_INVALID_ARGUMENT;

    FILE *file = fopen(filename, "r");
    if (file == NULL)
        return CSVTSV_ERR_OPEN_FILE;

    out_table->rows = 0;
    out_table->cols = 0;
    out_table->header = NULL;
    out_table->data = NULL;

    char *line;

    while ((line = csvtsv_read_line(file)) != NULL)
    {
        trim_newline(line);

        size_t col_count = 0;
        char **columns = split_line(line, config->delimiter, config->trim_whitespace, &col_count);

        if (columns == NULL)
        {
            free(line);
            fclose(file);
            return CSVTSV_ERR_MEMORY;
        }

        if (out_table->cols == 0)
        {
            out_table->cols = col_count;
        }
        else if (col_count != out_table->cols)
        {
            csvtsv_free_fields(columns, col_count);
            free(line);
            fclose(file);
            return CSVTSV_ERR_INCONSISTENT_COLUMNS;
        }

        if (config->has_header && out_table->header == NULL)
        {
            out_table->header = columns;
        }
        else
        {
            char ***new_data = realloc(out_table->data,
                                       (out_table->rows + 1) * sizeof(char **));

            if (new_data == NULL)
            {
                csvtsv_free_fields(columns, col_count);
                free(line);
                fclose(file);
                return CSVTSV_ERR_MEMORY;
            }

            out_table->data = new_data;
            out_table->data[out_table->rows] = columns;
            out_table->rows++;
        }

        free(line);
    }

    fclose(file);
    return CSVTSV_OK;
}