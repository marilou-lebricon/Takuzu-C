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

    if (c != '0' && c != '1') {
        fprintf(stderr, "takuzu: error: invalid choice value '%c'. Must be '0' or '1'.\n", c);
        exit(EXIT_FAILURE);
    }

    grid->grid[i*size + j] = c;
}

void grid_choice_print(const choice_t choice, FILE *fd) {
    fprintf(fd, "choice: row=%d, column=%d, bit=%c\n", choice.row, choice.column, choice.choice);
}


choice_t grid_choice(grid_t *grid) {
    if (!grid || !grid->grid) {
        fprintf(stderr, "takuzu: error: grid_choice called with unallocated grid!\n");
        exit(EXIT_FAILURE);
    }

    int size = grid->size;
    int min_neighbors = size*size + 1;
    int best_i = -1, best_j = -1;

    // Parcours des cellules vides
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (grid->grid[i*size + j] != '_') continue;

            int free_neighbors = 0;
            if (i > 0 && grid->grid[(i-1)*size + j] == '_') free_neighbors++;
            if (i < size-1 && grid->grid[(i+1)*size + j] == '_') free_neighbors++;
            if (j > 0 && grid->grid[i*size + (j-1)] == '_') free_neighbors++;
            if (j < size-1 && grid->grid[i*size + (j+1)] == '_') free_neighbors++;

            if (free_neighbors < min_neighbors) {
                min_neighbors = free_neighbors;
                best_i = i;
                best_j = j;
            }
        }
    }

    // Sécurité : s'il reste des cellules vides mais que best_i n'a jamais été assigné
    if (best_i == -1 || best_j == -1) {
        // Choisir **n’importe quelle cellule vide** (aléatoire)
        for (int i = 0; i < size*size; i++) {
            if (grid->grid[i] == '_') {
                best_i = i / size;
                best_j = i % size;
                break;
            }
        }
    }

    choice_t c;
    c.row = best_i;
    c.column = best_j;
    c.choice = (rand() % 2) ? '1' : '0';
    return c;
}


grid_t *grid_solver_backtrack_one_solution(grid_t *grid) {

    if (!grid) return NULL;

    // Appliquer les heuristiques
    bool changed;
    do {
        changed = apply_heuristics(grid);
    } while (changed);

    // Vérifier cohérence après heuristiques
    if (!is_consistent(grid)) {
        // branche morte, on ne continue pas dans cette direction
        return NULL;
    }

    int size = grid->size;
    bool filled = true;
    for (int k = 0; k < size*size; k++) { // grille remplie à 100% --> filled = true
        if (grid->grid[k] == '_') {
            filled = false;
            break;
        }
    }

    // Grille complète => renvoyer la grille, fin de l'algo
    if (filled) {
        if (!is_valid(grid)) {
            fprintf(stderr, "Error: Grid seems full but invalid!\n");
            exit(EXIT_FAILURE); // sécurité : pas de solution incohérente
        }
        // Crée une vraie copie de la grille à retourner
        grid_t *res = malloc(sizeof(grid_t));
        res->size = grid->size;
        res->grid = malloc(grid->size * grid->size * sizeof(char));
        memcpy(res->grid, grid->grid, grid->size * grid->size * sizeof(char));

        return res;
    }

    // Grille incomplète => choisir une cellule
    choice_t choice = grid_choice(grid);

    for (int attempt = 0; attempt < 2; attempt++) {

        // Création d'une copie locale du choix
        choice_t local_choice = choice;
        grid_t copy;
        copy.grid = NULL; // pour éviter free() sur pointeur indéfini
        grid_copy(grid, &copy); // copie profonde de la grille

        // Si c’est le deuxième essai, on inverse la valeur
        if (attempt == 1) {
            local_choice.choice = (local_choice.choice == '0' ? '1' : '0'); // Inverse la valeur de la cellule pour le second essai
        }

        grid_choice_apply(&copy, local_choice);

        // Vérifier la consistance avant récursion
        if (!is_consistent(&copy)) {
            free(copy.grid); // libérer la copie si incohérente
            continue; // passer au second essai
        }

        // Récursion
        grid_t *res = grid_solver_backtrack_one_solution(&copy);
        
        if (res) {
            // On doit libérer uniquement copy.grid (et pas res qui est la solution) :
            if (copy.grid != NULL && res->grid != copy.grid)
                free(copy.grid);

            return res; // solution trouvée
        }

        free(copy.grid); // retour arrière si pas de solution
    }
    
    return NULL; // aucune solution pour cette branche
}


#define MAX_SOLUTIONS 10

void grid_solver_backtrack_all_solutions(grid_t *grid, int *solution_count) {
    if (!grid)
        return;


    // Appliquer les heuristiques
    bool changed;
    do {
        changed = apply_heuristics(grid);
    } while (changed);

    // Vérifier cohérence après heuristiques
    if (!is_consistent(grid))
        return; // branche morte

    int size = grid->size;
    bool filled = true;
    for (int k = 0; k < size * size; k++) {
        if (grid->grid[k] == '_') {
            filled = false;
            break;
        }
    }

    // Si la grille est remplie et valide
    if (filled) {
        if (is_valid(grid)) {
            (*solution_count)++;
            printf("Solution %d:\n", *solution_count);
            grid_print(grid, stdout);
            
            printf("\n");
        }

        // Limite de solutions
        if (*solution_count >= MAX_SOLUTIONS) {
            printf("The grid has a number of solutions greater than or equal to %d\n", MAX_SOLUTIONS);
            return;
        }
        return;
    }

    // Choisir une cellule vide
    choice_t choice = grid_choice(grid);
    if (grid->grid[choice.row * size + choice.column] != '_')
        return; // sécurité : pas de progression possible

    // Essayer les deux valeurs possibles
    for (int attempt = 0; attempt < 2; attempt++) {
        choice_t local_choice = choice;
        if (attempt == 1)
            local_choice.choice = (local_choice.choice == '0' ? '1' : '0');

        // Copier la grille
        grid_t copy;
        copy.grid = NULL;
        grid_copy(grid, &copy);

        // Appliquer le choix
        grid_choice_apply(&copy, local_choice);

        // Vérifier cohérence avant récursion
        if (is_consistent(&copy) && *solution_count < MAX_SOLUTIONS)
            grid_solver_backtrack_all_solutions(&copy, solution_count);

        // Libérer copie
        free(copy.grid);
    }
}


// mode : 'O' = one solution, 'A' = all solutions
grid_t *grid_solver(grid_t *grid, const char mode) {
    if (!grid) return NULL;

    if (mode == 'O') { // mode 1 solution
        return grid_solver_backtrack_one_solution(grid);
    } 
    else if (mode == 'A') { // mode toutes solutions
        int solution_count = 0;
        printf("Searching for all solutions...\n\n");
        grid_solver_backtrack_all_solutions(grid, &solution_count);
        if (solution_count < MAX_SOLUTIONS) {
            printf("Number of solutions: %d\n", solution_count);
        }
        return NULL; // la consigne dit que grid_solver peut retourner NULL dans ce mode

    } 
    else {
        fprintf(stderr, "takuzu: error: unknown mode '%c'\n", mode);
        return NULL;
    }
}