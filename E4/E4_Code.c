#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <string.h>

int main(void){
    FILE* FICHIER = fopen("E4.txt","r");
    if (FICHIER == NULL){
        printf("Erreur lecture fichier");
        return 1;
    }

    char ligne[256];
    int Somme_batterie = 0;
    while (fgets(ligne, sizeof(ligne), FICHIER) != NULL){
        int batterie1 = 0;
        int batterie2 = 0;
        int ibuffer = 0;
        for (long long i=0; ligne[i]!='\0';i++){
            if (isdigit((unsigned char)ligne[i])&&isdigit((unsigned char)ligne[i+1])){
                int nb = ligne[i] - '0'; // On transforme un nombre ASCII en integer
                if (nb>batterie1){
                    batterie1 = nb;
                    ibuffer = i;
                }
            }
        }
        for (int i=ibuffer+1; ligne[i]!='\0';i++){
            if (isdigit((unsigned char)ligne[i])){
                int nb = ligne[i] - '0';
                if (nb>batterie2){
                    batterie2 = nb;
                }
            }
        }
        char batterie[3];
        batterie[0] = batterie1 + '0';
        batterie[1] = batterie2 + '0';
        batterie[2] = '\0';
        Somme_batterie += atoi(batterie);
    }
    fclose(FICHIER);
    printf("%d", Somme_batterie);
    return 0;
}