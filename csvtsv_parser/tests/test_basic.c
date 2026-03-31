#include <stdio.h>
#include <string.h>
#include "parser.h"
int main(int argc, char *argv[])
{
    const char *filename = (argc > 1) ? argv[1] : "../tests/sample.csv";
    char delimiter = (argc > 2 && strlen(argv[2]) > 0) ? argv[2][0] : ',';
    csvtsv_config_t cfg = {
        .delimiter = delimiter,
        .has_header = 1,
        .trim_whitespace = 0};
    csvtsv_table_t table = {0};
    csvtsv_error_t err = csvtsv_parse_file(filename, &cfg, &table);
    if (err != CSVTSV_OK)
    {
        fprintf(stderr, "Parse error: %s\n", csvtsv_error_string(err));
        return 1;
    }
    printf("Rows:%zu\n", table.rows);
    printf("Cols:%zu\n", table.cols);
    for (size_t c = 0; c < table.cols; ++c)
    {
        printf("Header[%zu] = %s\n", c, csvtsv_get_header(&table, c));
    }
    if (table.rows > 0 && table.cols > 0)
    {
        printf("First cell:%s\n", csvtsv_get_cell(&table, 0, 0));
        printf("Third row name:%s\n", csvtsv_get_cell(&table, 2, 0));
    }
    csvtsv_free_table(&table);
    return 0;
}