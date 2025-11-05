#ifndef GENERATE_H
#define GENERATE_H

#define N 25 // pourcentage de '0' et de '1' dans la grille générée (ici N : 25 %)

#include "grid.h" // contient la structure de grid_t
#include <stdlib.h>
#include <time.h>

void grid_generation(grid_t *g);

#endif /* GENERATE_H */