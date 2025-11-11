#include "solver.h"

void grid_choice_apply(grid_t *grid, const choice_t choice) {

    if (grid == NULL || grid->grid == NULL) {
        fprintf(stderr, "takuzu: error: grid_choice_apply called with unallocated grid!\n");
        exit(EXIT_FAILURE);
    }
    int size = grid->size;
    int i = choice.row;
    int j = choice.column;
    char c = choice.choice;

    if (i<0 || i>=size || j<0 || j>=size) {
        fprintf(stderr, "takuzu: error: The 'choice' structure contains indices outside the grid's dimensions!\n");
        exit(EXIT_FAILURE);
    }

    if (c != 0 && c != 1) { // pas de ' ' autour de 0 et 1 car on travaille avec les bits du caractère c
        fprintf(stderr, "takuzu: error: The 'choice' structure contains an invalid bit! Only 0 or 1 are allowed.\n");
        exit(EXIT_FAILURE);
    }

    grid->grid[i*size + j] = c;
}

void grid_choice_print(const choice_t choice, FILE *fd) {
    fprintf(fd, "choice: row=%d, column=%d, bit=%d\n", choice.row, choice.column, choice.choice);
}

/*
 * Choisit une cellule vide '_' et un bit (0 ou 1) aléatoire.
 * Je pourrai remplacer la logique de sélection par une heuristique plus fine plus tard 
 (j'en ai commcée une, laissée en brouillon dans un fichier .txt)
 
*/

choice_t grid_choice(grid_t *grid) {
    if (grid == NULL || grid->grid == NULL) {
        fprintf(stderr, "takuzu: error: grid_choice called with unallocated grid!\n");
        exit(EXIT_FAILURE);
    }

    int size = grid->size;
    int empty_count = 0;

    // Compter les cellules vides
    for (int i = 0; i < size * size; i++) {
        if (grid->grid[i] == '_')
            empty_count++;
    }

    if (empty_count == 0) {
        fprintf(stderr, "takuzu: error: no empty cells left in grid_choice!\n");
        exit(EXIT_FAILURE);
    }

    // Choix aléatoire d'une cellule vide
    int target = rand() % empty_count;
    int count = 0;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (grid->grid[i * size + j] == '_') {
                if (count == target) {
                    choice_t c;
                    c.row = i;
                    c.column = j;
                    c.choice = rand() % 2; // 0 ou 1
                    return c;
                }
                count++;
            }
        }
    }

    fprintf(stderr, "takuzu: error: grid_choice failed unexpectedly!\n");
    exit(EXIT_FAILURE);
}


/////////////////////////////////////////////////////////////////////////////////

static char list_zero_or_one[2] = {'0', '1'};

static char zero_or_one() {
    return list_zero_or_one[rand()%2]; // choisi aléatoirement un élément d'une liste donnée (tableau 1D) de taille n
}

static int aleatory_value_intList(int *list, int size) {

    if (size <= 0) {
        fprintf(stderr, "takuzu: error: empty list in aleatory_value_intList\n");
        exit(EXIT_FAILURE);
    }
    return list[rand()%size];
}

/* ////////////////////////////////////////////////////////////////////////////////////////////:
choice_t grid_choice(grid_t *grid) {
    choice_t choice;
    int nombre_best_rows;
    int nombre_best_cols;
    int *best_rows = best_rows_for_choice(grid, &nombre_best_rows);
    int *best_cols = best_columns_for_choice(grid, &nombre_best_cols);

    choice.row = aleatory_value_intList(best_rows, nombre_best_rows);
    choice.column = aleatory_value_intList(best_cols, nombre_best_cols);
    choice.choice = zero_or_one();
    printf("[DEBUG] grid_choice() => ");
    grid_choice_print(choice, stdout);

    // À la fin, libération de la mémoire :
    free(best_rows);
    free(best_cols);

    return choice;
}

////////////////////////////////////////////////////////////////////////////////////////////// */


grid_t *grid_solver(grid_t *grid, const char mode) {

    if (!grid) {
        fprintf(stderr, "takuzu: error: grid_solver called with NULL grid\n");
        return NULL;
    }

    printf("[DEBUG] Starting grid_solver (mode=%c)\n", mode);

    int size = grid->size;
    bool filled = false;
    choice_t choice;

    do {

        bool changed = false;
        do { // boucle do while pour appliquer toutes les heuristiques une première fois ...
            changed = apply_heuristics(grid);
        } while(changed); // ... puis recommence tant que la grille est modifiée par les heuristiques

        filled = true;
        for (int k = 0; k<size*size; k++) {
            if (grid->grid[k] == '_') {
                filled = false;
                break;
            }
        }
        if (!filled) {
            choice = grid_choice(grid);
            grid_choice_apply(grid, choice);
        }

    } while(!filled);
    
    return grid;
}