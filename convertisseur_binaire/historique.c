#include <stdio.h>
#include <time.h>
#include <string.h>
#include "historique.h"
#include "couleurs.h"

void ajouterHistorique(const char* typeConversion, const char* entree, const char* resultat) {
    FILE *fichier;
    time_t maintenant;
    struct tm *temps_info;
    char date_heure[26];
    
    fichier = fopen("historique.txt", "a");
    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier historique\n");
        return;
    }
    
    time(&maintenant);
    temps_info = localtime(&maintenant);
    strftime(date_heure, sizeof(date_heure), "%Y-%m-%d %H:%M:%S", temps_info);
    
    fprintf(fichier, "[%s] %s : %s -> %s\n", 
            date_heure, typeConversion, entree, resultat);
    
    fclose(fichier);
}

void afficherHistorique(void) {
    FILE *fichier;
    char ligne[256];
    int nbConversions = 0;

    remplirEcran(NOIR, JAUNE);
    printf("\n\t\t\t=== HISTORIQUE DES CONVERSIONS ===\n\n");

    fichier = fopen("historique.txt", "r");
    if (fichier == NULL) {
        printf("Aucun historique disponible.\n");
        printf("\nAppuyez sur Entrée pour continuer...");
        getchar();
        return;
    }

    while (fgets(ligne, sizeof(ligne), fichier)) {
        printf("%s", ligne);
        nbConversions++;
    }

    printf("\nNombre total de conversions : %d\n", nbConversions);
    printf("\nAppuyez sur Entrée pour continuer...");
    getchar();

    fclose(fichier);
}
