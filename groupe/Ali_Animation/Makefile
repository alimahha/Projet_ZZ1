# === Variables de compilation ===
CC = gcc
CFLAGS = -Wall -Wextra -std=c99
LDFLAGS = -lSDL2 -lSDL2_image -lm

# === Noms des fichiers ===
TARGET = zoom_image
SRC = animation.c Effets_SpeciauxAli.c
OBJ = $(SRC:.c=.o)

# === Règle par défaut ===
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

# === Nettoyage des fichiers objets ===
clean:
	rm -f $(OBJ) $(TARGET)

# === Recompilation complète ===
re: clean all

# === Dépendances automatiques ===
%.o: %.c Effets_SpeciauxAli.h
	$(CC) $(CFLAGS) -c $< -o $@
