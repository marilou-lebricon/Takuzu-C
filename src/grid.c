#include "grid.h"


void grid_allocate(grid_t *g, int size) {
    g->size = size;

    // Allouer la mémoire pour size * size éléments de type char
    g->grid = calloc(size*size, sizeof(char));
    //ça cré la place dans notre liste pour nos size*size char à venir dedans 
    if (g->grid == NULL) { // Vérifie si l'allocation a échoué 
        fprintf(stderr, "takuzu: error: memory allocation failed for grid!\n");
        exit(EXIT_FAILURE);
    }

    // Initialiser toutes les cases avec '_'
    for (int i = 0; i < size*size; i++) {
        g->grid[i] = '_';  // '_' représente une cellule vide
    }
}

void grid_free(const grid_t *g) { // Libère la mémoire si elle existe
    if (g->grid != NULL) {
        free(g->grid);
    }
}

void grid_print(const grid_t *g, FILE *fd) { // affiche la grille
    int size = g->size;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            fprintf(fd, "%c", g->grid[i * size + j]); 

            if (j < size - 1) {
                fputc(' ', fd);  // espace entre les cellules (sauf à la fin (d'où le size - 1))
            }
        }
        fputc('\n', fd);  // fin de ligne
    }
}

// Vérifie si le caractère c est bien soit '0', soit '1', soit '_'
bool check_char(const char c) {
    if(c == '0' || c == '1' || c =='_') {
        return true;
    }
    return false;
}

void set_cell(int i, int j, grid_t *g, char v) {
    int size = g->size;
    if (i<0 || i>=size || j<0 || j>=size) {
        fprintf(stderr, "takuzu: error: cell indices (%d, %d) out of bounds for grid of size %d!\n", i, j, g->size);
        exit(EXIT_FAILURE);
    }
    if (check_char(v) == false) {
        fprintf(stderr, "takuzu: error: invalid character '%c' in cell (%d, %d)!\n", v, i, j);
        exit(EXIT_FAILURE);
    }
    g->grid[i * size + j] = v; // la cellule prend la valeur v si tout est correct juste avant
}


char get_cell(int i, int j, grid_t *g) {
    int size = g->size;
    if (i<0 || i>=size || j<0 || j>=size) {
        fprintf(stderr, "takuzu: error: cell indices (%d, %d) out of bounds for grid of size %d!\n", i, j, g->size);
        exit(EXIT_FAILURE);
    }
    if (check_char(g->grid[i * size + j]) == false) {
        fprintf(stderr, "takuzu: error: invalid character '%c' found in cell (%d, %d)!\n", g->grid[i * g->size + j], i, j);
        exit(EXIT_FAILURE);
    }
    return g->grid[i * size + j];
}


bool two_similar_line(int i1, int i2, grid_t *g) {
    int size = g->size;
    int j = 0;

    while(j<size && (g->grid[i1 * size + j] == g->grid[i2 * size + j]) && g->grid[i1 * size + j] != '_') {
        j++;
        if (j == size) { 
            return true; // les deux lignes sont similaires
        }
    }
    return false;
}

bool two_similar_col(int j1, int j2, grid_t *g) {
    int size = g->size;
    int i = 0;
    while(i<size && (g->grid[i * size + j1] == g->grid[i * size + j2]) && (g->grid[i*size + j1])!='_') {
        i++;
        if (i == size) { 
            return true; // les deux colonnes sont similaires
        }
    }
    return false;
}



