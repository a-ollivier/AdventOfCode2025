#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define LIGNES 5
#define COLONNES 1000
#define TAILLE_MOT 100

int main(void) {

    FILE *FICHIER = fopen("E6.txt", "r");

    if (FICHIER == NULL) {
        printf("Erreur de fichier");
        return 1;
    }

    char TABLEAU[LIGNES][COLONNES][TAILLE_MOT] = {0};
    char BUFFER[TAILLE_MOT] = {0};

    int i = 0, j = 0;
    int pos_buffer = 0;
    int c;

    while ((c = fgetc(FICHIER)) != EOF) {

        if (isspace((unsigned char)c)) {

            if (pos_buffer > 0) {
                BUFFER[pos_buffer] = '\0';

                strcpy(TABLEAU[i][j], BUFFER);

                j++;
                pos_buffer = 0;
            }

            if (c == '\n') {
                i++;
                j = 0;
            }

            continue;
        }

        if (pos_buffer < TAILLE_MOT - 1) {
            BUFFER[pos_buffer] = (char)c;
            pos_buffer++;
        }
    }

    // Récupération du dernier mot si le fichier ne finit pas par un espace
    if (pos_buffer > 0 && i < LIGNES && j < COLONNES) {
        BUFFER[pos_buffer] = '\0';
        strcpy(TABLEAU[i][j], BUFFER);
    }

    fclose(FICHIER);

    // AFFICHAGE
    for (int k = 0; k <= i && k < LIGNES; k++) {
        for (int l = 0; l < COLONNES && TABLEAU[k][l][0] != '\0'; l++) {
            printf("%s ", TABLEAU[k][l]);
        }
        printf("\n");
    }

    // CALCUL
    long long calcul;
    long long total = 0;
    for (int j=0; j<COLONNES; j++){
        if (TABLEAU[LIGNES-1][j][0]=='+'){
            calcul=0;
            for (int i=LIGNES-2; i>=0; i--){
                calcul+=atoll(TABLEAU[i][j]);
            }
        }
        else if (TABLEAU[i][j][0]=='*'){
            calcul = 1;
            for (int i=LIGNES-2;i>=0;i--){
                calcul = calcul * atoll(TABLEAU[i][j]);
            }
        }
        total+=calcul;
        calcul = 0;
    }
    
    printf("%lld\n", total);
    return 0;
}