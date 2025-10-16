#include "UnionFind.h"
#include <stdlib.h>
// Inicjalizacja Union-Find
UnionFind* init_union_find(int size) {
    UnionFind* uf = (UnionFind*)malloc(sizeof(UnionFind));
    //Alokacja pamięci dla elementów struktury UnionFInd
    uf->parent = (int*)malloc(size * sizeof(int));
    uf->rank = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        uf->parent[i] = i;//Przypisanie rodzica jako obecnego indeksu
        uf->rank[i] = 0;//Ustawienie początkowych rankingów jako 0
    }
    return uf;
}

// Znajdowanie korzenia zbioru
int find(UnionFind* uf, int node) {
    if (uf->parent[node] != node) {
        uf->parent[node] = find(uf, uf->parent[node]);
    }
    return uf->parent[node];
}

// Łączenie dwóch zbiorów
int union_sets(UnionFind* uf, int node1, int node2) {
    //Deklarowanie dwóch korzeni
    int root1 = find(uf, node1);
    int root2 = find(uf, node2);

    if (root1 != root2) {
        //Łączymy drzewo o mniejszym rankingu z drzewem o większym rankingu aby zachować jego płytkość i przyspieszyć działanie algorytmu
        if (uf->rank[root1] > uf->rank[root2]) {
            uf->parent[root2] = root1;
        } else if (uf->rank[root1] < uf->rank[root2]) {
            uf->parent[root1] = root2;
        } else {
            uf->parent[root2] = root1;
            uf->rank[root1]++;
        }
        return 1; // Udało się połączyć
    }
    return 0; // Były już w jednym zbiorze
}

// Zwolnienie pamięci Union-Find
void free_union_find(UnionFind* uf) {
    free(uf->parent);
    free(uf->rank);
    free(uf);
}
