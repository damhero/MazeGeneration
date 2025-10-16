#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "UnionFind.h"
#include "Edge.h"
#include "GenerateMaze.h"
#include "Graph.h"
#include <string.h>
#include "FindWay.h" // Dodanie pliku nagłówkowego dla FindWay

// Główna funkcja
int main(int argc, char* argv[]) {
    srand(time(NULL)); // Inicjalizacja generatora losowego
    int size = argc > 1 ? atoi(argv[1]) : 5; // Sprawdzanie argumentów wywołania

    // Tworzenie grafu o rozmiarze size * size
    Graph* graph = create_graph(size * size);

    // Generowanie labiryntu i zapisanie go do maze
    char** maze = generate_maze_with_graph(size, graph);

    // Zmienna do przechowywania ścieżki
    int* path = NULL;
    int path_size = 0;

    // Sprawdzanie, czy argumenty są odpowiednie
    if (argc >= 3) {
        if (strcmp(argv[2], "-graf") == 0) {
            // Wyświetlanie grafu ważonego
            print_graph(graph);  // Funkcja wyświetlająca graf bez ścieżki
        } else if (strcmp(argv[2], "-sciezka") == 0) {
            // Znalezienie ścieżki i zapisanie jej do 'path'
            find_and_print_path(graph, 0, size * size - 1, &path, &path_size);
            // Wyświetlenie labiryntu z zaznaczoną ścieżką
            if (path != NULL) {
                print_maze_with_path(maze, path, path_size, size);  // Funkcja wyświetlająca labirynt z zaznaczoną ścieżką
            }
        } else {
            printf("Niepoprawny argument: %s. Użyj flagi -graf, aby wyświetlić graf lub -sciezka, aby znaleźć ścieżkę.\n", argv[2]);
        }
    }

    // Zwolnienie pamięci zajmowanej przez ścieżkę i labirynt
    free(path);
    for (int i = 0; i < 2 * size - 1; i++) {
        free(maze[i]);
    }
    free(maze);
    free_graph(graph);

    return 0;
}
