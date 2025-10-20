#ifndef HEURISTICS_H
#define HEURISTICS_H


#include "grid.h"

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

// Fonctions appelées depuis d'autres fichiers :

bool apply_heuristics(grid_t *g);  // à appeler depuis le main

#endif /* HEURISTICS_H */