#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "couleurs.h"
#include "historique.h"

const char *octalBinaire[] = {
    "000", "001", "010", "011",
    "100", "101", "110", "111"
};

void octal_vers_binaire(const char* entree) {
    char resultat[1024] = "";
    int i = 0;
    int position = 0;
    int negatif = 0;
    
    if(entree[0] == '-') {
        negatif = 1;
        i = 1;
        resultat[position++] = '-';
    }
    
    // Validation et conversion de la partie entière
    while(entree[i] != '\0' && entree[i] != '.') {
        if(entree[i] < '0' || entree[i] > '7') {
            afficher_digit_non_valide();
            return;
        }
        strcpy(resultat + position, octalBinaire[entree[i] - '0']);
        position += 3;
        i++;
    }
    
    // Suppression des zéros non significatifs au début
    if(!negatif) {
        i = 0;
        while(resultat[i] == '0' && resultat[i+1] != '\0' && resultat[i+1] != '.') i++;
        if(i > 0) {
            memmove(resultat, resultat + i, strlen(resultat) - i + 1);
            position -= i;
        }
    } else {
        i = 1;
        while(resultat[i] == '0' && resultat[i+1] != '\0' && resultat[i+1] != '.') i++;
        if(i > 1) {
            memmove(resultat + 1, resultat + i, strlen(resultat) - i + 1);
            position -= (i - 1);
        }
    }
    
    // Traitement de la partie décimale
    if(entree[i] == '.') {
        resultat[position++] = '.';
        i++;
        
        while(entree[i] != '\0') {
            if(entree[i] < '0' || entree[i] > '7') {
                afficher_digit_non_valide();
                return;
            }
            strcpy(resultat + position, octalBinaire[entree[i] - '0']);
            position += 3;
            i++;
        }
    }
    
    resultat[position] = '\0';
    
    remplirEcran(NOIR, VERT);
    printf("\nLe nombre octal %s en binaire est : %s\n", entree, resultat);
    
    ajouterHistorique("Octal vers Binaire", entree, resultat);
}
