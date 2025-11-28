#include "takuzu.h"

void print_help() {
    printf("Usage: takuzu [-a|-o FILE|-h] FILE\n"
           "       takuzu -g[SIZE] [-u|-o FILE|-h]\n"
           "Solve or generate takuzu grids of size: 4, 8 16, 32, 64\n"
           "-a, --all             search for all possible solutions\n"
           "-g[N], --generate[=N] generate a grid of size NxN (default:8)\n"
           "-o FILE, --output     write output to FILE\n"
           "-u, --unique          generate a grid with unique solution\n"
           "-h, --help            display this help and exit\n");
}


static bool is_number(const char *s) {
    if (!s || !*s) return false;
    for (int i = 0; s[i]; i++) {
        if (!isdigit((unsigned char)s[i])) return false;
    }
    return true;
}

int main(int argc, char **argv) {

    config_t config = {
        .all = false,
        .unique = false,
        .generator_mode = false,
        .grid_size = 8, // valeur par défaut si -g sans taille donnée
        .input_file = NULL,
        .output_file = NULL,
        .output_stream = stdout // stdout par défaut
    };

    srand(time(NULL)); // initialise la graine pour la génération aléatoire

    static struct option long_options[] = {
        {"help",     no_argument,       0, 'h'},
        {"all",      no_argument,       0, 'a'},
        {"generate", optional_argument, 0, 'g'},
        {"output",   required_argument, 0, 'o'},
        {"unique",   no_argument,       0, 'u'},
        {0, 0, 0, 0}
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "hag::o:u", long_options, NULL)) != -1) {
        switch (opt) {
            case 'h':
                print_help();
                return EXIT_SUCCESS;

            case 'a':
                config.all = true;
                break;

            case 'g':
                config.generator_mode = true;

                const char *size_arg = NULL;
                if (optarg != NULL) {
                    size_arg = optarg;
                } else if (argv[optind] && argv[optind][0] != '-') {
                    size_arg = argv[optind];
                    optind++;
                }

                if (size_arg != NULL) {
                    if (!is_number(size_arg)) {
                        fprintf(stderr, "takuzu: error: invalid argument for -g: %s\n", size_arg);
                        return EXIT_FAILURE;
                    }
                    config.grid_size = atoi(size_arg);
                }

                if (!valid_grid_size(config.grid_size)) {
                    fprintf(stderr, "takuzu: error: invalid grid size %d!\n", config.grid_size);
                    return EXIT_FAILURE;
                }
                break;

            case 'o':
                config.output_file = optarg;
                config.output_stream = fopen(config.output_file, "w");
                if (!config.output_stream) {
                    perror("takuzu: error opening output file");
                    return EXIT_FAILURE;
                }
                break;

            case 'u':
                config.unique = true;
                break;

            case '?': // getopt_long affiche déjà une erreur
            default:
                return EXIT_FAILURE;
        }
    }

    // Détection d'incohérences entre options
    if (config.generator_mode && config.all) {
        printf("takuzu: warning: option 'all' conflict with generator mode, exiting!\n");
        return EXIT_FAILURE;
    }

    if (!config.generator_mode && config.unique) {
        printf("takuzu: warning: option 'unique' conflict with solver mode, exiting!\n");
        return EXIT_FAILURE;
    }

    // génération de grilles
    if (config.generator_mode) {
        grid_t g;
        grid_allocate(&g, config.grid_size);

        printf("Generating a Takuzu grid of size %d...\n", config.grid_size);
        grid_generation(&g, config.unique);

        fprintf(config.output_stream, "Generated Takuzu grid of size %d:\n\n", config.grid_size);
        grid_print(&g, config.output_stream);

        grid_free(&g);

        if (config.output_stream != stdout)
            fclose(config.output_stream);

        return EXIT_SUCCESS;
    }

    // MODE SOLVEUR
    if (!config.generator_mode) {
        if (optind >= argc) {
            fprintf(stderr,"takuzu: error: no input grid given!\n");
            return EXIT_FAILURE;
        }
        config.input_file = argv[optind];

        grid_t g = {.grid = NULL, .size = 0};
        file_parser(&g, config.input_file);  // Charge la grille

        printf("Grid loaded from %s:\n\n", config.input_file);
        grid_print(&g, stdout);

        printf("\n");

        if (!is_consistent(&g)) {
            fprintf(stderr, "Error: The input grid is not consistent.\n");
            grid_free(&g);
            return EXIT_FAILURE;
        }

        grid_t *solution = grid_solver(&g, config.all ? 'A' : 'O');
        if (solution) {
            printf("Solution found:\n");
            grid_print(solution, stdout);
            free(solution->grid);
            free(solution);
        } else if (!config.all){
            printf("No solution exists for this grid.\n");
        }

        // FIN MODE SOLVEUR
        if (config.output_stream != stdout) {
            fclose(config.output_stream);
        }

        grid_free(&g); // Nettoyage mémoire

        return EXIT_SUCCESS;
    }
}
