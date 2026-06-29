#include <stdio.h>
#include <time.h>
#include <string.h>
#include "conversion_log.h"

void ajouterConversion(const char* typeConversion, const char* entree, const char* resultat) {
    FILE *fichier;
    time_t maintenant;
    struct tm *temps_info;
    char date_heure[26];
    
    fichier = fopen("conversions.txt", "a");
    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier de log\n");
        return;
    }
    
    time(&maintenant);
    temps_info = localtime(&maintenant);
    strftime(date_heure, sizeof(date_heure), "%Y-%m-%d %H:%M:%S", temps_info);
    
    fprintf(fichier, "[%s] %s : %s -> %s\n", 
            date_heure, typeConversion, entree, resultat);
    
    fclose(fichier);
}
