#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "couleurs.h"
#include "historique.h"

char obtenir_chiffre_hexa(int valeur) {
    if(valeur >= 0 && valeur <= 9) {
        return valeur + '0';
    } else {
        return (valeur - 10) + 'A';
    }
}

void binaire_vers_hexa(const char* entree) {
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
    
    // Compléter avec des zéros pour avoir des groupes de 4 bits
    int longueur = strlen(temp + debut);
    int ajout = (4 - (longueur % 4)) % 4;
    
    if(ajout > 0) {
        memmove(temp + debut + ajout, temp + debut, longueur + 1);
        for(i = 0; i < ajout; i++) {
            temp[debut + i] = '0';
        }
    }
    
    j = 0;
    if(temp[0] == '-') resultat[j++] = '-';
    
    for(i = debut; temp[i] != '\0'; i += 4) {
        int val = (temp[i] - '0') * 8 + 
                 (temp[i+1] - '0') * 4 + 
                 (temp[i+2] - '0') * 2 + 
                 (temp[i+3] - '0');
        resultat[j++] = obtenir_chiffre_hexa(val);
    }
    
    if(point) {
        resultat[j++] = '.';
        char *partie_dec = point + 1;
        int len = strlen(partie_dec);
        
        while(len % 4 != 0) {
            partie_dec[len++] = '0';
        }
        partie_dec[len] = '\0';
        
        for(i = 0; partie_dec[i] != '\0'; i += 4) {
            int val = (partie_dec[i] - '0') * 8 + 
                     (partie_dec[i+1] - '0') * 4 + 
                     (partie_dec[i+2] - '0') * 2 + 
                     (partie_dec[i+3] - '0');
            resultat[j++] = obtenir_chiffre_hexa(val);
        }
    }
    
    resultat[j] = '\0';
    
    remplirEcran(NOIR, VERT);
    printf("\nLe nombre binaire %s en hexadecimal est : %s\n", entree, resultat);
    
    ajouterHistorique("Binaire vers Hexadecimal", entree, resultat);
}
