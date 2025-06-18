# Makefile pour la bibliothèque de transformations d'images

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -D_GNU_SOURCE
LIBS = -lSDL2 -lSDL2_image -lm

# Répertoires
SRCDIR = src
INCDIR = include
OBJDIR = obj
LIBDIR = lib

# Fichiers sources
SOURCES = complexes.c
OBJECTS = $(SOURCES:.c=.o)
LIBRARY = libcomplexes.a

# Cibles
.PHONY: all clean install example

all: $(LIBRARY) example

# Compilation de la bibliothèque statique
$(LIBRARY): $(OBJECTS)
	@mkdir -p $(LIBDIR)
	ar rcs $(LIBDIR)/$(LIBRARY) $(OBJECTS)
	@echo "Bibliothèque $(LIBRARY) créée avec succès"

# Compilation des fichiers objets
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Compilation de l'exemple
example: main.c $(LIBRARY)
	$(CC) $(CFLAGS) main.c -L$(LIBDIR) -lcomplexes $(LIBS) -o exemple

# Installation des fichiers d'en-tête et de la bibliothèque
install: $(LIBRARY)
	@mkdir -p $(INCDIR) $(LIBDIR)
	cp complexes.h $(INCDIR)/
	@echo "Installation terminée"

# Nettoyage
clean:
	rm -f *.o
	rm -f exemple
	rm -rf $(OBJDIR) $(LIBDIR)
	@echo "Nettoyage terminé"

# Aide
help:
	@echo "Cibles disponibles :"
	@echo "  all      - Compile la bibliothèque et l'exemple"
	@echo "  library  - Compile uniquement la bibliothèque"
	@echo "  example  - Compile uniquement l'exemple"
	@echo "  install  - Installe les fichiers d'en-tête et la bibliothèque"
	@echo "  clean    - Nettoie les fichiers compilés"
	@echo "  help     - Affiche cette aide"
