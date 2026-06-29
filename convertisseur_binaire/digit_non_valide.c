#include <stdio.h>
#include "couleurs.h"

void afficher_digit_non_valide(void) {
    remplirEcran(BLANC, ROUGE);
    printf("\nErreur : Caractère non valide détecté!\n");
    printf("Veuillez n'utiliser que les caractères autorisés.\n");
    printf("Appuyez sur Entrée pour continuer...");
    getchar();
}
