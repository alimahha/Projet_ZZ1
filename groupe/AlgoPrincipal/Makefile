CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = main
TARGET2 = main2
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

SOURCES2 = algoMain2.c \
	algo2.c \
	../parcoursgraphe/Djikstra.c \
	../structures/tas_a_star.c \
	../structures/abr.c \
	../structures/file.c \
	../graphes/affichage.c \
	../graphes/graphe_aretes.c \
	../graphes/partition.c \
	algo.c \
	../parcoursgraphe/bfs.c

OBJECTS = $(SOURCES:.c=.o)
OBJECTS2 = $(SOURCES2:.c=.o)

all: $(TARGET) $(TARGET2)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LIBS)

$(TARGET2): $(OBJECTS2)
	$(CC) $(OBJECTS2) -o $(TARGET2) $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(OBJECTS2)

fclean: clean
	rm -f $(TARGET) $(TARGET2)

re: fclean all

.PHONY: all clean fclean re