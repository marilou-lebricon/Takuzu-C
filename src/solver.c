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

/*
 * Choisit une cellule vide '_' et un bit (0 ou 1) aléatoire.
 * Je pourrai remplacer la logique de sélection par une heuristique plus fine plus tard 
 (j'en ai commcée une, laissée en brouillon dans un fichier .txt)

*/

/*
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
                    c.choice = (rand() % 2) ? '1' : '0'; // '0' ou '1'
                    return c;
                }
                count++;
            }
        }
    }

    fprintf(stderr, "takuzu: error: grid_choice failed unexpectedly!\n");
    exit(EXIT_FAILURE);
}
*/

choice_t grid_choice(grid_t *grid) {
    if (!grid || !grid->grid) {
        fprintf(stderr, "takuzu: error: grid_choice called with unallocated grid!\n");
        exit(EXIT_FAILURE);
    }

    int size = grid->size;
    int min_neighbors = size * size; // init grand
    int best_i = -1, best_j = -1;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (grid->grid[i * size + j] != '_')
                continue;

            // compter les voisins libres autour
            int free_neighbors = 0;
            if (i > 0 && grid->grid[(i-1)*size + j] == '_') free_neighbors++;
            if (i < size-1 && grid->grid[(i+1)*size + j] == '_') free_neighbors++;
            if (j > 0 && grid->grid[i*size + (j-1)] == '_') free_neighbors++;
            if (j < size-1 && grid->grid[i*size + (j+1)] == '_') free_neighbors++;

            // diagonales si tu veux les compter aussi :
            // if (i>0 && j>0 && grid->grid[(i-1)*size+(j-1)]=='_') free_neighbors++;
            // ...

            if (free_neighbors < min_neighbors) {
                min_neighbors = free_neighbors;
                best_i = i;
                best_j = j;
            }
        }
    }

    if (best_i == -1 || best_j == -1) {
        fprintf(stderr, "takuzu: error: grid_choice failed unexpectedly!\n");
        exit(EXIT_FAILURE);
    }

    choice_t c;
    c.row = best_i;
    c.column = best_j;
    c.choice = (rand() % 2) ? '1' : '0'; // choix aléatoire parmi '0' et '1'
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
    //printf("[DEBUG] The grid is consistent after heuristics! Grid after heuristics is:\n");
    //grid_print(grid, stdout);
    //printf("\n");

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
        //printf("[DEBUG] Attempting choice:\n");
        //grid_choice_print(local_choice, stdout);
        //grid_print(&copy, stdout);
        //printf("\n");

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



void grid_solver_backtrack_all_solutions(grid_t *grid, int *solution_count) {
    if (!grid) 
        return;

    // Application des heuristiques
    bool changed;
    do {
        changed = apply_heuristics(grid);
    } while (changed);

    // vérification de la cohérence après heuristiques (branche morte si incohérente)
    if (!is_consistent(grid)) {
        return ; // branche morte, on ne continue pas
    }

    //printf("[DEBUG] Grid consistent after heuristics (ALL SOLUTIONS). Current grid:\n");
    //grid_print(grid, stdout);
    //printf("\n");

    // vérification : si la grille est remplie ou non
    int size = grid->size;
    bool filled = true;
    for (int k = 0; k < size * size; k++) {
        if (grid->grid[k] == '_') {
            filled = false;
            break;
        }
    }

    // Si remplie et valide --> solution trouvée
    if (filled) {
        if (is_valid(grid)) {
            (*solution_count)++;
            printf("Solution %d\n", *solution_count);
            printf("Grid for solution %d\n", *solution_count);
            grid_print(grid, stdout);
            printf("\n");
        }
        return; // retourner pour continuer à explorer d'autres branches
    }

    // Sinon grille incomplète --> choisir une cellule
    choice_t choice = grid_choice(grid);

    for (int attempt = 0; attempt < 2; attempt++) {

        choice_t local_choice = choice;

        // Inverser la valeur pour le second essai
        if (attempt == 1) {
            local_choice.choice = (local_choice.choice == '0' ? '1' : '0');
        }

        //printf("[DEBUG] Attempting choice (ALL SOLUTIONS):\n");
        //grid_choice_print(local_choice, stdout);

        // Copier la grille
        grid_t copy;
        copy.grid = NULL;
        grid_copy(grid, &copy);

        // Appliquer le choix
        grid_choice_apply(&copy, local_choice);

        //printf("[DEBUG] Grid after applying choice:\n");
        //grid_print(&copy, stdout);
        //printf("\n");

        // vérification de la cohérence avant récursion
        if (is_consistent(&copy)) {
            // 9) Récursion
            grid_solver_backtrack_all_solutions(&copy, solution_count);
        }

        // Retour arrière : libérer copie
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
        printf("Number of solutions: %d\n", solution_count);
        return NULL; // la consigne dit que grid_solver peut retourner NULL dans ce mode

    } 
    else {
        fprintf(stderr, "takuzu: error: unknown mode '%c'\n", mode);
        return NULL;
    }
}


/*
grid_t *grid_solver(grid_t *grid, const char mode) {

    if (!grid) {
        fprintf(stderr, "takuzu: error: grid_solver called with NULL grid\n");
        return NULL;
    }

    if (mode == 'o') {
        // Mode "toutes solutions"
        printf("[DEBUG] Starting grid_solver in 'all solutions' mode\n");
        int solution_count = 0;
        grid_solver_all_solutions_backtrack(grid, &solution_count);
        printf("Nombre de solutions : %d\n", solution_count);
        return NULL; // retourne NULL car toutes les solutions ont été affichées
    }

    // Mode classique : recherche d'une seule solution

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
        if (!filled) { // si grille non-remplie --> faire choix arbitraire
            grid_t gd;
            gd.grid = NULL; // initialisation avant copie
            grid_copy(grid, &gd); // copie de la grille d'origine

            choice = grid_choice(&gd); // <- passe un pointeur
            grid_choice_apply(&gd, choice); // <- passe un pointeur

            bool changed = false;
            do { // boucle do while pour appliquer toutes les heuristiques une première fois ...
                changed = apply_heuristics(&gd);
            } while(changed); // ... puis recommence tant que la grille est modifiée par les heuristiques

            // recopier le résultat dans la grille principale :
            memcpy(grid->grid, gd.grid, grid->size * grid->size * sizeof(char));
            free(gd.grid); // libérer la mémoire de la copie

        }

    } while(!filled);
    
    return grid;
}
    */