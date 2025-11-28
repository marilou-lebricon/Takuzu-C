#ifndef TAKUZU_H
#define TAKUZU_H

// Headers déjà dans grid.h : (donc pas besoin de les mettre car on inclut plus bas grid.h)
// #include <stdio.h>     // FILE*, printf, etc.
// #include <stdlib.h>    // malloc, free, exit, etc.
// #include <stdbool.h>   // bool

#include <getopt.h>
#include <unistd.h>
#include <math.h>
#include <err.h>
#include <ctype.h>


#include "grid.h" // pour les headers, is_consistent, grit_t etc
#include "grid_io.h" // pour le parser, etc
#include "heuristics.h" // pour apply_heuristics
#include "generate.h"
#include "solver.h"


// Déclaration du typedef ici car la structure est uniquement utilisée dans takuzu.c
// inutile donc de l'exposer dans takuzu.h

typedef struct {
    bool all;
    bool unique;
    bool generator_mode;
    int grid_size;
    char *input_file;
    char *output_file;
    FILE *output_stream;
} config_t; // typedef pour simplifier l’utilisation de la structure (évite d’écrire "struct" partout)


#endif /* TAKUZU_H */