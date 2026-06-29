#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "couleurs.h"

#define PRECISION 10  // Nombre de bits pour la partie décimale

// Table de conversion octal vers binaire
const char *octalToBinary[] = {
    "000", "001", "010", "011", "100", "101", "110", "111"
};

// Fonction pour vérifier si une chaîne est un nombre octal réel valide
int estOctalReelValide(const char *str) {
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
        } else if(str[i] < '0' || str[i] > '7') {
            return 0;  // Non valide si un chiffre n'est pas entre 0 et 7
        }
    }
    
    return 1;
}

// Fonction pour convertir la partie entière octale en binaire
void octalEntierVersBinaire(const char *octal, char *binaire) {
    int i = 0;
    int j = 0;
    
    // Gestion du signe négatif
    if(octal[0] == '-') {
        binaire[j++] = '-';
        i = 1;
    }
    
    // Ignore les zéros non significatifs au début
    while(octal[i] == '0' && octal[i+1] != '\0' && octal[i+1] != '.') {
        i++;
    }
    
    // Conversion de chaque chiffre octal
    while(octal[i] != '\0' && octal[i] != '.') {
        int digit = octal[i] - '0';
        strcpy(&binaire[j], octalToBinary[digit]);
        j += 3;
        i++;
    }
    binaire[j] = '\0';
}

// Fonction pour convertir la partie décimale octale en binaire
void octalDecimalVersBinaire(const char *octal, char *binaire) {
    double decimal = 0.0;
    int i = 0;
    int puissance = -1;
    
    // Trouver le point décimal
    while(octal[i] != '.' && octal[i] != '\0') i++;
    if(octal[i] == '\0') return;  // Pas de partie décimale
    i++;  // Passer le point
    
    // Convertir la partie décimale octale en décimal
    while(octal[i] != '\0') {
        decimal += (octal[i] - '0') * pow(8, puissance);
        puissance--;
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
    char resultatBinaire[400] = "";  // Plus grand car chaque chiffre octal donne 3 bits
    
    while(1) {
        remplirEcran(BLANC, NOIR);
        printf("\n\t=== CONVERTISSEUR OCTAL REEL VERS BINAIRE ===\n\n");
        printf("Entrez un nombre octal (0-7, peut inclure une partie decimale) ou 'q' pour quitter : ");
        
        lireEntree(entree, sizeof(entree));
        
        // Vérifie si l'utilisateur veut quitter
        if(entree[0] == 'q' || entree[0] == 'Q') {
            remplirEcran(BLANC, MAGENTA);
            printf("\nAu revoir!\n");
            break;
        }
        
        // Vérifie si l'entrée est un octal valide
        if(!estOctalReelValide(entree)) {
            remplirEcran(BLANC, ROUGE);
            printf("\nErreur : Veuillez entrer un nombre octal valide (compose uniquement de chiffres entre 0 et 7)!\n");
            printf("Exemple: 17.24 ou -5.6\n");
            printf("Appuyez sur Entree pour continuer...");
            getchar();
            continue;
        }
        
        // Réinitialise le résultat
        resultatBinaire[0] = '\0';
        
        // Conversion de la partie entière
        octalEntierVersBinaire(entree, resultatBinaire);
        
        // Conversion de la partie décimale si elle existe
        if(strchr(entree, '.') != NULL) {
            octalDecimalVersBinaire(entree, resultatBinaire);
        }
        
        // Affichage du résultat
        remplirEcran(NOIR, VERT);
        printf("\nLe nombre octal %s en binaire est : %s\n", entree, resultatBinaire);
        printf("\nAppuyez sur Entree pour continuer...");
        getchar();
    }
    
    return 0;
}
