#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "couleurs.h"

#define PRECISION 10  // Nombre de bits pour la partie décimale

// Table de conversion hexadécimal vers binaire
const char *hexToBinary[] = {
    "0000", "0001", "0010", "0011",  // 0-3
    "0100", "0101", "0110", "0111",  // 4-7
    "1000", "1001", "1010", "1011",  // 8-B
    "1100", "1101", "1110", "1111"   // C-F
};

// Fonction pour convertir un caractère hexadécimal en valeur
int hexCharToValue(char c) {
    if(c >= '0' && c <= '9') return c - '0';
    if(c >= 'A' && c <= 'F') return c - 'A' + 10;
    if(c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;  // Caractère invalide
}

// Fonction pour vérifier si un caractère est hexadécimal
int estHexadecimal(char c) {
    return (c >= '0' && c <= '9') || 
           (c >= 'A' && c <= 'F') || 
           (c >= 'a' && c <= 'f');
}

// Fonction pour vérifier si une chaîne est un nombre hexadécimal réel valide
int estHexaReelValide(const char *str) {
    int i = 0;
    int pointDecimal = 0;
    
    // Vérifie si le premier caractère est un signe négatif
    if(str[0] == '-') {
        i = 1;
    }
    
    // Vérifie chaque caractère
    for(; str[i] != '\0'; i++) {
        if(str[i] == '.') {
            pointDecimal++;
            if(pointDecimal > 1) return 0;  // Plus d'un point décimal
        } else if(!estHexadecimal(str[i])) {
            return 0;  // Non valide si ce n'est pas un caractère hexadécimal
        }
    }
    
    return 1;
}

// Fonction pour convertir la partie entière hexadécimale en binaire
void hexaEntierVersBinaire(const char *hexa, char *binaire) {
    int i = 0;
    int j = 0;
    
    // Gestion du signe négatif
    if(hexa[0] == '-') {
        binaire[j++] = '-';
        i = 1;
    }
    
    // Ignore les zéros non significatifs au début
    while(hexa[i] == '0' && hexa[i+1] != '\0' && hexa[i+1] != '.') {
        i++;
    }
    
    // Si tous les chiffres sont des zéros
    if(hexa[i] == '0' || hexa[i] == '.') {
        binaire[j++] = '0';
        binaire[j] = '\0';
        return;
    }
    
    // Conversion de chaque chiffre hexadécimal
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

// Fonction pour convertir la partie décimale hexadécimale en binaire
void hexaDecimalVersBinaire(const char *hexa, char *binaire) {
    double decimal = 0.0;
    int i = 0;
    int puissance = -1;
    
    // Trouver le point décimal
    while(hexa[i] != '.' && hexa[i] != '\0') i++;
    if(hexa[i] == '\0') return;  // Pas de partie décimale
    i++;  // Passer le point
    
    // Convertir la partie décimale hexadécimale en décimal
    while(hexa[i] != '\0') {
        int valeur = hexCharToValue(hexa[i]);
        if(valeur != -1) {
            decimal += valeur * pow(16, puissance);
            puissance--;
        }
        i++;
    }
    
    // Convertir en binaire
    strcat(binaire, ".");
    int pos = strlen(binaire);
    
    // Conversion de la partie décimale en binaire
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

// Fonction pour lire une entrée sécurisée
void lireEntree(char *buffer, int taille) {
    int i = 0;
    char c;
    
    while((c = getchar()) != '\n' && c != EOF && i < taille - 1) {
        buffer[i++] = c;
    }
    buffer[i] = '\0';
    
    // Vide le buffer si nécessaire
    while(c != '\n' && c != EOF) {
        c = getchar();
    }
}

int main() {
    char entree[100];
    char resultatBinaire[400] = "";  // Plus grand car chaque chiffre hexa donne 4 bits
    
    while(1) {
        remplirEcran(BLANC, NOIR);
        printf("\n\t=== CONVERTISSEUR HEXADECIMAL VERS BINAIRE ===\n\n");
        printf("Entrez un nombre hexadecimal (0-9, A-F) ou 'q' pour quitter : ");
        
        lireEntree(entree, sizeof(entree));
        
        // Vérifie si l'utilisateur veut quitter
        if(entree[0] == 'q' || entree[0] == 'Q') {
            remplirEcran(BLANC, MAGENTA);
            printf("\nAu revoir!\n");
            break;
        }
        
        // Vérifie si l'entrée est un hexadécimal valide
        if(!estHexaReelValide(entree)) {
            remplirEcran(BLANC, ROUGE);
            printf("\nErreur : Veuillez entrer un nombre hexadecimal valide!\n");
            printf("Exemple: 1A.C5 ou -FF.8\n");
            printf("Appuyez sur Entree pour continuer...");
            getchar();
            continue;
        }
        
        // Réinitialise le résultat
        resultatBinaire[0] = '\0';
        
        // Conversion de la partie entière
        hexaEntierVersBinaire(entree, resultatBinaire);
        
        // Conversion de la partie décimale si elle existe
        if(strchr(entree, '.') != NULL) {
            hexaDecimalVersBinaire(entree, resultatBinaire);
        }
        
        // Affichage du résultat
        remplirEcran(NOIR, VERT);
        printf("\nLe nombre hexadecimal %s en binaire est : %s\n", entree, resultatBinaire);
        printf("\nAppuyez sur Entree pour continuer...");
        getchar();
    }
    
    return 0;
}
