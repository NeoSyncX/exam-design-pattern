#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "couleurs.h"
#include "historique.h"

const char *hexaBinaire[] = {
    "0000", "0001", "0010", "0011",
    "0100", "0101", "0110", "0111",
    "1000", "1001", "1010", "1011",
    "1100", "1101", "1110", "1111"
};

int hex_vers_valeur(char c) {
    if(c >= '0' && c <= '9') return c - '0';
    if(c >= 'A' && c <= 'F') return c - 'A' + 10;
    if(c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

void hexa_vers_binaire(const char* entree) {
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
        int valeur = hex_vers_valeur(entree[i]);
        if(valeur == -1) {
            afficher_digit_non_valide();
            return;
        }
        strcpy(resultat + position, hexaBinaire[valeur]);
        position += 4;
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
            int valeur = hex_vers_valeur(entree[i]);
            if(valeur == -1) {
                afficher_digit_non_valide();
                return;
            }
            strcpy(resultat + position, hexaBinaire[valeur]);
            position += 4;
            i++;
        }
    }
    
    resultat[position] = '\0';
    
    remplirEcran(NOIR, VERT);
    printf("\nLe nombre hexadecimal %s en binaire est : %s\n", entree, resultat);
    
    ajouterHistorique("Hexadecimal vers Binaire", entree, resultat);
}
