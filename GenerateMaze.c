//Importowanie bibliotek
#include <stdio.h>
#include <stdlib.h>
#include "GenerateMaze.h"
#include "Edge.h"
#include "UnionFind.h"
#include "Graph.h"

//Funkcja generująca labirynt wraz z grafem
// Funkcja generująca labirynt wraz z grafem i zwracająca labirynt
char** generate_maze_with_graph(int size, Graph* graph) {
    int num_cells = size * size;
    int num_edges = 0;
    // Tworzenie krawędzi grafu
    Edge* edges = (Edge*)malloc(2 * num_cells * sizeof(Edge)); // Max 2 krawędzie na komórkę
      if (edges == NULL) {
    // Obsługa błędu alokacji
        printf("[!]Nie udało się zaalokować pamięci!\n");
        exit(1);
    }
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            int index = y * size + x;
            if (x < size - 1) { // Połączenie w prawo
                edges[num_edges++] = (Edge){index, index + 1, (float)rand() / RAND_MAX};
            }
            if (y < size - 1) { // Połączenie w dół
                edges[num_edges++] = (Edge){index, index + size, (float)rand() / RAND_MAX};
            }
        }
    }
    // Sortowanie krawędzi po wagach
    qsort(edges, num_edges, sizeof(Edge), compare_edges);

    // Union-Find do tworzenia MST (minimalnego drzewa rozpinającego)
    UnionFind* uf = init_union_find(num_cells); //Inicjalizacja
    Edge* mst = (Edge*)malloc(num_cells * sizeof(Edge)); //Alokacja pamięci
        if (mst == NULL) {
    // Obsługa błędu alokacji
    printf("[!]Nie udało się zaalokować pamięci!\n");
    exit(1);
}
    int mst_size = 0;
    //Implementacja algorytmy Kruskala
    for (int i = 0; i < num_edges; i++) { //Iteracja przez krawędzie
        if (union_sets(uf, edges[i].node1, edges[i].node2)) { //Sprawdzenie czy krawędzie należą do różnych zbiorów
            mst[mst_size++] = edges[i];
            // Dodawanie krawędzi do grafu
            add_edge(graph, edges[i].node1, edges[i].node2, edges[i].weight);
        }
    }
    // Generowanie siatki labiryntu
    char** maze = (char**)malloc((2 * size - 1) * sizeof(char*));
        if (maze == NULL) {
    // Obsługa błędu alokacji
    printf("[!]Nie udało się zaalokować pamięci!\n");
    exit(1);
}
    for (int i = 0; i < 2 * size - 1; i++) {
        maze[i] = (char*)malloc((2 * size - 1) * sizeof(char));
            if (maze[i] == NULL) {
    // Obsługa błędu alokacji
    printf("[!]Nie udało się zaalokować pamięci!\n");
    exit(1);
}
        for (int j = 0; j < 2 * size - 1; j++) {
            maze[i][j] = '#'; // Ściany
        }
    }
    // Otwieranie ścian
    for (int i = 0; i < mst_size; i++) {
        int x1 = mst[i].node1 % size;
        int y1 = mst[i].node1 / size;
        int x2 = mst[i].node2 % size;
        int y2 = mst[i].node2 / size;

        maze[2 * y1][2 * x1] = ' ';
        maze[(y1 + y2)][(x1 + x2)] = ' ';
    }
    maze[0][0] = 'S'; // Start
    maze[2 * size - 2][2 * size - 2] = 'M'; // Meta  
    // Wyświetlanie labiryntu
    for (int i = 0; i < 2 * size - 1; i++) {
        for (int j = 0; j < 2 * size - 1; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }

    free(edges);
    free(mst);
    free_union_find(uf);
    return maze;
}
