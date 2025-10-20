#include "grid_io.h"

#define MAX_GRID_SIZE 64


bool valid_grid_size(int size) {
    return size == 4 || size == 8 || size == 16 || size == 32 || size == 64;
}

void process_line(grid_t *g, char *line, int line_length, int index_significative_line,
                  bool *determined_size, int *grid_size, bool *grid_allocated,
                  char *filename, int index_file_line) {

    if (!(*determined_size)) {
        *grid_size = line_length;
        *determined_size = true;

        if (!valid_grid_size(*grid_size)) {
            fprintf(stderr, "takuzu: error: '%s': grid size %d is invalid at line %d!\n",
                    filename, *grid_size, index_file_line);
            exit(EXIT_FAILURE);
        }

        grid_allocate(g, *grid_size);
        *grid_allocated = true;
    } else {
        if (line_length != *grid_size) {
            fprintf(stderr, "takuzu: error: '%s': line %d is malformed (wrong number of columns)\n",
                    filename, index_file_line);
            if (*grid_allocated) {
                grid_free(g);
                *grid_allocated = false;
            }
            exit(EXIT_FAILURE);
        }
    }

    if (index_significative_line >= MAX_GRID_SIZE) {
        fprintf(stderr, "takuzu: error: '%s': grid has too many lines!\n", filename);
        if (*grid_allocated) {
            grid_free(g);
            *grid_allocated = false;
        }
        exit(EXIT_FAILURE);
    }

    for (int j = 0; j < *grid_size; j++) {
        set_cell(index_significative_line, j, g, line[j]);
    }
}

void file_parser(grid_t *g, char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: cannot open file %s.\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_GRID_SIZE];
    int index_significative_char = 0;
    int index_significative_line = 0;
    int grid_size = 0;
    bool determined_size = false;
    bool grid_allocated = false;
    int c;
    bool last_was_separator = true; // pour vérifier si on a au moins un séparateur entre chaque caractères
    int index_file_line = 1;

    while ((c = fgetc(file)) != EOF) {

        // Gestion des commentaires (# jusqu'à la fin de la ligne)
        if (c == '#') {
            while ((c = fgetc(file)) != EOF && c != '\n') {
                // skip tout jusqu'au '\n'
            }
            // Le '\n' a été lu ou EOF atteint
            if (c == '\n') {
                index_file_line++;
                if (index_significative_char != 0) {
                    // Ligne significative + commentaire : on traite la ligne
                    process_line(g, line, index_significative_char, index_significative_line,
                                 &determined_size, &grid_size, &grid_allocated, filename, index_file_line - 1);
                    index_significative_line++;
                    index_significative_char = 0;
                }
                last_was_separator = true; // On commence une nouvelle ligne -> autorise un caractère directement
            }
            continue;
        }

        if (c == '\n') {
            if (index_significative_char > 0) {
                process_line(g, line, index_significative_char, index_significative_line,
                             &determined_size, &grid_size, &grid_allocated, filename, index_file_line);
                index_significative_line++;
                index_significative_char = 0;
            }
            index_file_line++;
            last_was_separator = true; // On commence une nouvelle ligne -> autorise un caractère directement
            continue;
        }

        // Ignorer espaces et tabulations
        if (c == ' ' || c == '\t') {
            last_was_separator = true;
            continue;
        }
        if (check_char(c) && !last_was_separator) { // rappel : si on a check_char(c) == true -> c = '_','0' ou '1'
            fprintf(stderr, "takuzu: error: '%s': missing separator at line %d!\n", filename, index_file_line);
            fclose(file);
            if (grid_allocated) {
                grid_free(g);
                grid_allocated = false;
            }
            exit(EXIT_FAILURE);
        }
        
        // Vérifier caractères valides
        if (!check_char(c)) {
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

        if (determined_size && index_significative_char >= grid_size) {
            fprintf(stderr, "takuzu: error: '%s': line %d too long (exceeds grid size %d)\n",
                    filename, index_file_line, grid_size);
            fclose(file);
            if (grid_allocated) {
                grid_free(g);
                grid_allocated = false;
            }
            exit(EXIT_FAILURE);
        }

        if (index_significative_char >= MAX_GRID_SIZE) {
            fprintf(stderr, "takuzu: error: '%s': line %d too long (exceeds MAX_GRID_SIZE)\n", filename, index_file_line);
            fclose(file);
            if (grid_allocated) {
                grid_free(g);
                grid_allocated = false;
            }
            exit(EXIT_FAILURE);
        }

        line[index_significative_char++] = (char)c;
    }

    // Traiter la dernière ligne si le fichier ne se termine pas par '\n'
    if (index_significative_char > 0) {
        process_line(g, line, index_significative_char, index_significative_line,
                     &determined_size, &grid_size, &grid_allocated, filename, index_file_line);
        index_significative_line++;
    }

    // Vérifier que le nombre de lignes correspond à la taille de la grille
    if (determined_size && index_significative_line < grid_size) {
        int missing_lines = grid_size - index_significative_line;
        fprintf(stderr, "takuzu: error: '%s': grid has %d missing lines!\n", filename, missing_lines);
        fclose(file);
        if (grid_allocated) {
            grid_free(g);
            grid_allocated = false;
        }
        exit(EXIT_FAILURE);
    }

    if (determined_size && index_significative_line > grid_size) {
        int extra_lines = index_significative_line - grid_size;
        fprintf(stderr, "takuzu: error: '%s': grid has %d extra lines!\n", filename, extra_lines);
        fclose(file);
        if (grid_allocated) {
            grid_free(g);
            grid_allocated = false;
        }
        exit(EXIT_FAILURE);
    }

    fclose(file);
}
