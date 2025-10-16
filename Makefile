CC = gcc
CFLAGS = -Wall -g -fsanitize=address
SRC = $(wildcard *.c)  # Wyszukuje wszystkie pliki .c w katalogu
EXEC = maze             # Nazwa programu wynikowego

# Kompilacja programu wynikowego
$(EXEC): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(EXEC)

# Usuwanie programu wynikowego
clean:
	rm -f $(EXEC)