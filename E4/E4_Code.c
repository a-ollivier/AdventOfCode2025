
#include <stdio.h>
#include <stdlib.h>

#define LIGNES 256
#define COLONNES 256

int main(void) {
    FILE *FICHIER = fopen("E4.txt", "r");

    if (FICHIER == NULL) {
        printf("Erreur de fichier\n");
        return 1;
    }

    char tableau[LIGNES][COLONNES];
    int i = 0, j = 0;
    int c;
    
    while ((c = fgetc(FICHIER)) != EOF) {

        if (i >= LIGNES) {
            printf("Le fichier est trop grand\n");
            fclose(FICHIER);
            return 1;
        }

        tableau[i][j] = (char)c;
        j++;

        if (j == COLONNES) {
            j = 0;
            i++;
        }
    }

    fclose(FICHIER);

    // Nombre de rouleaux accessibles
    int accessible = 0;

    // On parcourt toutes les lignes complètes
    for (int ligne = 0; ligne <= i && ligne < LIGNES; ligne++) {

        // On détermine le nombre de colonnes à parcourir
        int limite;

        if (ligne == i) {
            limite = j;
        } else {
            limite = COLONNES;
        }

        for (int colonne = 0; colonne < limite; colonne++) {

            if (tableau[ligne][colonne] == '@') {

                int rouleau = 0;

                // On vérifie les 8 cases autour du rouleau
                for (int k = ligne - 1; k <= ligne + 1; k++) {

                    for (int l = colonne - 1; l <= colonne + 1; l++) {

                        if (k >= 0 && k < LIGNES &&
                            l >= 0 && l < COLONNES) {

                            // On ne compte pas le rouleau lui-même
                            if (!(k == ligne && l == colonne)) {

                                if (tableau[k][l] == '@') {
                                    rouleau++;
                                }
                            }
                        }
                    }
                }

                // Si 4 rouleaux ou moins sont autour
                if (rouleau <= 4) {
                    accessible++;
                }
            }
        }
    }

    printf("Nombre de rouleaux accessibles : %d\n", accessible);

    return 0;
}
