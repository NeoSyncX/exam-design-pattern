#include <stdio.h>
#include "color_utils.h"
#include "error_messages.h"

void afficher_digit_non_valide(void) {
    remplirEcran(NOIR, ROUGE);
    printf("\nErreur : Digit non valide !\n");
}

void afficher_choix_invalide(void) {
    remplirEcran(NOIR, ROUGE);
    printf("\nErreur : Choix invalide !\n");
}
