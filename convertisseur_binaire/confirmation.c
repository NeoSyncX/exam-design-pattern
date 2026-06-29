#include <stdio.h>
#include <stdlib.h>
#include "couleurs.h"

void confirmation_quitter(void) {
    char choix;
    
    remplirEcran(BLANC, ROUGE);
    printf("\nVoulez-vous vraiment quitter ? (O/N) : ");
    
    choix = getchar();
    while(getchar() != '\n');
    
    if(choix == 'O' || choix == 'o') {
        remplirEcran(BLANC, MAGENTA);
        printf("\nAu revoir!\n");
        exit(0);
    }
}
