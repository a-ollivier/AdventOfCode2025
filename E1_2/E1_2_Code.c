#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <string.h>

int ModuloPos(int pos){
    return ((pos%100)+100)%100; //Fonction qui permet de garder la position entre 0 et 99, en utilisant le modulo pour gérer les dépassements et les valeurs négatives
    }

int main(){
    int pos = 50;                                                   //position initiale
    char ligne[256];                                                //ligne de lecture du fichier
    int mdp = 0;                                                    //mot de passe initialisé à 0
    FILE *FICHIER = fopen("E1_2.txt", "r");                           //FICHIER qu'on ouvre "E1.txt" en mode reading
    if (FICHIER == NULL){                                           //si le fichier n'est pas ouvert correctement, on affiche " erreur " et on quitte le programme.
        printf("Erreur lecture fichier");
        return 1;
        }
    while (fgets(ligne, sizeof(ligne), FICHIER) != NULL) {          //tant que la lecture du fichier n'est pas terminée, on lit chaque ligne du fichier
        int valeur_ligne = atoi(ligne + 1);                         //On ne prend que le nombre après R ou L
        int ancienne_pos = pos;
        int compteur = 0;                                          
        if (ligne[0] == 'R'){                                       //Si la ligne commence par R, on ajoute la valeur à pos
            compteur = (ancienne_pos + valeur_ligne)/100;           //On calcule le nombre de passages par 100
            pos = ModuloPos(ancienne_pos + valeur_ligne);           //On met à jour pos pour qu'il reste entre 0 et 99
        }
        else if (ligne[0] == 'L'){                                  //Si la ligne commence par L, on soutrait la valeur à pos
            if (ancienne_pos > 0 && valeur_ligne >= ancienne_pos){                       // Si la valeur à soustraire est plus grande que l'ancienne position, on calcule le nombre de passages par 100}
                compteur = 1 + (valeur_ligne - ancienne_pos) / 100;  //On calcule le nombre de passages par 100
            }
            else if (ancienne_pos == 0){
                compteur = valeur_ligne / 100;
            } 
            pos = ModuloPos(ancienne_pos - valeur_ligne);
        }
        mdp += compteur;                                            //On ajoute le nombre de passages par 100 au mot de passe
        }
    fclose(FICHIER);                                                //On ferme le fichier après lecture
    printf(" le mot de passe est : %d\n", mdp);                     //On affiche le mdp
    return 0;                                                       //On quitte le programme
}