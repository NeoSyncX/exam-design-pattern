#include <stdio.h>
#include <windows.h>
#include <conio.h>
#include <time.h>
#include <process.h>
#include "couleurs.h"
#include "erreurs.h"
#include "historique.h"

// Variable globale pour contrôler le thread de flash
static int continuer_flash = 1;

// Fonction exécutée par le thread
unsigned __stdcall flash_periodique(void* arg) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    while(continuer_flash) {
        Sleep(10000); // Attendre 10 secondes
        if(!continuer_flash) break;

        // Flash rapide
        SetConsoleTextAttribute(hConsole, BLANC * 16 + BLANC); // Tout en blanc
        Sleep(100);
        SetConsoleTextAttribute(hConsole, BLANC * 16 + ROUGE); // Retour aux couleurs normales
    }
    return 0;
}

void afficher_digit_non_valide(void) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    int flash_count = 0;
    clock_t start_time, current_time;
    
    remplirEcran(BLANC, ROUGE);
    printf("\nErreur : Caractère non valide détecté!\n");
    printf("Veuillez n'utiliser que les caractères autorisés.\n");
    printf("Appuyez sur Entrée pour continuer...");

    start_time = clock();

    while (!_kbhit()) { // Tant qu'aucune touche n'est pressée
        current_time = clock();
        
        // Si 10 secondes se sont écoulées
        if ((current_time - start_time) >= 10000) {
            // Flash blanc pendant 1 seconde
            SetConsoleTextAttribute(hConsole, BLANC * 16 + BLANC);
            Sleep(1000);
            // Retour aux couleurs d'erreur
            SetConsoleTextAttribute(hConsole, BLANC * 16 + ROUGE);
            
            // Réinitialiser le compteur de temps
            start_time = clock();
        }
        Sleep(100); // Petit délai pour ne pas surcharger le CPU
    }
    
    getchar(); // Vider le buffer
}

void choix_invalide(void) {
    remplirEcran(BLANC, ROUGE);
    
    printf("\n");
    clignoter_texte("ERREUR : Choix invalide!\n", BLANC, ROUGE, ROUGE, BLANC, 5, 200);
    clignoter_texte("Veuillez choisir une option valide.\n", BLANC, ROUGE, ROUGE, BLANC, 5, 200);
    
    printf("\nAppuyez sur Entrée pour continuer...");
    getchar();
}

void confirmation_quitter(void) {
    char choix;
    
    remplirEcran(NOIR, JAUNE);
    printf("\n");
    clignoter_texte("Êtes-vous sûr de vouloir quitter ? (O/N) : ", NOIR, JAUNE, JAUNE, NOIR, 3, 300);
    
    choix = getchar();
    while(getchar() != '\n');
    
    if(choix == 'O' || choix == 'o') {
        remplirEcran(NOIR, VERT);
        printf("\n");
        clignoter_texte("Au revoir !\n", NOIR, VERT, VERT, NOIR, 3, 300);
        exit(0);
    }
}
