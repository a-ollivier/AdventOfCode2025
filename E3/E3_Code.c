#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <string.h>

void getID(char ID[], FILE *FICHIER){
    int c;
    long long i=0;
    while ((c = fgetc(FICHIER)) != EOF && (c != '-') && (c != ',')){
        ID[i] = (char)c;
        i++;
    }
    ID[i]='\0';
}

void verifID(char ID1[], char ID2[], long long *SommeID){
    long long debut = strtoll(ID1, NULL, 10);
    long long fin = strtoll(ID2, NULL, 10);
    char chaine[32];
    for (long long id = debut; id <= fin; id++){
        sprintf(chaine, "%lld", id);
        int taille_chaine = strlen(chaine);
        if (taille_chaine % 2 != 0){
            continue;
        }
        if (strncmp(chaine, chaine + taille_chaine / 2, taille_chaine / 2) ==0){
            *SommeID += id;
        }
    }
}

int main(void){

    FILE *FICHIER = fopen("E3.txt", "r");                           
    if (FICHIER == NULL){                                     
        printf("Erreur lecture fichier");
        return 1;
        }
    char ID1[256];
    char ID2[256];
    long long SommeID = 0;
    
    getID(ID1, FICHIER);
    while(ID1[0]!='\0'){
        getID(ID2, FICHIER);
        verifID(ID1, ID2, &SommeID);
        getID(ID1, FICHIER);
    } 
    
    printf("%lld\n", SommeID);
    
    fclose(FICHIER);
    return 0;
}

//Ce que j'ai appris : 