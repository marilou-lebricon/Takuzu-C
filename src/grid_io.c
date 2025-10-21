#include "grid_io.h"

bool valid_grid_size(int size) {
    return size == 4 || size == 8 || size == 16 || size == 32 || size == 64; // Toutes les tailles de grilles possibles
}



/* 
Paramètres de process_line :
grid_t *g,                      // La grille dans laquelle on stocke les données
char *line,                     // Ligne à traiter (caractères significatifs uniquement)
int line_length,                // Nombre de caractères significatifs dans cette ligne
int index_significative_line,  // Indice de la ligne dans la grille
bool *determined_size,         // Est-ce que la taille de la grille est déjà connue ?
int *grid_size,                // Taille de la grille (sera déterminée dynamiquement)
bool *grid_allocated,          // Indique si la mémoire de la grille a été allouée
char *filename,                // Nom du fichier (pour afficher les erreurs)
int index_file_line            // Ligne actuelle dans le fichier (pour afficher les erreurs)

Cette fonction traite une ligne significative d’un fichier de grille Takuzu. Elle :
- Détermine la taille de la grille si ce n’est pas encore fait.
- Vérifie que la ligne est bien formée (bonne longueur).
- Alloue la mémoire pour la grille si nécessaire.
- Enregistre les caractères de la ligne dans la grille.
*/

void process_line(grid_t *g, char *line, int line_length, int index_significative_line,
                  bool *determined_size, int *grid_size, bool *grid_allocated,
                  char *filename, int index_file_line) {

    if (!(*determined_size)) { // Dans le cas où la taille n'a pas encore été déterminée :
        *grid_size = line_length;
        *determined_size = true;

        if (!valid_grid_size(*grid_size)) { // Si la taille déterminée ne fait pas partie des tailles possibles : erreur
            fprintf(stderr, "takuzu: error: '%s': grid size %d is invalid at line %d!\n", filename, *grid_size, index_file_line);
            exit(EXIT_FAILURE); // Quitte directement le fichier, et renvoie une erreur
        }

        grid_allocate(g, *grid_size); // alloue la mémoire à la ligne de la grille en cours de construction
        *grid_allocated = true; // "La grille a été allouée" <- Vrai
    } 
    else { // Cas où la taille a déjà été déterminée :
        if (line_length != *grid_size) { // Taille de la ligne ( nombre de caractères significatifs dedans) != taille déterminée : erreur
            fprintf(stderr, "takuzu: error: '%s': line %d is malformed (wrong number of columns)\n", filename, index_file_line);
            if (*grid_allocated) { // Si la grille a été allouée, alors on libère la mémoire avec grid_free
                grid_free(g);
                *grid_allocated = false;
            }
            exit(EXIT_FAILURE);
        }
    }
    //Si le nombre de lignes significatives est supérieur à la taille maximum possible de la grille (64) : erreur :
    if (index_significative_line >= MAX_GRID_SIZE) {
        fprintf(stderr, "takuzu: error: '%s': grid has too many lines!\n", filename);
        if (*grid_allocated) {
            grid_free(g);
            *grid_allocated = false;
        }
        exit(EXIT_FAILURE);
    }

    for (int j = 0; j < *grid_size; j++) { // Chaque caractère de la ligne est copié dans la grille
        set_cell(index_significative_line, j, g, line[j]);
    }
}




