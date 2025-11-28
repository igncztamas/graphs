#ifndef PF
#define PF

#include "graph.h"

//A struct to return paths by the pathfinding function to other functions, contains an array of pointers to edges (and its lenght)
typedef struct Path
{
    int lenght;
    Edge** edges;
} Path;

Path* shortest(Graph* graph, char* a_key, char* b_key);
Path* free_path(Path* path);

#endif