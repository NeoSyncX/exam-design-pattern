#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Fonction pour convertir binaire en décimal
int binaire_en_decimal(char *binaire) {
    int decimal = 0;
    int puissance = 0;
    int longueur = strlen(binaire);
    
    for(int i = longueur - 1; i >= 0; i--) {
        if(binaire[i] == '1') {
            decimal += pow(2, puissance);
        }
        puissance++;
    }
    return decimal;
}

// Fonction pour convertir binaire en octal
void binaire_en_octal(char *binaire) {
    int decimal = binaire_en_decimal(binaire);
    printf("\nLe nombre en octal est : %o\n", decimal);
}

// Fonction pour convertir binaire en hexadécimal
void binaire_en_hexadecimal(char *binaire) {
    int decimal = binaire_en_decimal(binaire);
    printf("\nLe nombre en hexadecimal est : %X\n", decimal);
}

// Fonction pour vérifier si une chaîne est un nombre binaire valide
int est_binaire_valide(char *binaire) {
    for(int i = 0; binaire[i] != '\0'; i++) {
        if(binaire[i] != '0' && binaire[i] != '1') {
            return 0;
        }
    }
    return 1;
}

// Fonction pour sécuriser la saisie d'un entier
int saisir_entier() {
    int nombre;
    char buffer[100];
    char *endPtr;
    
    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            // Supprime le retour à la ligne
            buffer[strcspn(buffer, "\n")] = 0;
            
            // Convertit la chaîne en nombre
            nombre = strtol(buffer, &endPtr, 10);
            
            // Vérifie si la conversion est valide
            if (*endPtr == '\0') {
                return nombre;
            }
        }
        // Vide le buffer d'entrée
        while (getchar() != '\n');
        printf("Erreur : Veuillez entrer un nombre valide : ");
    }
}

void afficher_menu() {
    printf("\n\t\t\t\t\t\tMENU DECODAGE\n");
    printf("\t\t\t----------------------------------------------------------------------------\n");
    printf("\t\t\t\t\t\t 1.........BINAIRE EN DECIMAL\n");
    printf("\t\t\t----------------------------------------------------------------------------\n");
    printf("\t\t\t\t\t\t 2.........BINAIRE EN OCTAL\n");
    printf("\t\t\t----------------------------------------------------------------------------\n");
    printf("\t\t\t\t\t\t 3.........BINAIRE EN HEXADECIMAL\n");
    printf("\t\t\t----------------------------------------------------------------------------\n");
    printf("\t\t\t\t\t\t 4.........RETOUR\n");
    printf("\t\t\t----------------------------------------------------------------------------\n");
    printf("\t\t\t\t\t\t 5.........QUITTER\n");
    printf("\t\t\t----------------------------------------------------------------------------\n");
}

int main() {
    int choix;
    char binaire[65];  // Assez grand pour contenir un nombre binaire de 64 bits
    
    do {
        afficher_menu();
        printf("\nEntrez votre choix (1-5): ");
        choix = saisir_entier();
        
        if(choix >= 1 && choix <= 3) {
            printf("\nEntrez un nombre binaire : ");
            scanf("%s", binaire);
            
            if(!est_binaire_valide(binaire)) {
                printf("\nErreur : Veuillez entrer un nombre binaire valide (composé uniquement de 0 et 1)\n");
                // Vide le buffer d'entrée
                while (getchar() != '\n');
                continue;
            }
        }
        
        switch(choix) {
            case 1:
                printf("\nLe nombre en decimal est : %d\n", binaire_en_decimal(binaire));
                break;
            case 2:
                binaire_en_octal(binaire);
                break;
            case 3:
                binaire_en_hexadecimal(binaire);
                break;
            case 4:
                printf("\nRetour au menu principal...\n");
                break;
            case 5:
                printf("\nAu revoir!\n");
                break;
            default:
                printf("\nChoix invalide! Veuillez choisir entre 1 et 5.\n");
        }
    } while(choix != 5);
    
    return 0;
}
