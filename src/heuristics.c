#include "heuristics.h"

/* Les deux heuristiques suivantes : two_consecutive_zeros_ones et half_zeros_ones 
sont les deux heuriistiques obligatoires pour respecter la consigne de la sous-tâche 5.
Apply_heuristics : est la fonction (également obligatoire) pour appliquer chaque heuristique à la grille.


Heuristique 1 : two_consecutive_zeros_ones :
regarde dans chaque ligne (resp. colonne) si il y a deux '0' (resp. '1') consécutifs,
dans ce cas si la case avant les deux '0' (resp. '1') est vide ('_') alors cette case sera remplie par un '1' (resp. '0'),
de même pour la case après les deux '0' (resp. '1') consécutifs
*/

bool two_consecutive_zeros_ones(grid_t *g) {
    int size = g->size;
    bool changed_grid = false;

    // Pour les lignes :
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size-1; j++) {
            // deux 0 consécutifs : 
            if (((g->grid[i * size + j] == '0') && (g->grid[i * size + (j+1)] == '0'))) {
                // On vérifie à gauche si on peut mettre un '1'
                if ((j-1) >= 0 && g->grid[i * size + (j-1)] == '_') {
                    g->grid[i * size + (j-1)] = '1';
                    changed_grid = true;
                }
                // On vérifie à droite si on peut mettre un '1'
                if ((j+2) < size && g->grid[i * size + (j+2)] == '_') {
                    g->grid[i * size + (j+2)] = '1';
                    changed_grid = true;
                }
            }
            // deux 1 consécutifs : 
            if ((g->grid[i * size + j] == '1') && (g->grid[i * size + (j+1)] == '1')) {
                // On vérifie à gauche si on peut mettre un '0'
                if (((j-1) >= 0) && g->grid[i * size + (j-1)] == '_') {
                    g->grid[i * size + (j-1)] = '0';
                    changed_grid = true;
                }
                // On vérifie à droite si on peut mettre un '0'
                if (((j+2) < size ) && g->grid[i * size + (j+2)] == '_') {
                    g->grid[i * size + (j+2)] = '0';
                    changed_grid = true;
                }
            }
        }
    }

    // Pour les colonnes :
    for (int j = 0; j < size; j++) {
        for (int i = 0; i < size-1; i++) {
            // deux 0 consécutifs : 
            if ((g->grid[i * size + j] == '0') && (g->grid[(i+1) * size + j] == '0')) {
                // On vérifie au dessus si on peut mettre un '1'
                if (((i-1) >= 0) && g->grid[(i-1) * size + j] == '_') {
                    g->grid[(i-1) * size + j] = '1';
                    changed_grid = true;
                }
                // On vérifie en dessous si on peut mettre un '1'
                if (((i+2) < size) && g->grid[(i+2) * size + j] == '_') {
                    g->grid[(i+2) * size + j] = '1';
                    changed_grid = true;
                }
            }
            // deux 1 consécutifs : 
            if ((g->grid[i * size + j] == '1') && (g->grid[(i+1) * size + j] == '1')) {
                // On vérifie au dessus si on peut mettre un '0'
                if (((i-1) >= 0) && g->grid[(i-1) * size + j] == '_') {
                    g->grid[(i-1) * size + j] = '0';
                    changed_grid = true;
                }
                // On vérifie en dessous si on peut mettre un '0'
                if (((i+2) < size) && g->grid[(i+2) * size + j] == '_') {
                    g->grid[(i+2) * size + j] = '0';
                    changed_grid = true;
                }
            }
        }
    }
    return changed_grid; // false si l'heuristique n'a pas modifié la grille
}



// 2 fonctions préliminaires (fill_lines et fill_columns) :

void fill_line(grid_t *g, int row, char value, bool *changed) { // rempli les cellules vides de la ligne row par : value (caractère en entré)
    int size = g->size;
    for (int j = 0; j < size; j++) {
        if (g->grid[row * size + j] == '_') {
            g->grid[row * size + j] = value;
            *changed = true;
        }
    }
}

void fill_column(grid_t *g, int col, char value, bool *changed) { // rempli les cellules vides de la colonne col par : value (caractère en entré)
    int size = g->size;
    for (int i = 0; i < size; i++) {
        if (g->grid[i * size + col] == '_') {
            g->grid[i * size + col] = value;
            *changed = true;
        }
    }
}



/* 
Heuristique 2 : half_zeros_ones
Je regarde si il y a dans la grille la moitié des cellules qui sont remplies par des '0' (respecivement des '1').
Si c'est le cas, ça veut dire que le reste des cellules seront remplies par des '1' (respectivement des '0')
pour assurer la consistence de la grille.
*/

