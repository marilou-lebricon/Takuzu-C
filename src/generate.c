#include "generate.h"

/*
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

*/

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

/*
// Génère une grille avec solution unique
void generate_unique(grid_t *g) {
    fill_grid_randomly(g);  // étape 1 : générer une solution complète
    int size = g->size;

    // étape 2 : supprimer aléatoirement des cases tout en gardant l'unicité
    for (int k = 0; k < size*size; k++) {
        int i = rand() % size;
        int j = rand() % size;
        if (g->grid[i*size + j] == '_') continue;

        char tmp = g->grid[i*size + j];
        g->grid[i*size + j] = '_';

        // Vérifier unicité avec le solver
        grid_t copy;
        copy.size = size;
        copy.grid = malloc(size*size);
        memcpy(copy.grid, g->grid, size*size);

        int solutions = 0;
        grid_solver_backtrack_all_solutions(&copy, &solutions); // compte le nombre de solutions
        free(copy.grid);

        if (solutions != 1)
            g->grid[i*size + j] = tmp; // remettre la case si unicité perdue
    }
}
*/

/*
void generate_unique(grid_t *g) {

    int size = g->size;

    // générère une solution complète
    for (int i = 0; i < size*size; i++)
        g->grid[i] = '_';

    grid_t *solution = grid_solver(g, 'O');
    if (!solution) {
        fprintf(stderr, "takuzu: error: cannot generate base full grid\n");
        exit(EXIT_FAILURE);
    }

    memcpy(g->grid, solution->grid, size*size);
    free(solution->grid);
    free(solution);

    // génère liste des positions mélangées
    int total = size * size;
    int *order = malloc(total * sizeof(int));
    for (int i = 0; i < total; i++)
        order[i] = i;

    for (int i = total - 1; i > 0; i--) { // Fisher-Yates
        int j = rand() % (i+1);
        int tmp = order[i];
        order[i] = order[j];
        order[j] = tmp;
    }

    // essaye de retirer chaque case
    for (int k = 0; k < total; k++) {

        int idx = order[k];
        int i = idx / size;
        int j = idx % size;

        char old = g->grid[i*size + j];
        g->grid[i*size + j] = '_';

        char opposite = (old == '0' ? '1' : '0');

        // Test : si on force la case à l'autre valeur, existe-t-il une autre solution ?
        grid_t tmp;
        tmp.size = size;
        tmp.grid = malloc(size*size);
        memcpy(tmp.grid, g->grid, size*size);

        // forcer la case à l’autre valeur
        tmp.grid[i*size + j] = opposite;

        grid_t *alt = grid_solver(&tmp, 'O');
        free(tmp.grid);

        if (alt != NULL) {
            // une autre solution existe : garder la case
            g->grid[i*size + j] = old;
            free(alt->grid);
            free(alt);
        }
        // sinon : unicité respectée --> on laisse '_'
    }

    free(order);
}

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

    // mode classique : remplir partiellement aléatoirement
    int size = g->size;
    for (int i = 0; i < size*size; i++)
        g->grid[i] = '_';

    int compteur = 0;
    double pourcentage = 0.0;

    while (pourcentage < N) { // remplir N% aléatoirement
        int i = rand() % size;
        int j = rand() % size;
        if (g->grid[i*size + j] != '_') continue;

        g->grid[i*size + j] = zero_or_one();
        if (!is_consistent(g)) {
            g->grid[i*size + j] = '_';
            continue;
        }

        compteur++;
        pourcentage = (100.0 * compteur) / (size*size);
    }
}
*/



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

        // Vérifier unicité
        grid_t tmp;
        tmp.size = size;
        tmp.grid = malloc(total_cells);
        memcpy(tmp.grid, g->grid, total_cells);

        int solutions = 0;
        grid_count_solutions(&tmp, &solutions);
        free(tmp.grid);

        if (solutions != 1) {
            g->grid[pos] = old; // remettre la valeur pour garder l'unicité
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

/*
Le problème principal reste que pour certaines grilles, 
il peut être impossible d’atteindre exactement N % si trop de cases 
sont "indispensables" pour garder l’unicité. 

*/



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

    // mode classique : remplir partiellement aléatoirement
    int size = g->size;
    for (int i = 0; i < size*size; i++)
        g->grid[i] = '_';

    int compteur = 0;
    double pourcentage = 0.0;

    while (pourcentage < N) { // remplir N% aléatoirement
        int i = rand() % size;
        int j = rand() % size;
        if (g->grid[i*size + j] != '_') continue;

        g->grid[i*size + j] = zero_or_one();
        if (!is_consistent(g)) {
            g->grid[i*size + j] = '_';
            continue;
        }

        compteur++;
        pourcentage = (100.0 * compteur) / (size*size);
    }
}