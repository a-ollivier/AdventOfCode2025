#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <string.h>

int SUPouINF(int pos){
    return ((pos%100)+100)%100; //Fonction qui permet de garder la position entre 0 et 99, en utilisant le modulo pour gérer les dépassements et les valeurs négatives
    }

int main(){
    int pos = 50;                                             //position initiale
    char ligne[256];                                          //ligne de lecture du fichier
    int mdp = 0;                                              //mot de passe initialisé à 0
    FILE *FICHIER = fopen("E1.txt", "r");                     //FICHIER qu'on ouvre "E1.txt" en mode reading
    if (FICHIER == NULL){                                     //si le fichier n'est pas ouvert correctement, on affiche " erreur " et on quitte le programme.
        printf("Erreur lecture fichier");
        return 1;
        }
    while (fgets(ligne, sizeof(ligne), FICHIER) != NULL) {    //tant que la lecture du fichier n'est pas terminée, on lit chaque ligne du fichier
        int valeur_ligne = atoi(ligne + 1);                   //On ne prend que le nombre après R ou L
        if (ligne[0] == 'R'){                                 //Si la ligne commence par R, on ajoute la valeur à pos
            pos += valeur_ligne;
        }
        if (ligne[0] == 'L'){                                 //Si la ligne commence par L, on sosutrait la valeur à pos
            pos -= valeur_ligne;
        }
        pos = SUPouINF(pos);                                  //On met à jour pos pour qu'il reste entre 0 et 99
        if (pos==0){                                          //Si pos=0, on incrémente mdp de 1
            mdp++;
        }
    }
    fclose(FICHIER);                                          //On ferme le fichier après lecture
    printf(" le mot de passe est : %d\n", mdp);               //On affiche le mdp
    return 0;                                                 //On quitte le programme
}