#ifndef TAKUZU_H
#define TAKUZU_H

// Headers déjà dans grid.h : (donc pas besoin de les mettre car on inclut plus bas grid.h)
// #include <stdio.h>     // FILE*, printf, etc.
// #include <stdlib.h>    // malloc, free, exit, etc.
// #include <stdbool.h>   // bool

#include <getopt.h>    // getopt_long
#include <unistd.h>    // access, getopt, etc.
#include <math.h>      // math functions si besoin
#include <err.h>       // err()


#include "grid.h" // pour les headers, is_consistent, grit_t etc
#include "grid_io.h" // pour le parser, etc
#include "heuristics.h" // pour apply_heuristics
#include "generate.h"
#include "solver.h"


#endif /* TAKUZU_H */