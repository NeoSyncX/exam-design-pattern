#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "couleurs.h"

#define PRECISION 10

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

void completerBinaire(char *binaire, int *debut) {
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

void binaireVersOctal(const char *binaire, char *octal) {
    char temp[1024];
    int i = 0, j = 0;
    int debut = 0;
    
    if(binaire[0] == '-') {
        temp[j++] = '-';
        i = 1;
        debut = 1;
    }
    
    strcpy(temp + j, binaire + i);
    
    char *point = strchr(temp, '.');
    if(point) *point = '\0';
    
    completerBinaire(temp, &debut);
    
    for(i = debut; temp[i] != '\0'; i += 3) {
        int val = (temp[i] - '0') * 4 + 
                 (temp[i+1] - '0') * 2 + 
                 (temp[i+2] - '0');
        octal[j++] = val + '0';
    }
    
    if(point) {
        octal[j++] = '.';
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
            octal[j++] = val + '0';
        }
    }
    
    octal[j] = '\0';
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
    char resultat[400] = "";
    
    while(1) {
        remplirEcran(BLANC, NOIR);
        printf("\n\t=== CONVERTISSEUR BINAIRE VERS OCTAL ===\n\n");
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
        
        binaireVersOctal(entree, resultat);
        
        remplirEcran(NOIR, VERT);
        printf("\nLe nombre binaire %s en octal est : %s\n", entree, resultat);
        printf("\nAppuyez sur Entree pour continuer...");
        getchar();
    }
    
    return 0;
}
