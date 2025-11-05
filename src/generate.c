#include "generate.h"


char list_zero_or_one[2] = {'0', '1'};
int list_valide_size[5] = {4, 8, 16, 32, 64};

char zero_or_one() {
    return list_zero_or_one[rand()%2]; // choisi aléatoirement un élément d'une liste donnée (tableau 1D) de taille n
}

void grid_generation(grid_t *g) { // size : taille de la grille rentrée par l'utilisateur pour génrérer la grille

    if (g == NULL || g->grid == NULL) {
        fprintf(stderr, "takuzu: error: grid_generation called with unallocated grid!\n");
        exit(EXIT_FAILURE);
    }

    int size = g->size;

    // initialisation : on remplie toutes les cellules de la grille par '_' avant de placer des '0' et les '1' aléatoirement
    for (int k = 0; k<size*size; k++) {
        g->grid[k] = '_';
    }

    int i;
    int j;
    int compteur = 0; // compte le nombre de '0' et de '1' dans la grille
    double pourcentage = 0; // initialisation du pourcentage de '0' et de '1' dans la grille

    while (pourcentage < N) { // tant que la grille n'est pas remplie à N %

        // remplie aléatoirement par '0', '1' ou '_' une cellule de la grille choisie aléatoirement également :
        i = rand()%size;
        j = rand()%size;

        // Si la cellule est déjà remplie, on passe
        if (g->grid[i * size + j] != '_')
            continue;

        g->grid[i * size + j] = zero_or_one();

        if (!is_consistent(g)) {
            g->grid[i * size + j] = '_'; // si après modification ça rend la grille inconhérente, on annule la modification
            continue; // pour pas rajouter +1 au compteur
        }
        compteur++;
        pourcentage = (100.0 * compteur) / (size * size); // pourcentage réel
    }
}