void file_parser(grid_t *g, char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: cannot open file %s.\n", filename);
        exit(EXIT_FAILURE);
    }
    // initialisation des variables :
    char line[MAX_GRID_SIZE];
    int index_significant_char = 0; // index du caractère significatif dans la ligne
    int index_significant_line = 0; // index de la ligne significative
    int grid_size = 0; // taille de la grille qui sera déterminée
    bool determined_size = false; // la taille de la grille a été déterminée -> true
    bool grid_allocated = false; // la grille a été allouée -> true
    int c; // caractère du fichier en cours de traitement
    bool last_was_separator = true; // pour vérifier si on a au moins un séparateur entre chaque caractères
    int index_file_line = 1; // index de la ligne du fichier

    while ((c = fgetc(file)) != EOF) {

        // Gestion des commentaires (# jusqu'à la fin de la ligne)
        if (c == '#') {
            while ((c = fgetc(file)) != EOF && c != '\n') {
                // skip tout jusqu'au '\n' ou EOF
            }
            // Le '\n' a été lu ou EOF atteint
            if (c == '\n') {
                index_file_line++;
                if (index_significant_char != 0) {
                    // Ligne significative + commentaire : on traite la ligne
                    process_line(g, line, index_significant_char, index_significant_line,
                                 &determined_size, &grid_size, &grid_allocated, filename, index_file_line - 1);
                    index_significant_line++;
                    index_significant_char = 0; // réinitialisation de l'index du caractère significatif pour la prochaine ligne
                }
                last_was_separator = true; // On commence une nouvelle ligne -> autorise un caractère directement
            }
            continue; // passe directement à la prochaine itération de la boucle
        }

        if (c == '\n') {
            if (index_significant_char > 0) {
                process_line(g, line, index_significant_char, index_significant_line,
                             &determined_size, &grid_size, &grid_allocated, filename, index_file_line);
                index_significant_line++;
                index_significant_char = 0;
            }
            index_file_line++;
            // quand on commence une nouvelle ligne, pas nécessairement besoin de séparateur :
            last_was_separator = true; // on commence nouvelle ligne -> on fait comme si on avait un séparateur
            continue;
        }

        // Ignorer espaces et tabulations
        if (c == ' ' || c == '\t') { // séparateurs possibles : ' ' et '\t'
            last_was_separator = true;
            continue;
        }
        // vérifie qu'on a bien au moins un séparateur entre chaque caractères significatifs de la grille :
        if (check_char(c) && !last_was_separator) { // rappel : si on a check_char(c) == true -> c = '_','0' ou '1'
            fprintf(stderr, "takuzu: error: '%s': missing separator at line %d!\n", filename, index_file_line);
            fclose(file);
            if (grid_allocated) {
                grid_free(g);
                grid_allocated = false;
            }
            exit(EXIT_FAILURE);
        }

        // Vérification des caractères valides :
        if (!check_char(c)) { // si un caractère significatif n'est pas '0', '1' ou '_' : erreur
            fprintf(stderr, "takuzu: error: '%s': wrong character '%c' at line %d!\n", filename, c, index_file_line);
            fclose(file);
            if (grid_allocated) {
                grid_free(g);
                grid_allocated = false;
            }
            exit(EXIT_FAILURE);
        }
        // vérification avec check_char si c est '0' ou '1' ou '_' alors on reinititalise last_separator à false pour la suite
        else { 
            last_was_separator = false;
        }

        // Vérifie que le nombre de caractères significatifs de la ligne ne dépasse pas la taille attendue (si celle-ci a déjà été déterminée) :
        if (determined_size && index_significant_char >= grid_size) {
            fprintf(stderr, "takuzu: error: '%s': line %d too long (exceeds grid size %d)\n",
                    filename, index_file_line, grid_size);
            fclose(file);
            if (grid_allocated) {
                grid_free(g);
                grid_allocated = false;
            }
            exit(EXIT_FAILURE);
        }
        // Vérifie que la ligne ne dépasse pas la taille maximale :
        if (index_significant_char >= MAX_GRID_SIZE) { // MAX_GRID_SIZE = 64 (défini dans grid_io.h)
            fprintf(stderr, "takuzu: error: '%s': line %d too long (exceeds MAX_GRID_SIZE)\n", filename, index_file_line);
            fclose(file);
            if (grid_allocated) {
                grid_free(g);
                grid_allocated = false;
            }
            exit(EXIT_FAILURE);
        }

        line[index_significant_char++] = (char)c; // Ajoute le caractère significatif courant à la ligne en cours de construction
    }

    // Traiter la dernière ligne si le fichier ne se termine pas par '\n' :
    if (index_significant_char > 0) {
        process_line(g, line, index_significant_char, index_significant_line,
                     &determined_size, &grid_size, &grid_allocated, filename, index_file_line);
        index_significant_line++;
    }

    // Vérifier que le nombre de lignes correspond à la taille de la grille (si celle-ci a déjà été déterminée)

    // Cas où il manque des lignes :
    if (determined_size && index_significant_line < grid_size) {
        int missing_lines = grid_size - index_significant_line;
        fprintf(stderr, "takuzu: error: '%s': grid has %d missing lines!\n", filename, missing_lines);
        fclose(file);
        if (grid_allocated) {
            grid_free(g);
            grid_allocated = false;
        }
        exit(EXIT_FAILURE);
    }
    // Cas où il y a trop de lignes : 
    if (determined_size && index_significant_line > grid_size) {
        int extra_lines = index_significant_line - grid_size;
        fprintf(stderr, "takuzu: error: '%s': grid has %d extra lines!\n", filename, extra_lines);
        fclose(file);
        if (grid_allocated) {
            grid_free(g);
            grid_allocated = false;
        }
        exit(EXIT_FAILURE);
    }

    fclose(file); // Fermeture du fichier si aucune erreur n'a été détectée
}
