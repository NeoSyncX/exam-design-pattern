#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "couleurs.h"

// Fonction pour afficher le menu
void afficher_menu() {
    system("cls");  // Pour nettoyer l'écran (Windows)
    remplirEcran(BLANC, NOIR);  // Fond noir avec texte blanc pour le menu
    printf("\n\t\t=== MENU PRINCIPAL ===\n");
    printf("\t\t1. Option Un (Bleu)\n");
    printf("\t\t2. Option Deux (Vert)\n");
    printf("\t\t3. Option Trois (Rouge)\n");
    printf("\t\t4. Quitter\n");
    printf("\t\t====================\n");
    printf("\tVotre choix (1-4) : ");
}

int main() {
    int choix;
    char poubelle;

    // Configuration initiale de la console
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);

    afficher_menu();
    
    while(1) {
        if(scanf("%d", &choix) != 1) {
            while((poubelle = getchar()) != '\n');
            remplirEcran(BLANC, ROUGE);  // Fond rouge pour l'erreur
            printf("\tErreur! Entrez un nombre (1-4) : ");
            continue;
        }

        switch(choix) {
            case 1:
                remplirEcran(NOIR, BLEU);  // Fond bleu avec texte noir
                printf("\n\t=== OPTION 1 ===\n");
                printf("\tVous avez choisi l'option 1\n");
                printf("\tEntrez votre choix (1-4) : ");
                break;
            case 2:
                remplirEcran(BLANC, VERT);  // Fond vert avec texte blanc
                printf("\n\t=== OPTION 2 ===\n");
                printf("\tVous avez choisi l'option 2\n");
                printf("\tEntrez votre choix (1-4) : ");
                break;
            case 3:
                remplirEcran(NOIR, JAUNE);  // Fond jaune avec texte noir
                printf("\n\t=== OPTION 3 ===\n");
                printf("\tVous avez choisi l'option 3\n");
                printf("\tEntrez votre choix (1-4) : ");
                break;
            case 4:
                remplirEcran(BLANC, MAGENTA);  // Fond magenta avec texte blanc
                printf("\n\tAu revoir!\n");
                remplirEcran(BLANC, NOIR);  // Retour aux couleurs par défaut
                return 0;
            default:
                remplirEcran(BLANC, ROUGE);  // Fond rouge pour l'erreur
                printf("\n\tOption invalide!\n");
                printf("\tEntrez votre choix (1-4) : ");
        }
    }

    return 0;
}
