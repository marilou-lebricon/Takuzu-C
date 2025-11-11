#ifndef SOLVER_H
#define SOLVER_H

typedef struct {
    int row;
    int column;
    char choice;
} choice_t;

#include "grid.h" // contient la structure de grid_t
#include "heuristics.h"

#endif /* SOLVER_H */