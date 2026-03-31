# CSV/TSV Parser Library

A simple C library for parsing CSV and TSV files.

## Features

- Parse CSV/TSV files with headers
- Handle quoted fields (e.g., `"field,with,commas"`)
- Configurable delimiter and header options
- Memory-safe with proper cleanup

## Building

```bash
cd csvtsv_parser
mkdir build
cd build
cmake ..
make
```

## Usage

```c
#include "parser.h"

csvtsv_config_t cfg = {
    .delimiter = ',',
    .has_header = 1,
    .trim_whitespace = 0
};
csvtsv_table_t table = {0};
csvtsv_error_t err = csvtsv_parse_file("data.csv", &cfg, &table);
if (err == CSVTSV_OK) {
    // Access data
    const char *cell = csvtsv_get_cell(&table, row, col);
    const char *header = csvtsv_get_header(&table, col);
    // ...
    csvtsv_free_table(&table);
}
```

## API

- `csvtsv_parse_file()`: Parse a file into a table
- `csvtsv_get_cell()`: Get cell value
- `csvtsv_get_header()`: Get header name
- `csvtsv_free_table()`: Free memory

## Testing

```bash
cd build
./test_basic
./example_read
```

## Limitations

- No support for multi-line fields
- Basic quoted field handling (no escaped quotes yet)
