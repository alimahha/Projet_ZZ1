CC = gcc
CFLAGS = -Wall -Wextra -std=c99

LDFLAGS_SDL = -lSDL2
LDFLAGS_FULL = -lSDL2 -lSDL2_image -lSDL2_ttf -lm

SRC1 = fenetre1.c
SRC2 = figure2.c
SRC3 = parallaxe3.c

OUT1 = fenetre1
OUT2 = figure2
OUT3 = parallaxe3

all: $(OUT1) $(OUT2) $(OUT3)

$(OUT1): $(SRC1)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS_SDL)

$(OUT2): $(SRC2)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS_SDL)

$(OUT3): $(SRC3)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS_FULL)

clean:
	rm -f $(OUT1) $(OUT2) $(OUT3)
