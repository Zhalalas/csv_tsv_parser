#ifndef CSVTSV_TYPES_H
#define CSVTSV_TYPES_H
#include <stddef.h>
typedef enum
{
    CSVTSV_OK = 0,
    CSVTSV_ERR_OPEN_FILE,
    CSVTSV_ERR_READ_FILE,
    CSVTSV_ERR_INVALID_ARGUMENT,
    CSVTSV_ERR_MEMORY,
    CSVTSV_ERR_INCONSISTENT_COLUMNS
} csvtsv_error_t;
typedef struct
{
    char delimiter;
    int has_header;
    int trim_whitespace;
} csvtsv_config_t;
typedef struct
{
    size_t rows;
    size_t cols;
    char **header;
    char ***data;
} csvtsv_table_t;
#endif