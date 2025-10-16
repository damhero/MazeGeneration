#ifndef FINDWAY_H
#define FINDWAY_H

#include "Graph.h"

// Funkcja przeszukująca graf metodą DFS w celu znalezienia ścieżki
// między wierzchołkami start i end
void find_and_print_path(Graph* graph, int start, int end, int** path, int* path_size);

#endif // FINDWAY_H
