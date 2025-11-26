#ifndef GRID_H
#define GRID_H

#include <stdbool.h> // pour les bool
#include <stdlib.h> // pour FILE* dans grid_print
#include <stdio.h> // pour size_t, malloc etc.
#include <string.h> // pour utiliser memcpy dans grid_copy

typedef struct {
    int size; // Number of elements in a row  (donc la largeur)
    char *grid; // Pointer to the grid  (Tableau 1D représentant une grille 2D)
} grid_t;

// Fonctions également utilisées en externe (dans d'autres fichiers que grid.c)

void grid_allocate(grid_t *g, int size); // utilisée dans grid_io.c
void grid_free (const grid_t *g); // utilisée dans takuzu.c et grid_io.c
void grid_print(const grid_t *g, FILE *fd); // utilisée dans takuzu.c
bool check_char(const char c); // utilisée dans grid_io.c
void set_cell(int i, int j, grid_t *g, char v); // utilisée dans grid_io.c

bool is_consistent(grid_t *g); // utilisée dans takuzu.c
bool is_valid(grid_t *g); // utilisée dans takuzu.c

void grid_copy(grid_t *gs, grid_t *gd);

#endif /* GRID_H */