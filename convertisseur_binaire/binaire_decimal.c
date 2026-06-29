#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "couleurs.h"

int estBinaireValide(const char *str) {
    int i = 0;
    int pointDecimal = 0;
    
    if(str[0] == '-') {
        i = 1;
    }
    
    for(; str[i] != '\0'; i++) {
        if(str[i] == '.') {
            pointDecimal++;
            if(pointDecimal > 1) return 0;
        } else if(str[i] != '0' && str[i] != '1') {
            return 0;
        }
    }
    
    return 1;
}

double binaireVersDecimal(const char *binaire) {
    double decimal = 0.0;
    int i = 0;
    int negatif = 0;
    
    if(binaire[0] == '-') {
        negatif = 1;
        i = 1;
    }
    
    while(binaire[i] != '\0' && binaire[i] != '.') {
        decimal = decimal * 2 + (binaire[i] - '0');
        i++;
    }
    
    if(binaire[i] == '.') {
        double puissance = -1;
        i++;
        
        while(binaire[i] != '\0') {
            decimal += (binaire[i] - '0') * pow(2, puissance);
            puissance--;
            i++;
        }
    }
    
    return negatif ? -decimal : decimal;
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

void afficherResultat(double nombre) {
    double partieEntiere;
    double partieDecimale = modf(fabs(nombre), &partieEntiere);
    
    if(partieDecimale == 0.0) {
        printf("\nLe nombre decimal est : %.0f\n", nombre);
    } else {
        printf("\nLe nombre decimal est : %.10f\n", nombre);
    }
}

int main() {
    char entree[100];
    double resultat;
    
    while(1) {
        remplirEcran(BLANC, NOIR);
        printf("\n\t=== CONVERTISSEUR BINAIRE VERS DECIMAL ===\n\n");
        printf("Entrez un nombre binaire (0 et 1) ou 'q' pour quitter : ");
        
        lireEntree(entree, sizeof(entree));
        
        if(entree[0] == 'q' || entree[0] == 'Q') {
            remplirEcran(BLANC, MAGENTA);
            printf("\nAu revoir!\n");
            break;
        }
        
        if(!estBinaireValide(entree)) {
            remplirEcran(BLANC, ROUGE);
            printf("\nErreur : Veuillez entrer un nombre binaire valide!\n");
            printf("Exemple: 1010.11 ou -1101.01\n");
            printf("Appuyez sur Entree pour continuer...");
            getchar();
            continue;
        }
        
        resultat = binaireVersDecimal(entree);
        
        remplirEcran(NOIR, VERT);
        printf("\nLe nombre binaire %s", entree);
        afficherResultat(resultat);
        printf("\nAppuyez sur Entree pour continuer...");
        getchar();
    }
    
    return 0;
}