bool is_consistent(grid_t *g) {
    int size = g->size;

    // a :

    //regarde le nombre de 0 et de 1 dans chaque ligne :
    for (int i=0;i < size; i++){
        int compteur_line_0 = 0;
        int compteur_line_1 = 0;
        for (int j = 0; j < size; j++) {
            if (g->grid[i * size + j] == '0') {
                compteur_line_0 += 1;
            }
            if (g->grid[i * size + j] == '1') {
                compteur_line_1 += 1;
            }
        }
        if (compteur_line_0 > size/2 || compteur_line_1 > size/2) {
            return false;
        }
    }
    // regarde le nombre de 0 et de 1 dans chaque colonne
    for (int j=0;j < size; j++){
        int compteur_col_0 = 0;
        int compteur_col_1 = 0;
        for (int i = 0; i < size; i++) {
            if (g->grid[i * size + j] == '0') {
                compteur_col_0 += 1;
            }
            if (g->grid[i * size + j] == '1') {
                compteur_col_1 += 1;
            }
        }
        if (compteur_col_0 > size/2 || compteur_col_1 > size/2) {
            return false;
        }
    }

    // b : regarde si il y à + de deux 0 (resp. 1) consécutifs dans chaque ligne / colonne
    // Dans chaque ligne :
    for (int i=0;i < size; i++){
        for (int j = 1; j < size-1; j++) {
            if ((g->grid[i * size + (j-1)] == '0') && (g->grid[i * size + j] == '0') && (g->grid[i * size + (j+1)] == '0')) { // trois 0 consécutifs (donc + que 2) dans la i-ème ligne
                return false;
            }
            if ((g->grid[i * size + (j-1)] == '1') && (g->grid[i * size + j] == '1') && (g->grid[i * size + (j+1)] == '1')) { // trois 1 consécutifs (donc + que 2) dans la i-ème ligne
                return false;
            }
        }
    }
    // Dans chaque colonne :
    for (int j=0;j < size; j++){
        for (int i = 1; i < size-1; i++) {
            if ((g->grid[(i-1) * size + j] == '0') && (g->grid[i * size + j] == '0') && (g->grid[(i+1) * size + j] == '0')) { // trois 0 consécutifs (donc + que 2) dans la j-ème colonne
                return false;
            }
            if ((g->grid[(i-1) * size + j] == '1') && (g->grid[i * size + j] == '1') && (g->grid[(i+1) * size + j] == '1')) { // trois 1 consécutifs (donc + que 2) dans la j-ème colonne
                return false;
            }
        }
    }

    // c : regarde si deux lignes (resp. colonnes) de la grille sont égales
    // pour les lignes :
    for (int i1 = 0; i1 < size-1; i1++){
        for (int i2 = i1 + 1; i2 < size; i2++) { // éviter de comparer 2 lignes déjà comparées avant : i2 = i1 + 1
            if (two_similar_line(i1, i2, g) == true) {
                return false;
            }
        }
    }
    // même chose sur les colonnes :
    for (int j1 = 0; j1 < size-1; j1++){
        for (int j2 = j1 + 1; j2 < size; j2++) {
            if (two_similar_col(j1, j2, g) == true) {
                return false;
            }
        }
    }
    return true;
}


bool is_valid(grid_t *g) {

    int size = g->size;

    for (int e = 0; e < size*size; e++) { // parcout tout le tableau
        if (g->grid[e] == '_') { // une cellule n'a pas été remplie
            return false; // donc la grille non-valide
        }
    }
    if(!is_consistent(g)) { // Vérifie la consistance de la grille
        return false;
    }
    return true;
}

void grid_copy(grid_t *gs, grid_t *gd) {
    
    if (gs == NULL || gd == NULL) {
        fprintf(stderr, "takuzu: error: null pointer passed to grid_copy!\n");
        exit(EXIT_FAILURE);
    }

    if (gs->grid == NULL) {
        fprintf(stderr, "takuzu: error: source grid has no allocated memory!\n");
        exit(EXIT_FAILURE);
    }

    // Si la grille destination a déjà une mémoire allouée, on la libère
    if (gd->grid != NULL) {
        free(gd->grid);
        gd->grid = NULL;
    }

    // Copie la taille
    gd->size = gs->size;

    // Alloue la mémoire pour la nouvelle grille
    gd->grid = malloc(gd->size * gd->size * sizeof(char));
    if (gd->grid == NULL) {
        fprintf(stderr, "takuzu: error: memory allocation failed in grid_copy!\n");
        exit(EXIT_FAILURE);
    }

    // Copie le contenu de la grille source
    memcpy(gd->grid, gs->grid, gd->size * gd->size * sizeof(char));
}
