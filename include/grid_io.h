#ifndef GRID_IO_H
#define GRID_IO_H

#include "grid.h"
#include <stdio.h>


bool valid_grid_size(int size);
void process_line(grid_t *g, char *line, int line_length, int index_significative_line,
                  bool *determined_size, int *grid_size, bool *grid_allocated,
                  char *filename, int index_file_line);
void file_parser(grid_t *grid, char *filename);

#endif /* GRID_IO_H */