# === Compilateur et options ===
CC = gcc
CFLAGS = -Wall -Wextra -std=c99
LDFLAGS = -lSDL2 -lSDL2_image -lSDL2_ttf -lm

# === Fichiers sources ===
SRC1 = exerciceSDL_Ali.c
SRC2 = exercice2SDL_Ali.c
SRC3 = exercice3SDL_Ali.c

# === Noms des exécutables ===
OUT1 = exerciceSDL_Ali
OUT2 = exercice2SDL_Ali
OUT3 = exercice3SDL_Ali

# === Règle principale ===
all: $(OUT1) $(OUT2) $(OUT3)

# === Compilation individuelle ===
$(OUT1): $(SRC1)
	$(CC) $(CFLAGS) -o $@ $^ -lSDL2

$(OUT2): $(SRC2)
	$(CC) $(CFLAGS) -o $@ $^ -lSDL2

$(OUT3): $(SRC3)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# === Nettoyage des exécutables ===
clean:
	rm -f $(OUT1) $(OUT2) $(OUT3)
