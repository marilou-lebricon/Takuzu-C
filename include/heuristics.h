#ifndef HEURISTICS_H
#define HEURISTICS_H

#include "grid.h" // les headers dans grid.h sont donc également inclus avec

// Fonctions appelées depuis d'autres fichiers :
bool apply_heuristics(grid_t *g);  // à appeler depuis le main (takuzu.c)

#endif /* HEURISTICS_H */