//Importowanie bibliotek
#include <stdio.h>
#include <stdlib.h>
#include "Graph.h"

//Funkcja generująca graf
Graph* create_graph(int vertices) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (graph == NULL) {
    // Obsługa błędu alokacji
    printf("[!]Nie udało się zaalokować pamięci!\n");
    exit(1);
}
    graph->vertices = vertices;
    graph->adj_list = (EdgeNode**)malloc(vertices * sizeof(EdgeNode*));
      if (graph->adj_list == NULL) {
    // Obsługa błędu alokacji
    printf("[!]Nie udało się zaalokować pamięci!\n");
    exit(1);
}

    for (int i = 0; i < vertices; i++) {
        graph->adj_list[i] = NULL; // Inicjalizacja pustych list
    }

    return graph;
}

//Funkcja dodająca krawędzie do grafu
void add_edge(Graph* graph, int src, int dest, float weight) {
    // Dodanie krawędzi src -> dest
    EdgeNode* new_node = (EdgeNode*)malloc(sizeof(EdgeNode));
      if (new_node == NULL) {
    // Obsługa błędu alokacji
    printf("[!]Nie udało się zaalokować pamięci!\n");
    exit(1);
}
    new_node->dest = dest;
    new_node->weight = weight;
    new_node->next = graph->adj_list[src];
    graph->adj_list[src] = new_node;

    // Dodanie krawędzi dest -> src (dla grafu nieskierowanego)
    EdgeNode* reverse_node = (EdgeNode*)malloc(sizeof(EdgeNode));
      if (reverse_node == NULL) {
    // Obsługa błędu alokacji
    printf("[!]Nie udało się zaalokować pamięci!\n");
    exit(1);
}
    reverse_node->dest = src;
    reverse_node->weight = weight;
    reverse_node->next = graph->adj_list[dest];
    graph->adj_list[dest] = reverse_node;
}

// Funkcja do wyświetlania grafu
void print_graph(Graph* graph) {
    printf("Graf ważony: \n");

    // Iterowanie przez wszystkie wierzchołki i wyświetlanie ich krawędzi
    for (int i = 0; i < graph->vertices; i++) {
        printf("%d -> ", i); // Wierzchołek

        // Iterowanie przez krawędzie danego wierzchołka
        EdgeNode* edge = graph->adj_list[i];
        while (edge != NULL) {
            printf("%d ", edge->dest); // Wyświetlanie krawędzi
            edge = edge->next; // Przechodzimy do następnej krawędzi
        }
        printf("\n");
    }
}

// Funkcja do wyświetlania grafu, w której oznaczymy ścieżkę
void print_maze_with_path(char** maze, int* path, int path_size, int maze_size) {
    // Tworzymy kopię labiryntu, aby nie zmieniać oryginalnej wersji
    char** maze_with_path = (char**)malloc((2 * maze_size - 1) * sizeof(char*));
    if (maze_with_path == NULL) {
        printf("[!]Nie udało się zaalokować pamięci!\n");
        exit(1);
    }
    
    for (int i = 0; i < 2 * maze_size - 1; i++) {
        maze_with_path[i] = (char*)malloc((2 * maze_size - 1) * sizeof(char));
        if (maze_with_path[i] == NULL) {
            printf("[!]Nie udało się zaalokować pamięci!\n");
            exit(1);
        }
        for (int j = 0; j < 2 * maze_size - 1; j++) {
            maze_with_path[i][j] = maze[i][j];  // Kopiowanie oryginalnego labiryntu
        }
    }

    // Zaznaczamy ścieżkę w kopii labiryntu
    for (int i = 0; i < path_size; i++) {
        int current = path[i];
        int x = current % maze_size;
        int y = current / maze_size;
        maze_with_path[2 * y][2 * x] = '*';  // Zaznaczenie ścieżki jako '*'
    }

    // Wyświetlanie labiryntu z zaznaczoną ścieżką
    for (int i = 0; i < 2 * maze_size - 1; i++) {
        for (int j = 0; j < 2 * maze_size - 1; j++) {
            putchar(maze_with_path[i][j]);
        }
        putchar('\n');
    }

    // Czyszczenie pamięci
    for (int i = 0; i < 2 * maze_size - 1; i++) {
        free(maze_with_path[i]);
    }
    free(maze_with_path);
}



//Funkcja zwalniająca pamięć zajmowaną przez graf
void free_graph(Graph* graph) {
    for (int i = 0; i < graph->vertices; i++) {
        EdgeNode* current = graph->adj_list[i];
        while (current != NULL) {
            EdgeNode* temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(graph->adj_list);
    free(graph);
}
