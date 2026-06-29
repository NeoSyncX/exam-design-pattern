#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "couleurs.h"

#define PRECISION 10

const char *hexToBinary[] = {
    "0000", "0001", "0010", "0011",
    "0100", "0101", "0110", "0111",
    "1000", "1001", "1010", "1011",
    "1100", "1101", "1110", "1111"
};

int hexCharToValue(char c) {
    if(c >= '0' && c <= '9') return c - '0';
    if(c >= 'A' && c <= 'F') return c - 'A' + 10;
    if(c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

int estHexadecimal(char c) {
    return (c >= '0' && c <= '9') || 
           (c >= 'A' && c <= 'F') || 
           (c >= 'a' && c <= 'f');
}

int estHexaReelValide(const char *str) {
    int i = 0;
    int pointDecimal = 0;
    
    if(str[0] == '-') {
        i = 1;
    }
    
    for(; str[i] != '\0'; i++) {
        if(str[i] == '.') {
            pointDecimal++;
            if(pointDecimal > 1) return 0;
        } else if(!estHexadecimal(str[i])) {
            return 0;
        }
    }
    
    return 1;
}

void hexaEntierVersBinaire(const char *hexa, char *binaire) {
    int i = 0;
    int j = 0;
    
    if(hexa[0] == '-') {
        binaire[j++] = '-';
        i = 1;
    }
    
    while(hexa[i] == '0' && hexa[i+1] != '\0' && hexa[i+1] != '.') {
        i++;
    }
    
    if(hexa[i] == '0' || hexa[i] == '.') {
        binaire[j++] = '0';
        binaire[j] = '\0';
        return;
    }
    
    while(hexa[i] != '\0' && hexa[i] != '.') {
        int valeur = hexCharToValue(hexa[i]);
        if(valeur != -1) {
            strcpy(&binaire[j], hexToBinary[valeur]);
            j += 4;
        }
        i++;
    }
    binaire[j] = '\0';
}

void hexaDecimalVersBinaire(const char *hexa, char *binaire) {
    double decimal = 0.0;
    int i = 0;
    int puissance = -1;
    
    while(hexa[i] != '.' && hexa[i] != '\0') i++;
    if(hexa[i] == '\0') return;
    i++;
    
    while(hexa[i] != '\0') {
        int valeur = hexCharToValue(hexa[i]);
        if(valeur != -1) {
            decimal += valeur * pow(16, puissance);
            puissance--;
        }
        i++;
    }
    
    strcat(binaire, ".");
    int pos = strlen(binaire);
    
    for(i = 0; i < PRECISION && decimal > 0; i++) {
        decimal *= 2;
        if(decimal >= 1) {
            binaire[pos++] = '1';
            decimal -= 1;
        } else {
            binaire[pos++] = '0';
        }
    }
    binaire[pos] = '\0';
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
    char resultatBinaire[400] = "";
    
    while(1) {
        remplirEcran(BLANC, NOIR);
        printf("\n\t=== CONVERTISSEUR HEXADECIMAL VERS BINAIRE ===\n\n");
        printf("Entrez un nombre hexadecimal (0-9, A-F) ou 'q' pour quitter : ");
        
        lireEntree(entree, sizeof(entree));
        
        if(entree[0] == 'q' || entree[0] == 'Q') {
            remplirEcran(BLANC, MAGENTA);
            printf("\nAu revoir!\n");
            break;
        }
        
        if(!estHexaReelValide(entree)) {
            remplirEcran(BLANC, ROUGE);
            printf("\nErreur : Veuillez entrer un nombre hexadecimal valide!\n");
            printf("Exemple: 1A.C5 ou -FF.8\n");
            printf("Appuyez sur Entree pour continuer...");
            getchar();
            continue;
        }
        
        resultatBinaire[0] = '\0';
        
        hexaEntierVersBinaire(entree, resultatBinaire);
        
        if(strchr(entree, '.') != NULL) {
            hexaDecimalVersBinaire(entree, resultatBinaire);
        }
        
        remplirEcran(NOIR, VERT);
        printf("\nLe nombre hexadecimal %s en binaire est : %s\n", entree, resultatBinaire);
        printf("\nAppuyez sur Entree pour continuer...");
        getchar();
    }
    
    return 0;
}
