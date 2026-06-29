#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "couleurs.h"
#include "historique.h"

void completer_binaire(char *binaire, int *debut) {
    int longueur = strlen(binaire + *debut);
    int ajout = (3 - (longueur % 3)) % 3;
    
    if(ajout > 0) {
        memmove(binaire + *debut + ajout, binaire + *debut, longueur + 1);
        for(int i = 0; i < ajout; i++) {
            binaire[*debut + i] = '0';
        }
        *debut += ajout;
    }
}

void binaire_vers_octal(const char* entree) {
    char temp[1024];
    char resultat[1024];
    int i = 0, j = 0;
    int debut = 0;
    
    // Vérification des digits
    for(int k = 0; entree[k] != '\0'; k++) {
        if(entree[k] != '0' && entree[k] != '1' && entree[k] != '.' && entree[k] != '-') {
            afficher_digit_non_valide();
            return;
        }
    }
    
    if(entree[0] == '-') {
        temp[j++] = '-';
        i = 1;
        debut = 1;
    }
    
    strcpy(temp + j, entree + i);
    
    char *point = strchr(temp, '.');
    if(point) *point = '\0';
    
    completer_binaire(temp, &debut);
    
    j = 0;
    if(temp[0] == '-') resultat[j++] = '-';
    
    for(i = debut; temp[i] != '\0'; i += 3) {
        int val = (temp[i] - '0') * 4 + 
                 (temp[i+1] - '0') * 2 + 
                 (temp[i+2] - '0');
        resultat[j++] = val + '0';
    }
    
    if(point) {
        resultat[j++] = '.';
        char *partie_dec = point + 1;
        int len = strlen(partie_dec);
        
        while(len % 3 != 0) {
            partie_dec[len++] = '0';
        }
        partie_dec[len] = '\0';
        
        for(i = 0; partie_dec[i] != '\0'; i += 3) {
            int val = (partie_dec[i] - '0') * 4 + 
                     (partie_dec[i+1] - '0') * 2 + 
                     (partie_dec[i+2] - '0');
            resultat[j++] = val + '0';
        }
    }
    
    resultat[j] = '\0';
    
    remplirEcran(NOIR, VERT);
    printf("\nLe nombre binaire %s en octal est : %s\n", entree, resultat);
    
    ajouterHistorique("Binaire vers Octal", entree, resultat);
}
