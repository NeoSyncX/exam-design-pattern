#include <stdio.h>
#include "couleurs.h"

void choix_invalide(void) {
    remplirEcran(BLANC, ROUGE);
    printf("\nChoix invalide! Veuillez réessayer.\n");
    printf("Appuyez sur Entrée pour continuer...");
    getchar();
}
