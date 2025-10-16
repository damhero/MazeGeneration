#include <stdio.h>
#include <stdlib.h>
#include "Graph.h"

//Funkcja implementująca alrogytm DFS to znajdywania ścieżki
int dfs(Graph* graph, int current, int target, int* visited, int* path, int* path_index) {

    visited[current] = 1;
    path[(*path_index)++] = current;//Przejście do następnej komórki

    if (current == target) {
        return 1; // Dotarliśmy do celu
    }

    EdgeNode* edge = graph->adj_list[current]; // Początek listy sąsiedztwa
    while (edge != NULL) {
        int neighbor = edge->dest;
        if (!visited[neighbor]) {
            if (dfs(graph, neighbor, target, visited, path, path_index)) {
                return 1; // Ścieżka znaleziona
            }
        }
        edge = edge->next; // Przejście do następnego sąsiada
    }

    (*path_index)--; // Cofnięcie, jeśli nie znaleziono ścieżki
    return 0;
}

void find_and_print_path(Graph* graph, int start, int end, int** path, int* path_size) {
    // Tworzymy tablicę visited, która będzie śledzić odwiedzone wierzchołki
    int* visited = (int*)calloc(graph->vertices, sizeof(int));
    // Sprawdzamy, czy alokacja pamięci się powiodła
    if (visited == NULL) {
        printf("[!]Nie udało się zaalokować pamięci!\n");
        exit(1); // Jeśli alokacja się nie udała, kończymy działanie programu
    }

    // Alokujemy pamięć dla tablicy path, która przechowa znalezioną ścieżkę
    *path = (int*)malloc(graph->vertices * sizeof(int));
    // Sprawdzamy, czy alokacja pamięci się powiodła
    if (*path == NULL) {
        printf("[!]Nie udało się zaalokować pamięci!\n");
        exit(1); // Jeśli alokacja się nie udała, kończymy działanie programu
    }

    // Inicjalizujemy rozmiar ścieżki na 0
    *path_size = 0;

    // Wywołujemy funkcję dfs do znalezienia ścieżki
    if (dfs(graph, start, end, visited, *path, path_size)) {
        // Jeśli ścieżka została znaleziona, wypisujemy ją
        printf("Ścieżka od %d do %d: ", start, end);
        for (int i = 0; i < *path_size; i++) {
            printf("%d ", (*path)[i]); // Wypisujemy każdy wierzchołek ścieżki
        }
        printf("\n");
    } else {
        // Jeśli ścieżka nie została znaleziona, informujemy użytkownika
        printf("Nie znaleziono ścieżki od %d do %d!\n", start, end);
    }

    // Zwolnienie zaalokowanej pamięci
    free(visited);
}


