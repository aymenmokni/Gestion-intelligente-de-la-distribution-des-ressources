# Compiler : make     |  Lancer : ./app   (ou app.exe sous Windows)
# main.c n'est PAS compile : gui.c le remplace.
SRC = gui.c commun.c ressources.c beneficiaires.c demandes.c distributions.c statistiques.c alerte.c echange.c

app: $(SRC) gestion.h
	gcc -Wall -o app $(SRC) `pkg-config --cflags --libs gtk4`

clean:
	rm -f app
