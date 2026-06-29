#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "color_utils.h"
#include "conversion_log.h"

#define PRECISION 10

char obtenir_caractere_hexa(int valeur) {
    if(valeur >= 0 && valeur <= 9) {
        return valeur + '0';
    } else {
        return (valeur - 10) + 'A';
    }
}

void decimal_vers_hexa(const char* entree) {
    char resultat[1024] = "";
    char temp[100] = "";
    int i = 0;
    double nombre;
    long long int partieEntiere;
    double partieDecimale;
    int negatif = 0;
    
    // Vérification des digits
    for(i = 0; entree[i] != '\0'; i++) {
        if(!isdigit(entree[i]) && entree[i] != '.' && entree[i] != '-') {
            afficher_digit_non_valide();
            return;
        }
    }
    
    nombre = atof(entree);
    if(nombre < 0) {
        negatif = 1;
        nombre = -nombre;
    }
    
    partieEntiere = (long long int)nombre;
    partieDecimale = nombre - partieEntiere;
    
    // Conversion de la partie entière
    if(partieEntiere == 0) {
        strcat(resultat, "0");
    } else {
        i = 0;
        while(partieEntiere > 0) {
            temp[i++] = obtenir_caractere_hexa(partieEntiere % 16);
            partieEntiere /= 16;
        }
        temp[i] = '\0';
        
        // Inverser le résultat
        if(negatif) strcat(resultat, "-");
        for(i = strlen(temp) - 1; i >= 0; i--) {
            int len = strlen(resultat);
            resultat[len] = temp[i];
            resultat[len + 1] = '\0';
        }
    }
    
    // Conversion de la partie décimale
    if(partieDecimale > 0) {
        strcat(resultat, ".");
        int position = strlen(resultat);
        int precision = PRECISION;
        
        while(partieDecimale > 0 && precision > 0) {
            partieDecimale *= 16;
            int digit = (int)partieDecimale;
            resultat[position++] = obtenir_caractere_hexa(digit);
            partieDecimale -= digit;
            precision--;
        }
        resultat[position] = '\0';
    }
    
    remplirEcran(NOIR, VERT);
    printf("\nLe nombre decimal %s en hexadecimal est : %s\n", entree, resultat);
    
    ajouterConversion("Decimal vers Hexadecimal", entree, resultat);
}
