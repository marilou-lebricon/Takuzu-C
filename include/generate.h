#ifndef GENERATE_H
#define GENERATE_H

#define N 25 // pourcentage de '0' et de '1' dans la grille générée (ici N : 25 %)

#define MAX_SECONDS 5 // limite de temps en secondes pour mode unique

#include "grid.h" // contient la structure de grid_t
#include "solver.h"
#include <stdlib.h>
#include <time.h>

void grid_generation(grid_t *g, int unique); // fonction utilisée dans takuzu.c

#endif /* GENERATE_H */