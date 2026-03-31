#ifndef CSVTSV_PARSER_H
#define CSVTSV_PARSER_H
#include "types.h"
#ifdef __cplusplus
extern "C"
{
#endif
    csvtsv_error_t csvtsv_parse_file(
        const char *filename,
        const csvtsv_config_t *config,
        csvtsv_table_t *out_table);
    const char *csvtsv_get_cell(
        const csvtsv_table_t *table,
        size_t row,
        size_t col);
    const char *csvtsv_get_header(
        const csvtsv_table_t *table,
        size_t col);
    void csvtsv_free_table(csvtsv_table_t *table);
    const char *csvtsv_error_string(csvtsv_error_t err);
#ifdef __cplusplus
}
#endif
#endif
