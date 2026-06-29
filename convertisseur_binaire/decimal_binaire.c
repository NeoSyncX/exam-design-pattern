#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "couleurs.h"

#define PRECISION 10  // Nombre de bits pour la partie décimale

// Fonction pour vérifier si une chaîne est un nombre valide
int estNombreValide(const char *str) {
    int pointDecimal = 0;
    int i = 0;
    
    // Vérifie si le premier caractère est un signe
    if(str[0] == '-' || str[0] == '+') {
        i = 1;
    }
    
    // Parcourt la chaîne
    for(; str[i] != '\0'; i++) {
        if(str[i] == '.') {
            pointDecimal++;
            if(pointDecimal > 1) return 0;  // Plus d'un point décimal
        } else if(!isdigit(str[i])) {
            return 0;  // Caractère non numérique
        }
    }
    
    return 1;
}

// Fonction pour convertir la partie entière en binaire
void convertirEntierBinaire(long long int nombre, char *resultat) {
    char binaire[65] = "";  // 64 bits + terminateur
    int index = 0;
    int negatif = 0;
    
    if(nombre < 0) {
        negatif = 1;
        nombre = -nombre;
    }
    
    // Cas spécial pour 0
    if(nombre == 0) {
        strcpy(resultat, "0");
        return;
    }
    
    // Conversion en binaire
    while(nombre > 0) {
        binaire[index++] = (nombre % 2) + '0';
        nombre /= 2;
    }
    
    // Ajoute le signe si nécessaire
    if(negatif) {
        resultat[0] = '-';
        resultat++;
    }
    
    // Inverse la chaîne
    for(int i = index - 1; i >= 0; i--) {
        *resultat = binaire[i];
        resultat++;
    }
    *resultat = '\0';
}

// Fonction pour convertir la partie décimale en binaire
void convertirDecimalBinaire(double decimal, char *resultat) {
    int i;
    
    *resultat++ = '.';
    
    // Conversion de la partie décimale
    for(i = 0; i < PRECISION && decimal > 0; i++) {
        decimal *= 2;
        if(decimal >= 1) {
            *resultat++ = '1';
            decimal -= 1;
        } else {
            *resultat++ = '0';
        }
    }
    *resultat = '\0';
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
    char resultatBinaire[200] = "";
    char partieDecimaleBinaire[100];
    double nombre;
    long long int partieEntiere;
    double partieDecimale;
    
    while(1) {
        remplirEcran(BLANC, NOIR);
        printf("\n\t=== CONVERTISSEUR DECIMAL VERS BINAIRE ===\n\n");
        printf("Entrez un nombre decimal (entier ou reel) ou 'q' pour quitter : ");
        
        lireEntree(entree, sizeof(entree));
        
        // Vérifie si l'utilisateur veut quitter
        if(entree[0] == 'q' || entree[0] == 'Q') {
            remplirEcran(BLANC, MAGENTA);
            printf("\nAu revoir!\n");
            break;
        }
        
        // Vérifie si l'entrée est valide
        if(!estNombreValide(entree)) {
            remplirEcran(BLANC, ROUGE);
            printf("\nErreur : Veuillez entrer un nombre valide!\n");
            printf("Appuyez sur Entree pour continuer...");
            getchar();
            continue;
        }
        
        // Conversion de la chaîne en nombre
        nombre = atof(entree);
        partieEntiere = (long long int)nombre;
        partieDecimale = nombre - partieEntiere;
        
        // Conversion de la partie entière
        convertirEntierBinaire(partieEntiere, resultatBinaire);
        
        // Si il y a une partie décimale, la convertir
        if(partieDecimale != 0) {
            convertirDecimalBinaire(partieDecimale < 0 ? -partieDecimale : partieDecimale, 
                                  partieDecimaleBinaire);
            strcat(resultatBinaire, partieDecimaleBinaire);
        }
        
        // Affichage du résultat
        remplirEcran(NOIR, VERT);
        printf("\nLe nombre %s en binaire est : %s\n", entree, resultatBinaire);
        printf("\nAppuyez sur Entree pour continuer...");
        getchar();
    }
    
    return 0;
}
