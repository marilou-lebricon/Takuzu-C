#ifndef SOLVER_H
#define SOLVER_H

typedef struct {
    int row;
    int column;
    char choice;
} choice_t;

#include "grid.h" // contient la structure de grid_t
#include "heuristics.h"


grid_t *grid_solver_backtrack_one_solution(grid_t *grid);
grid_t *grid_solver(grid_t *grid, const char mode);

#endif /* SOLVER_H */