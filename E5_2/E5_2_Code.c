#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {

    FILE *FICHIER = fopen("E5_2.txt", "r");

    if (FICHIER == NULL) {
        printf("Erreur de fichier\n");
        return 1;
    }

    char RANGE[256][256], ligne[256];
    int i = 0;

    // Récupération des ranges
    while (fgets(ligne, sizeof(ligne), FICHIER) != NULL) {
        if (!(strcmp(ligne, "\n") == 0 || strcmp(ligne, "\r\n") == 0)) {
            strcpy(RANGE[i], ligne);
            i++;
        }
        if (strcmp(ligne, "\n") == 0 || strcmp(ligne, "\r\n") == 0) {
            break;
        }  
    }
    /*
    // Affichage des ranges et ID
    for (int k = 0; k < i; k++) {
        printf("%s", RANGE[k]);
    }
    */


    fclose(FICHIER);
    
    /*
    Des intervalles se chevauchent, il faudrait trier par ordre croissant les ranges, 
    puis les comparer entre elles, les fusionner si il faut, et enfin calculer la range_total
    */

    long long range_total = 0;
    for (int num_range = 0; num_range<i; num_range++){
        char *indice_tiret = strchr(RANGE[num_range],'-');
        long long range_mini = atoll(RANGE[num_range]);
        long long range_max = atoll(indice_tiret + 1);
        range_total += range_max - range_mini;
    }
    printf("%lld\n", range_total);


    return 0;
}