#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {

    FILE *FICHIER = fopen("E5.txt", "r");

    if (FICHIER == NULL) {
        printf("Erreur de fichier\n");
        return 1;
    }

    char RANGE[256][256], ID[1000][256], ligne[256];
    int i = 0;
    int j = 0;
    int veriftableau = 1;

    // Récupération des ranges
    while (fgets(ligne, sizeof(ligne), FICHIER) != NULL) {
        if (!(strcmp(ligne, "\n") == 0 || strcmp(ligne, "\r\n") == 0)) {
            if (veriftableau == 1){
                strcpy(RANGE[i], ligne);
                i++;
            }
            else if(veriftableau == 2){
                strcpy(ID[j], ligne);
                j++;
            }
        }
        if (strcmp(ligne, "\n") == 0 || strcmp(ligne, "\r\n") == 0) {
            veriftableau = 2;
        }
        
    }
    /*
    // Affichage des ranges et ID
    for (int k = 0; k < i; k++) {
        printf("%s", RANGE[k]);
    }
    for (int l = 0; l<j; l++){
        printf("%s", ID[l]);
    }
    */


    fclose(FICHIER);
    
    int fresh_count = 0;
    for (int id = 0; id<j; id++){
        for (int num_range = 0; num_range<i; num_range++){
            char *indice_tiret = strchr(RANGE[num_range],'-');
            long long range_mini = atoll(RANGE[num_range]);
            long long range_max = atoll(indice_tiret + 1);
            long long valeur_ID = atoll(ID[id]);
            if ((valeur_ID >= range_mini) && (valeur_ID <= range_max)){
                fresh_count++;
                break;
            }
        }
    }
    printf("%d", fresh_count);


    return 0;
}