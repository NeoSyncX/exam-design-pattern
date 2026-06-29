#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "couleurs.h"
#include "historique.h"

#define PRECISION 32

void decimal_vers_binaire(const char* entree) {
    char resultat[1024] = "";
    char temp[100] = "";
    char nombre_str[100];
    int i = 0;
    double nombre;
    long long int partieEntiere;
    double partieDecimale;
    int negatif = 0;

    // Copier l'entrée pour la modifier
    strcpy(nombre_str, entree);

    // Remplacer la virgule par un point si présente
    for(i = 0; nombre_str[i] != '\0'; i++) {
        if(nombre_str[i] == ',') {
            nombre_str[i] = '.';
        }
    }

    // Vérification des digits
    for(i = 0; nombre_str[i] != '\0'; i++) {
        if(!isdigit(nombre_str[i]) && nombre_str[i] != '.' && nombre_str[i] != '-') {
            afficher_digit_non_valide();
            return;
        }
    }

    nombre = atof(nombre_str);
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
            temp[i++] = (partieEntiere % 2) + '0';
            partieEntiere /= 2;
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
            partieDecimale *= 2;
            resultat[position++] = (int)partieDecimale + '0';
            if(partieDecimale >= 1) {
                partieDecimale -= 1;
            }
            precision--;
        }
        resultat[position] = '\0';
    }

    remplirEcran(NOIR, VERT);
    printf("\nLe nombre decimal %s en binaire est : %s\n", entree, resultat);
    if(strchr(resultat, '.')) {
        printf("(Affichage limite a %d bits apres la virgule)\n", PRECISION);
    }

    ajouterConversion("Decimal vers Binaire", entree, resultat);
}
