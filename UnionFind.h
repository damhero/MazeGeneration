#ifndef _UNIONFIND_
#define _UNIONDIND_

// Struktura dla Union-Find (Disjoint-Set)
typedef struct {
    int *parent; //Śledzi który element jest "rodzicem" danego elementu
    int *rank; //Przechowuje "głębokość" drzewa inaczej zwaną rankingiem (Zawsze będziemy łączyć drzewa o niższych rankingach)
} UnionFind;

UnionFind* init_union_find(int size);

int find(UnionFind* uf, int node);

int union_sets(UnionFind* uf, int node1, int node2);

void free_union_find(UnionFind* uf);

#endif