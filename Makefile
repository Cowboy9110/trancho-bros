CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -std=c99
LOGIQUE = liste.c niveau.c plugins.c Gui_partie.c
JEU     = main.c jeu.c editeur.c graphique.c $(LOGIQUE)

trancho-bros: $(JEU) $(wildcard *.h)
	$(CC) $(CFLAGS) $(shell sdl2-config --cflags) -o trancho-bros $(JEU) $(shell sdl2-config --libs)

windows: $(JEU) $(wildcard *.h)
	$(CC) $(CFLAGS) $(shell sdl2-config --cflags) -o trancho-bros.exe $(JEU) $(shell sdl2-config --static-libs)

test: tests/Gui_test_logique.c $(LOGIQUE) $(wildcard *.h)
	$(CC) $(CFLAGS) -o test_logique tests/Gui_test_logique.c $(LOGIQUE)
	./test_logique

clean:
	rm -f trancho-bros trancho-bros.exe test_logique test_logique.exe tests/tmp_niveau.txt

.PHONY: windows test clean
