#ifndef GRAPH_H
#define GRAPH_H

// Struktura krawędzi w liście sąsiedztwa
typedef struct EdgeNode {
    int dest;                // Wierzchołek docelowy
    float weight;            // Waga krawędzi
    struct EdgeNode* next;   // Wskaźnik na następną krawędź
} EdgeNode;

// Struktura grafu
typedef struct Graph {
    int vertices;            // Liczba wierzchołków
    EdgeNode** adj_list;     // Tablica wskaźników do list sąsiedztwa
} Graph;

// Funkcje grafu
Graph* create_graph(int vertices);                       // Tworzy graf z podaną liczbą wierzchołków
void add_edge(Graph* graph, int src, int dest, float weight); // Dodaje krawędź do grafu
void free_graph(Graph* graph);          
void print_graph(Graph* graph);                 // Uwalnia pamięć grafu
void print_maze_with_path(char** maze, int* path, int path_size, int size); // Drukuje labirynt z zaznaczoną ścieżką


#endif 
