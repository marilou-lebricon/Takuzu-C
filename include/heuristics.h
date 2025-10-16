#ifndef HEURISTICS_H
#define HEURISTICS_H


#include "grid.h"

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

bool two_consective_zeros(grid_t *g);
bool two_consective_ones(grid_t *g);
bool all_zeros(grid_t *g);
bool all_ones(grid_t *g);

#endif /* HEURISTICS_H */