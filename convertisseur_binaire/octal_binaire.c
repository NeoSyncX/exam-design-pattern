#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "couleurs.h"

// Table de conversion octal vers binaire
const char *octalToBinary[] = {
    "000", "001", "010", "011", "100", "101", "110", "111"
};

// Fonction pour vérifier si une chaîne est un nombre octal valide
int estOctalValide(const char *str) {
    int i = 0;
    
    // Vérifie si le premier caractère est un signe négatif
    if(str[0] == '-') {
        i = 1;
    }
    
    // Vérifie chaque caractère
    for(; str[i] != '\0'; i++) {
        if(str[i] < '0' || str[i] > '7') {
            return 0;  // Non valide si un chiffre n'est pas entre 0 et 7
        }
    }
    
    return 1;
}

// Fonction pour convertir un nombre octal en binaire
void octalVersBinaire(const char *octal, char *binaire) {
    int i = 0;
    int j = 0;
    
    // Gestion du signe négatif
    if(octal[0] == '-') {
        binaire[j++] = '-';
        i = 1;
    }
    
    // Ignore les zéros non significatifs au début
    while(octal[i] == '0' && octal[i+1] != '\0') {
        i++;
    }
    
    // Conversion de chaque chiffre octal
    while(octal[i] != '\0') {
        int digit = octal[i] - '0';
        
        // Si ce n'est pas le premier chiffre et que ce n'est pas après un signe négatif,
        // on n'ajoute pas les zéros non significatifs
        if(i == 0 || (i == 1 && octal[0] == '-') || digit != 0) {
            strcpy(&binaire[j], octalToBinary[digit]);
            j += 3;
        } else {
            // Pour les autres chiffres, on copie la représentation complète
            strcpy(&binaire[j], octalToBinary[digit]);
            j += 3;
        }
        i++;
    }
    binaire[j] = '\0';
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
        printf("\n\t=== CONVERTISSEUR OCTAL VERS BINAIRE ===\n\n");
        printf("Entrez un nombre octal (0-7) ou 'q' pour quitter : ");
        
        lireEntree(entree, sizeof(entree));
        
        // Vérifie si l'utilisateur veut quitter
        if(entree[0] == 'q' || entree[0] == 'Q') {
            remplirEcran(BLANC, MAGENTA);
            printf("\nAu revoir!\n");
            break;
        }
        
        // Vérifie si l'entrée est un octal valide
        if(!estOctalValide(entree)) {
            remplirEcran(BLANC, ROUGE);
            printf("\nErreur : Veuillez entrer un nombre octal valide (composé uniquement de chiffres entre 0 et 7)!\n");
            printf("Appuyez sur Entree pour continuer...");
            getchar();
            continue;
        }
        
        // Conversion
        octalVersBinaire(entree, resultatBinaire);
        
        // Affichage du résultat
        remplirEcran(NOIR, VERT);
        printf("\nLe nombre octal %s en binaire est : %s\n", entree, resultatBinaire);
        printf("\nAppuyez sur Entree pour continuer...");
        getchar();
    }
    
    return 0;
}
