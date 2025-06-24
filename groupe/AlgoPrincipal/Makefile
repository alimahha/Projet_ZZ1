CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = main
LIBS = -lSDL2 -lSDL2_image

INCLUDES = -I. -I../structures -I../graphes -I../parcoursgraphe


SOURCES = algoMain.c \
          algo.c \
          ../parcoursgraphe/Djikstra.c \
          ../structures/tas_a_star.c \
          ../structures/file.c \
          ../graphes/affichage.c \
          ../graphes/graphe_aretes.c \
          ../graphes/partition.c \
          ../parcoursgraphe/bfs.c


OBJECTS = $(SOURCES:.c=.o)


all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LIBS)


%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@


clean:
	rm -f $(OBJECTS)


fclean: clean
	rm -f $(TARGET)


re: fclean all


.PHONY: all clean fclean re