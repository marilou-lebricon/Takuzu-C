#ifndef GRID_H
#define GRID_H
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct {
int size; // Number of elements in a row  // Number of elements in a row (donc la largeur)
char *grid; // Pointer to the grid  // Tableau 1D représentant une grille 2D
} grid_t;


void grid_allocate(grid_t *g, int size);
void grid_free (const grid_t *g);
void grid_print(const grid_t *g, FILE *fd);
bool check_char(const char c);
void set_cell(int i, int j, grid_t *g, char v);
char get_cell(int i, int j, grid_t *g);

// pour aider à la vérification de is_consitent :
bool two_similar_line(int i1, int i2, grid_t *g);
bool two_similar_col(int j1, int j2, grid_t *g);

bool is_consistent(grid_t *g);
bool is_valid(grid_t *g);

#endif /* GRID_H */