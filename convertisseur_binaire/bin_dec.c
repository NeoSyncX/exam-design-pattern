#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "couleurs.h"
#include "historique.h"

void binaire_vers_decimal(const char* entree) {
    double decimal = 0.0;
    int i = 0;
    int negatif = 0;
    char resultat[100];
    
    if(entree[0] == '-') {
        negatif = 1;
        i = 1;
    }
    
    while(entree[i] != '\0' && entree[i] != '.') {
        if(entree[i] != '0' && entree[i] != '1') {
            afficher_digit_non_valide();
            return;
        }
        decimal = decimal * 2 + (entree[i] - '0');
        i++;
    }
    
    if(entree[i] == '.') {
        double puissance = -1;
        i++;
        
        while(entree[i] != '\0') {
            if(entree[i] != '0' && entree[i] != '1') {
                afficher_digit_non_valide();
                return;
            }
            decimal += (entree[i] - '0') * pow(2, puissance);
            puissance--;
            i++;
        }
    }
    
    if(negatif) decimal = -decimal;
    
    remplirEcran(NOIR, VERT);
    if(decimal == (int)decimal) {
        sprintf(resultat, "%.0f", decimal);
        printf("\nLe nombre binaire %s en decimal est : %s\n", entree, resultat);
    } else {
        sprintf(resultat, "%.10f", decimal);
        printf("\nLe nombre binaire %s en decimal est : %s\n", entree, resultat);
    }
    
    ajouterHistorique("Binaire vers Decimal", entree, resultat);
}
