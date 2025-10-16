#ifndef _EDGE_
#define _EDGE_
// Struktura krawędzi
typedef struct {
    int node1, node2; //Węzły
    float weight; //Waga
} Edge;


int compare_edges(const void* a, const void* b);
#endif

