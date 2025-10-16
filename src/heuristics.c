#include "heuristics.h"
#include "grid.h"

bool two_consective_zeros(grid_t *g) {
    int size = g->size;
    bool changed_grid = false;

    // deux 0 consécutifs dans une ligne : 
    for (int i = 0; i < size; i++) {
        for (int j = 1; j < size-1; j++) {
            if (((j + 2) < size )&& (g->grid[i * size + j] == '0') && (g->grid[i * size + (j+1)] == '0')) {
                // On vérifie à gauche si on peut mettre un '1'
                if (g->grid[i * size + (j-1)] == '_') {
                    g->grid[i * size + (j-1)] = '1';
                    changed_grid = true;
                }
                // On vérifie à droite si on peut mettre un '1'
                if (g->grid[i * size + (j+2)] == '_') {
                    g->grid[i * size + (j+2)] = '1';
                    changed_grid = true;
                }
            }
        }
    }

    // deux 0 consécutifs dans une colonne
    for (int j = 0; j < size; j++) {
        for (int i = 1; i < size-1; i++) {
            if (((i + 2) < size) && (g->grid[i * size + j] == '0') && (g->grid[(i+1) * size + j] == '0')) {
                // On vérifie au dessus si on peut mettre un '1'
                if (g->grid[(i-1) * size + j] == '_') {
                    g->grid[(i-1) * size + j] = '1';
                    changed_grid = true;
                }
                // On vérifie en dessous si on peut mettre un '1'
                if (g->grid[(i+2) * size + j] == '_') {
                    g->grid[(i+2) * size + j] = '1';
                    changed_grid = true;
                }
            }
        }
    }
    return changed_grid; // false si l'heuristique n'a pas modifié la grille
} 

// si il y a deux 0 (resp.1) consécutifs dans une ligne (resp. colonne) alors la case d'avant ou d'après dans la ligne (resp. colonne) est un 1 (resp.0)

bool two_consective_ones(grid_t *g) {
    int size = g->size;
    bool changed_grid = false;

    // deux 0 consécutifs dans une ligne : 
    for (int i = 0; i < size; i++) {
        for (int j = 1; j < size-1; j++) {
            if (((j + 2) < size )&& (g->grid[i * size + j] == '1') && (g->grid[i * size + (j+1)] == '1')) {
                // On vérifie à gauche si on peut mettre un '1'
                if (g->grid[i * size + (j-1)] == '_') {
                    g->grid[i * size + (j-1)] = '0';
                    changed_grid = true;
                }
                // On vérifie à droite si on peut mettre un '1'
                if (g->grid[i * size + (j+2)] == '_') {
                    g->grid[i * size + (j+2)] = '0';
                    changed_grid = true;
                }
            }
        }
    }

    // deux 0 consécutifs dans une colonne
    for (int j = 0; j < size; j++) {
        for (int i = 1; i < size-1; i++) {
            if (((i + 2) < size) && (g->grid[i * size + j] == '1') && (g->grid[(i+1) * size + j] == '1')) {
                // On vérifie au dessus si on peut mettre un '1'
                if (g->grid[(i-1) * size + j] == '_') {
                    g->grid[(i-1) * size + j] = '0';
                    changed_grid = true;
                }
                // On vérifie en dessous si on peut mettre un '1'
                if (g->grid[(i+2) * size + j] == '_') {
                    g->grid[(i+2) * size + j] = '0';
                    changed_grid = true;
                }
            }
        }
    }
    return changed_grid; // false si l'heuristique n'a pas modifié la grille
}


bool all_zeros(grid_t *g) {

    int size = g->size;
    bool changed_grid = false;

    // pour chaque ligne
    for (int i = 0; i < size; i++) {
        int k = 0;
        // on vérifie chaque élément de la ligne i et tant qu'aucun élément n'est pas 0, k augmente
        while ((k < size) && (g->grid[i * size + k] != '0')) {
            k++;
        }
        if (k==size) { // si k == size c'est que aucun élément est '0' dans la ligne
            for (int j = 0; j < size; j++) {
                if (g->grid[i * size + j] == '_') { // on change toutes les cellules vides par '0'
                    g->grid[i * size + j]  = '0';
                    changed_grid = true;
                }
            }
        }
    }
    // pour chaque colonne
    for (int j = 0; j < size; j++) {
        int k = 0;
        // on vérifie chaque élément de la colonne j et tant qu'aucun élément n'est pas 0 k augmente
        while ((k < size) && (g->grid[k * size + j] != '0')) {
            k++;
        }
        if (k==size) { // si k == size c'est que aucun élément est '0' dans la colonne
            for (int i = 0; i < size; i++) {
                if (g->grid[i * size + j] == '_') { // on change toutes les cellules vides par '0'
                    g->grid[i * size + j]  = '0';
                    changed_grid = true;
                }
            }
        }
    }
    return changed_grid; // false si l'heuristique n'a pas modifié la grille
}

// Si la ligne est entièrement faite de 0 (resp. 1) les cellules vides restantes sont des 1 (resp. 0)

bool all_ones(grid_t *g) {

    int size = g->size;
    bool changed_grid = false;

    // pour chaque ligne
    for (int i = 0; i < size; i++) {
        int k = 0;
        // on vérifie chaque élément de la ligne i et tant qu'aucun élément n'est pas 1, k augmente
        while ((k < size) && (g->grid[i * size + k] != '1')) {
            k++;
        }
        if (k==size) { // si k == size c'est que aucun élément est '1' dans la ligne
            for (int j = 0; j < size; j++) {
                if (g->grid[i * size + j] == '_') { // on change toutes les cellules vides par '1'
                    g->grid[i * size + j]  = '1';
                    changed_grid = true;
                }
            }
        }
    }
    // pour chaque colonne
    for (int j = 0; j < size; j++) {
        int k = 0;
        // on vérifie chaque élément de la colonne j et tant qu'aucun élément n'est pas 1, k augmente
        while ((k < size) && (g->grid[k * size + j] != '1')) {
            k++;
        }
        if (k==size) { // si k == size c'est que aucun élément est '1' dans la colonne
            for (int i = 0; i < size; i++) {
                if (g->grid[i * size + j] == '_') { // on change toutes les cellules vides par '1'
                    g->grid[i * size + j]  = '1';
                    changed_grid = true;
                }
            }
        }
    }
    return changed_grid; // false si l'heuristique n'a pas modifié la grille
}


