#ifndef SOLVER_H
#define SOLVER_H

typedef struct {
    int row;
    int column;
    char choice;
} choice_t;

#include "grid.h" // contient la structure de grid_t
#include "heuristics.h"

void grid_choice_apply(grid_t *grid, const choice_t choice);
choice_t grid_choice(grid_t *grid);
grid_t *grid_solver_backtrack_one_solution(grid_t *grid); // mis la pour mes tests dans takuzu.c
void grid_solver_backtrack_all_solutions(grid_t *grid, int *solution_count); // mis la pour mes tests dans takuzu.c
grid_t *grid_solver(grid_t *grid, const char mode);

#endif /* SOLVER_H */