bool half_zeros_ones(grid_t *g) {
    bool changed_grid = false;
    int size = g->size;

    // pour chaque ligne
    for (int i = 0; i < size; i++) {
        int k0 = 0; // compteur de 0
        int k1 = 0; // compteur de 1
        // on compte le nombre de 0 (k0) et le nombre de 1 (k1) dans la ligne i :
        for (int j = 0; j < size; j++) {
            if (g->grid[i * size + j] == '0') {
                k0++;
            }
            if (g->grid[i * size + j] == '1') {
                k1++;
            }
        }
        if (k0==size/2) { // si k0 == size/2 c'est qu'il y a au moins la moitié des cellules de la ligne qui ont des '0'
            fill_line(g, i, '1', &changed_grid); // on rempli toutes les cellules vides avec '1'
        }
        else if (k1==size/2) { // si k1 == size/2 c'est qu'il y a au moins la moitié des cellules de la ligne qui ont des '1'
            fill_line(g, i, '0', &changed_grid); // on rempli toutes les cellules vides avec '0'
        }
    }

    // De même pour chaque colonne :
    for (int j = 0; j < size; j++) {
        int k0 = 0; // compteur de '0'
        int k1 = 0; // compteur de '1'
        // on compte le nombre de '0' (k0) et le nombre de '1' (k1) dans la colonne j:
        for (int i = 0; i < size; i++) {
            if (g->grid[i * size + j] == '0') {
                k0++;
            }
            if (g->grid[i * size + j] == '1') {
                k1++;
            }
        }
        if (k0==size/2) { // si k0 == size/2 c'est qu'il y a au moins la moitié des cellules de la colonne qui ont des '0'
            fill_column(g, j, '1', &changed_grid); // on rempli toutes les cellules vides avec '1'
        }
        else if (k1==size/2) { // si k1 == size/2 c'est qu'il y a au moins la moitié des cellules de la colonne qui ont des '1'
            fill_column(g, j, '0', &changed_grid); // on rempli toutes les cellules vides avec '0'
        }
    }
    return changed_grid; // false si l'heuristique n'a pas modifié la grille
}



/*Heuristique bonus : sandwich_value :
Regarde dans chaque ligne (resp. colonne) si une cellule vide '_' est comprise entre deux cellules
contenant toutes les deux un '0' (resp. un '1'). 
Dans ce cas la cellule vide '_' sera remplie par un '1' (resp. '0') */

bool sandwich_value(grid_t *g) {
    int size = g->size;
    bool changed_grid = false;

    // Pour les lignes :
    for (int i = 0; i < size; i++) {
        for (int j = 1; j < size-1; j++) {
            // deux 0 consécutifs : 
            if ((g->grid[i * size + j-1] == '0') && (g->grid[i * size + (j+1)] == '0')) {
                // On vérifie entre les deux si on peut mettre un '1'
                if (g->grid[i * size + j] == '_') {
                    g->grid[i * size + j] = '1';
                    changed_grid = true;
                }
            }
            // deux 1 consécutifs : 
            if ((g->grid[i * size + (j-1)] == '1') && (g->grid[i * size + (j+1)] == '1')) {
                // On vérifie entre les deux si on peut mettre un '0'
                if (g->grid[i * size + j] == '_') {
                    g->grid[i * size + j] = '0';
                    changed_grid = true;
                }
            }
        }
    }

    // Pour les colonnes :
    for (int j = 0; j < size; j++) {
        for (int i = 1; i < size-1; i++) {
            // deux 0 consécutifs : 
            if ((g->grid[(i-1) * size + j] == '0') && (g->grid[(i+1) * size + j] == '0')) {
                // On vérifie entre les deux si on peut mettre un '1'
                if (g->grid[i * size + j] == '_') {
                    g->grid[i * size + j] = '1';
                    changed_grid = true;
                }
            }
            // deux 1 consécutifs : 
            if ((g->grid[(i-1) * size + j] == '1') && (g->grid[(i+1) * size + j] == '1')) {
                // On vérifie entre les deux si on peut mettre un '0'
                if (g->grid[i * size + j] == '_') {
                    g->grid[i * size + j] = '0';
                    changed_grid = true;
                }
            }
        }
    }
    return changed_grid; // false si l'heuristique n'a pas modifié la grille
}


bool apply_heuristics(grid_t *g) { // fonction qui applique 1 fois chaque heuristique
    bool changed;
    changed = false;
    changed |= two_consecutive_zeros_ones(g);
    changed |= half_zeros_ones(g);
    changed |= sandwich_value(g);
    return changed;
}

