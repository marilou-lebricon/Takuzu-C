#include "takuzu.h"
#include "grid.h"
#include "grid_io.h"
#include "heuristics.h"

/*
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    grid_t g;
    file_parser(&g, argv[1]);

    // Affiche la grille si tout va bien
    grid_print(&g, stdout);
    grid_free(&g);
    return EXIT_SUCCESS;
}
*/

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage : %s <fichier_grille>\n", argv[0]);
        return EXIT_FAILURE;
    }

    grid_t g;

    file_parser(&g, argv[1]);

    printf("Grille lue depuis le fichier %s :\n", argv[1]);
    grid_print(&g, stdout);
    //grid_free(&g);  // pour tester que tout se libère bien

    return EXIT_SUCCESS;
}
