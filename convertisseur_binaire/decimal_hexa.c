#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "couleurs.h"

#define PRECISION 10

int estNombreValide(const char *str) {
    int i = 0;
    int pointDecimal = 0;
    
    if(str[0] == '-' || str[0] == '+') {
        i = 1;
    }
    
    for(; str[i] != '\0'; i++) {
        if(str[i] == '.') {
            pointDecimal++;
            if(pointDecimal > 1) return 0;
        } else if(!isdigit(str[i])) {
            return 0;
        }
    }
    
    return 1;
}

char obtenirChiffreHexa(int valeur) {
    if(valeur >= 0 && valeur <= 9) {
        return valeur + '0';
    } else {
        return (valeur - 10) + 'A';
    }
}

void decimalEntierVersHexa(long long int nombre, char *resultat) {
    char hexa[100] = "";
    int i = 0;
    int negatif = 0;
    
    if(nombre < 0) {
        negatif = 1;
        nombre = -nombre;
    }
    
    if(nombre == 0) {
        strcpy(resultat, "0");
        return;
    }
    
    while(nombre > 0) {
        hexa[i++] = obtenirChiffreHexa(nombre % 16);
        nombre /= 16;
    }
    
    if(negatif) {
        resultat[0] = '-';
        resultat++;
    }
    
    for(int j = i - 1; j >= 0; j--) {
        *resultat = hexa[j];
        resultat++;
    }
    *resultat = '\0';
}

void decimalFractionVersHexa(double fraction, char *resultat) {
    int i;
    strcat(resultat, ".");
    
    for(i = 0; i < PRECISION && fraction > 0; i++) {
        fraction *= 16;
        int digit = (int)fraction;
        resultat[i] = obtenirChiffreHexa(digit);
        fraction -= digit;
    }
    resultat[i] = '\0';
}

void lireEntree(char *buffer, int taille) {
    int i = 0;
    char c;
    
    while((c = getchar()) != '\n' && c != EOF && i < taille - 1) {
        buffer[i++] = c;
    }
    buffer[i] = '\0';
    
    while(c != '\n' && c != EOF) {
        c = getchar();
    }
}

int main() {
    char entree[100];
    char resultatHexa[200] = "";
    char partieDecimaleHexa[100];
    double nombre;
    long long int partieEntiere;
    double partieDecimale;
    
    while(1) {
        remplirEcran(BLANC, NOIR);
        printf("\n\t=== CONVERTISSEUR DECIMAL VERS HEXADECIMAL ===\n\n");
        printf("Entrez un nombre decimal (entier ou reel) ou 'q' pour quitter : ");
        
        lireEntree(entree, sizeof(entree));
        
        if(entree[0] == 'q' || entree[0] == 'Q') {
            remplirEcran(BLANC, MAGENTA);
            printf("\nAu revoir!\n");
            break;
        }
        
        if(!estNombreValide(entree)) {
            remplirEcran(BLANC, ROUGE);
            printf("\nErreur : Veuillez entrer un nombre decimal valide!\n");
            printf("Exemple: 42.5 ou -13.25\n");
            printf("Appuyez sur Entree pour continuer...");
            getchar();
            continue;
        }
        
        nombre = atof(entree);
        partieEntiere = (long long int)nombre;
        partieDecimale = fabs(nombre - partieEntiere);
        
        resultatHexa[0] = '\0';
        decimalEntierVersHexa(partieEntiere, resultatHexa);
        
        if(partieDecimale > 0) {
            decimalFractionVersHexa(partieDecimale, resultatHexa);
        }
        
        remplirEcran(NOIR, VERT);
        printf("\nLe nombre decimal %s en hexadecimal est : %s\n", entree, resultatHexa);
        printf("\nAppuyez sur Entree pour continuer...");
        getchar();
    }
    
    return 0;
}
