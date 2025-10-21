#ifndef GRID_IO_H
#define GRID_IO_H

#include "grid.h" // les headers dans grid.h sont donc également inclus avec

#define MAX_GRID_SIZE 64

// Fonctions également utilisées en externe (dans d'autres fichiers que grid_io.c) :

bool valid_grid_size(int size); // utilisée dans takuzu.c
void file_parser(grid_t *grid, char *filename); // utilisée dans takuzu.c

#endif /* GRID_IO_H */