#include <stdio.h>
#include "parser.h"

int main(void)
{
    printf("csvtsv_parser example app\n");
    csvtsv_config_t cfg = {
        .delimiter = ',',
        .has_header = 1,
        .trim_whitespace = 0};
    csvtsv_table_t table = {0};
    csvtsv_error_t err = csvtsv_parse_file("tests/sample.csv", &cfg, &table);
    if (err != CSVTSV_OK)
    {
        fprintf(stderr, "Parse error: %s\n", csvtsv_error_string(err));
        return 1;
    }
    printf("Parsed %zu rows, %zu columns\n", table.rows, table.cols);
    for (size_t r = 0; r < table.rows; r++)
    {
        for (size_t c = 0; c < table.cols; c++)
        {
            printf("%s", csvtsv_get_cell(&table, r, c));
            if (c < table.cols - 1)
                printf(",");
        }
        printf("\n");
    }
    csvtsv_free_table(&table);
    return 0;
}
