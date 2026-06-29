#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "menu.h"
#include "couleurs.h"
#include "animation.h"
#include "encodage.h"
#include "historique.h"

void repet2(int n, char str[]) {
    for (int i = 0; i < n; i++) {
        printf("%s", str);
    }
    printf("\n");
}

void menu_principal() {
    // Initialiser le support des caractères spéciaux
    initialiser_console();
    activer_utf8();

    char choix;

    while(1) {
        remplirEcran(VERT,BLANC);
        char rep[] = "*-";
        repet2(66, rep);
        char rep2[] = "-";
        repet2(133, rep2);
        repet2(66, rep);
        printf("\n");

        printf("\t\t\t\t\t\t\t SYSTÈME DE NUMÉRATION               \n");
        printf("\n");
        printf("\t\t\t----------------------------------------------------------------------------\n");
        printf("\t\t\t\t\t\t ");
        afficher_texte_anime("1.............CODAGE\n", 50);

        printf("\t\t\t----------------------------------------------------------------------------\n");
        printf("\t\t\t\t\t\t ");
        afficher_texte_anime("2.............DÉCODAGE\n", 50);

        printf("\t\t\t----------------------------------------------------------------------------\n");
        printf("\t\t\t\t\t\t ");
        afficher_texte_anime("3.............TRANSCODAGE\n", 50);

        printf("\t\t\t----------------------------------------------------------------------------\n");
        printf("\t\t\t\t\t\t ");
        afficher_texte_anime("4.............HISTORIQUE\n", 50);

        printf("\t\t\t----------------------------------------------------------------------------\n");
        printf("\t\t\t\t\t\t ");
        afficher_texte_anime("5.............QUITTER\n", 50);

        printf("\t\t\t----------------------------------------------------------------------------\n");
        printf("\n FAITES VOTRE CHOIX : ");

        choix = getchar();
        while(getchar() != '\n');

        switch(choix) {
            case '1':
                menu_codage();
                break;
            case '2':
                menu_decodage();
                break;
            case '3':
                menu_transcodage();
                break;
            case '4':
                afficherHistorique();
                break;
            case '5':
                confirmation_quitter();
                return;
            default:
                choix_invalide();
                break;
        }
    }
}
