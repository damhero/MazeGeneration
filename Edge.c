//Importowanie bibliotek
#include "Edge.h"
// Funkcja porównująca krawędzie (do sortowania)
int compare_edges(const void* a, const void* b) {
    float w1 = ((Edge*)a)->weight;
    float w2 = ((Edge*)b)->weight;
    return (w1 > w2) - (w1 < w2);
}
