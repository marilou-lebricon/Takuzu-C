#include "grid.h"


void grid_allocate(grid_t *g, int size) {
    g->size = size;

    // Allouer la mémoire pour size * size éléments de type char
    g->grid = calloc(size*size, sizeof(char));
    //ça créer la place dans notre liste pour nos size*size char à venir dedans 
    // Vérifier si l'allocation a échoué
    if (g->grid == NULL) {
        fprintf(stderr, "Erreur : échec de l'allocation mémoire pour la grille.\n");
        exit(EXIT_FAILURE);
    }

    // Initialiser toutes les cases avec '_'
    for (int i = 0; i < size*size; i++) {
        g->grid[i] = '_';  // '_' représente une cellule vide
    }
}

void grid_free(const grid_t *g) { // 
    // Libère la mémoire si elle existe
    if (g->grid != NULL) {
        free(g->grid);
        //g->grid = NULL;
    }
}
// /!\ : cela laisse g->grid pointant sur une zone libérée 
//  → donc une future utilisation pourrait provoquer un bug (use-after-free).
// il faudrait enlever le const devant grid_t et rajoutée la ligne laisée en commentaire : 'g->grid = NULL;'
// a voir avec la prof car ça ne respecterait pas ce qui a été demandé dans la consigne

void grid_print(const grid_t *g, FILE *fd) {
    int size = g->size;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            fprintf(fd, "%c", g->grid[i * size + j]); //L'accès à la i ème ligne et la j ème colonne se fait avec la formule : grid[i * size + j]
// exemple accès à la ligne 2, colonne 3 : char valeur = grid->grid[2 * grid->size + 3];

            if (j < size - 1) {
                fputc(' ', fd);  // espace entre les cellules (sauf à la fin (d'où le size - 1))
            }
        }
        fputc('\n', fd);  // fin de ligne
    }
}


bool check_char(const char c) {
    if(c == '0' || c == '1' || c =='_') {
        return true;
    }
    return false;
}

void set_cell(int i, int j, grid_t *g, char v) {
    int size = g->size;
    if (i<0 || i>=size || j<0 || j>=size) {
        fprintf(stderr, "Erreur : indices de la cellules en dehors des dimensions de la grille.\n");
        exit(EXIT_FAILURE);
    }
    if (check_char(v) == false) {
        fprintf(stderr, "Erreur : le caractère dans la cellule n'est pas valide.\n");
        exit(EXIT_FAILURE);
    }
    // printf("set_cell(%d, %d, '%c')\n", i, j, v); // <-- debug
    g->grid[i * size + j] = v; // la cellule prend la valeur v si tout est correct juste avant
}


char get_cell(int i, int j, grid_t *g) {
    int size = g->size;
    if (i<0 || i>=size || j<0 || j>=size) {
        fprintf(stderr, "Erreur : indices de la cellules en dehors des dimensions de la grille.\n");
        exit(EXIT_FAILURE);
    }
    if (check_char(g->grid[i * size + j]) == false) {
        fprintf(stderr, "Erreur : le caractère dans la cellule n'est pas valide.\n");
        exit(EXIT_FAILURE);
    }
    return g->grid[i * size + j];
}


// je définis two_similar_line et two_similar_col pour aider à vérifier le point c dans la fonction is_consistent :

bool two_similar_line(int i1, int i2, grid_t *g) {
    int size = g->size;
    int j = 0;
    /* si il y a encore des cellules vides dans la ligne, la grille n'a pas finie d'être remplie,
        on ne peut pas conclure si les colonnes sont égales ou pas */
    while(j<size && (g->grid[i1 * size + j] == g->grid[i2 * size + j]) && g->grid[i1 * size + j] != '_') {
        j++;
        if (j == size) { // ça veut dire qu'on a vérifié tous les éléments des lignes i1 et i2 et qu'ils étaient égaux aux mêmes positions j comme on est pas sorti de la boucle
            return true; // donc les deux lignes sont similaires
        }
    }
    return false;
}

bool two_similar_col(int j1, int j2, grid_t *g) {
    int size = g->size;
    int i = 0;
    /* si il y a encore des cellules vides dans la colonnes, la grille n'a pas finie d'être remplie,
        on ne peut pas conclure si les colonnes sont égales ou pas */
    while(i<size && (g->grid[i * size + j1] == g->grid[i * size + j2]) && (g->grid[i*size + j1])!='_') {
        i++;
        if (i == size) { // ça veut dire qu'on a vérifié tous les éléments des colonnes j1 et j2 et qu'ils étaient égaux aux mêmes positions i comme on est pas sorti de la boucle
            return true; // donc les deux colonnes sont similaires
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
        if (compteur_line_0 > size/2 || compteur_line_1 > size/2){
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
        if (compteur_col_0 > size/2 || compteur_col_1 > size/2){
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

    for (int i1 = 0; i1 < size-1; i1++){ // i1 va jusqu'à size-2 car après ça met i2 = i1 + 1 (pour pas sortir des de la grille)
        for (int i2 = i1 + 1; i2 < size; i2++) { // pour éviter de comparer une nouvelle fois 2 lignes déjà comparées avant je met i2 = i1 + 1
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

    for (int e = 0; e < size*size; e++) { // parcours toutes les cellules du tableau de taille size*size (comme j'ai choisi de faire un tableau en 1D)
        if (g->grid[e] == '_') { // ça veut dire qu'une cellule n'a pas été remplie
            return false;
        }
    }
    if(!is_consistent(g)) {
        return false;
    }
    return true;
}