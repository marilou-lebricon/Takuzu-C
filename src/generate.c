#include "generate.h"


char list_zero_or_one[2] = {'0', '1'};

// retourne '0' ou '1' aléatoirement
char zero_or_one() {
    return list_zero_or_one[rand() % 2];
}

// Remplit une grille complète valide avec le solver
void fill_grid_randomly(grid_t *g) {
    if (!g || !g->grid) return;

    // On initialise la grille à vide
    int size = g->size;
    for (int i = 0; i < size*size; i++)
        g->grid[i] = '_';

    // On utilise le solver pour remplir la grille complètement
    grid_t *solution = grid_solver(g, 'O');
    if (!solution) {
        fprintf(stderr, "takuzu: error: cannot generate a complete solution!\n");
        exit(EXIT_FAILURE);
    }

    memcpy(g->grid, solution->grid, size*size);
    free(solution->grid);
    free(solution);
}


// Vérifie combien de solutions il y a, sans afficher quoi que ce soit (grid_solver_backtrack_all_solutions)
// différence : on modifie directement la grille --> évite la création/libérations de mémoires de copies --> +rapide
void grid_count_solutions(grid_t *grid, int *solution_count) {
    if (!grid || *solution_count >= 2) // Modification : arrêt rapide si déjà >=2 solutions 
        return;

    bool changed;
    do {
        changed = apply_heuristics(grid);
    } while (changed);

    if (!is_consistent(grid))
        return;

    int size = grid->size;
    bool filled = true;
    for (int k = 0; k < size*size; k++) {
        if (grid->grid[k] == '_') {
            filled = false;
            break;
        }
    }

    if (filled) {
        if (is_valid(grid)) {
            (*solution_count)++;
        }
        return;
    }

    choice_t choice = grid_choice(grid);
    for (int attempt = 0; attempt < 2; attempt++) {
        choice_t local_choice = choice;
        if (attempt == 1)
            local_choice.choice = (local_choice.choice == '0' ? '1' : '0');

        // Appliquer le choix directement sur la grille originale
        grid->grid[local_choice.row * size + local_choice.column] = local_choice.choice;

        if (is_consistent(grid)) {
            grid_count_solutions(grid, solution_count);
        }

        // Retour arrière
        grid->grid[local_choice.row * size + local_choice.column] = '_';
    }
}


void generate_unique(grid_t *g) {
    if (!g || !g->grid) {
        fprintf(stderr, "takuzu: error: generate_unique called with unallocated grid!\n");
        exit(EXIT_FAILURE);
    }

    int size = g->size;
    int total_cells = size * size;

    // Étape 1 : remplir la grille complète avec le solver
    for (int k = 0; k < total_cells; k++)
        g->grid[k] = '_';

    grid_t *solution = grid_solver(g, 'O');
    if (!solution) {
        fprintf(stderr, "takuzu: error: cannot generate a full solution!\n");
        exit(EXIT_FAILURE);
    }
    memcpy(g->grid, solution->grid, total_cells);
    free(solution->grid);
    free(solution);

    // Étape 2 : créer une liste de positions aléatoires
    int *positions = malloc(total_cells * sizeof(int));
    for (int k = 0; k < total_cells; k++)
        positions[k] = k;

    for (int k = total_cells - 1; k > 0; k--) { // Fisher-Yates
        int r = rand() % (k + 1);
        int tmp = positions[k];
        positions[k] = positions[r];
        positions[r] = tmp;
    }

    // Étape 3 : retirer les cases tout en garantissant l'unicité
    time_t start = time(NULL);

    for (int idx = 0; idx < total_cells; idx++) {
        if (difftime(time(NULL), start) > MAX_SECONDS)
            break; // arrêt si dépassement de temps

        int pos = positions[idx];
        int i = pos / size;
        int j = pos % size;
        char old = g->grid[i*size + j];

        g->grid[i*size + j] = '_';

        // Tester si l'autre valeur crée une solution alternative
        char opposite = (old == '0' ? '1' : '0');

        grid_t tmp;
        tmp.size = size;
        tmp.grid = malloc(total_cells);
        memcpy(tmp.grid, g->grid, total_cells);

        tmp.grid[i*size + j] = opposite;
        grid_t *alt = grid_solver(&tmp, 'O');
        free(tmp.grid);

        if (alt != NULL) {
            // une autre solution existe : remettre l'ancienne valeur
            g->grid[i*size + j] = old;
            free(alt->grid);
            free(alt);
        }
        // sinon, unicité conservée : on laisse '_'
    }

    free(positions);
}

// parfois impossible d’atteindre exactement N % si trop de cases sont "indispensables" pour l’unicité


// Fonction principale de génération
void grid_generation(grid_t *g, int unique) {

    if (!g || !g->grid) {
        fprintf(stderr, "takuzu: error: grid_generation called with unallocated grid!\n");
        exit(EXIT_FAILURE);
    }

    if (unique) {
        generate_unique(g);
        return;
    }

    // mode classique :

    int size = g->size;
    int total_cells = size * size;

    // Étape 1 : initialiser la grille vide
    for (int k = 0; k < total_cells; k++)
        g->grid[k] = '_';

    // Étape 2 : générer une grille complète valide
    grid_t *solution = grid_solver(g, 'O');
    if (!solution) {
        fprintf(stderr, "takuzu: error: cannot generate a full solution!\n");
        exit(EXIT_FAILURE);
    }

    // Copier la solution dans g
    memcpy(g->grid, solution->grid, total_cells);

    // Étape 3 : créer une liste de positions aléatoires
    int *positions = malloc(total_cells * sizeof(int));
    for (int k = 0; k < total_cells; k++)
        positions[k] = k;

    // Mélange simple des positions
    for (int k = 0; k < total_cells; k++) {
        int r = rand() % total_cells;
        int tmp = positions[k];
        positions[k] = positions[r];
        positions[r] = tmp;
    }

    // Étape 4 : retirer les cases progressivement tant que remplissage > N%
    int compteur = total_cells; // cases encore remplies
    int idx = 0;
    double pourcentage = 100.0; // pourcentage initialisé à 100%

    while (pourcentage > N && idx < total_cells) {
        int pos = positions[idx];
        char old = g->grid[pos];
        g->grid[pos] = '_';

        // Vérifier le nombre de solutions
        grid_t tmp;
        tmp.size = size;
        tmp.grid = malloc(total_cells);
        memcpy(tmp.grid, g->grid, total_cells);

        int solutions = 0;
        grid_count_solutions(&tmp, &solutions);
        free(tmp.grid);

        if (solutions < 1) {
            g->grid[pos] = old; // remettre la valeur pour garder au moins une solution
        } 
        else {
            compteur--; // case retirée avec succès
        }
        idx++;
        pourcentage = (100.0 * compteur) / total_cells;
    }

    free(solution->grid);
    free(solution);
    free(positions);
}
