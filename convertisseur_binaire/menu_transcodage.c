#include <stdio.h>
#include <stdlib.h>
#include "menu.h"
#include "transcodage.h"
#include "couleurs.h"
#include "historique.h"
#include "animation.h"

void repet1(int n, char str[]) {
    for (int i = 0; i < n; i++) {
        printf("%s", str);
    }
    printf("\n");
}

void menu_transcodage(void) {
    char choix;
    char entree[100];
    int premiere_fois = 1;

    while(1) {
        if(premiere_fois) {
            remplirEcran(BLANC, CYAN);
            char rep[] = "*-";
            repet1(66, rep);
            char rep2[] = "-";
            repet1(133, rep2);
            repet1(66, rep);
            printf("\n");

            printf("\t\t\t\t\t\t\t MENU TRANSCODAGE\n");
            printf("\n");
            printf("\t\t\t----------------------------------------------------------------------------\n");
            printf("\t\t\t\t\t\t ");
            afficher_texte_anime("1.........DECIMAL EN OCTAL\n", 50);

            printf("\t\t\t----------------------------------------------------------------------------\n");
            printf("\t\t\t\t\t\t ");
            afficher_texte_anime("2.........DECIMAL EN HEXADECIMAL\n", 50);

            printf("\t\t\t----------------------------------------------------------------------------\n");
            printf("\t\t\t\t\t\t ");
            afficher_texte_anime("3.........NOMBRE FRACTIONNAIRE\n", 50);

            printf("\t\t\t----------------------------------------------------------------------------\n");
            printf("\t\t\t\t\t\t ");
            afficher_texte_anime("4.........RETOUR\n", 50);

            printf("\t\t\t----------------------------------------------------------------------------\n");
            printf("\t\t\t\t\t\t ");
            afficher_texte_anime("5.........QUITTER\n", 50);

            printf("\t\t\t----------------------------------------------------------------------------\n");

            printf("\n FAITES VOTRE CHOIX : ");
            choix = getchar();
            while(getchar() != '\n');

            if(choix >= '1' && choix <= '3') {
                printf("Entrez le nombre à convertir : ");
                scanf("%s", entree);
                while(getchar() != '\n');
            }
        }

        switch(choix) {
            case '1':
                decimal_vers_octal(entree);
                break;
            case '2':
                decimal_vers_hexa(entree);
                break;
            case '3':
                nombre_fractionnaire(entree);
                break;
            case '4':
                return;
            case '5':
                confirmation_quitter();
                exit(0);
            default:
                if(premiere_fois) {
                    choix_invalide();
                    break;
                }
        }

        if(choix < '1' || choix > '3') {
            break;
        }

        char reponse;
        printf("\nVoulez-vous convertir un autre nombre ? (O/N) : ");
        reponse = getchar();
        while(getchar() != '\n');

        if(reponse == 'O' || reponse == 'o') {
            printf("\nEntrez le nouveau nombre à convertir : ");
            scanf("%s", entree);
            while(getchar() != '\n');
            premiere_fois = 0;
        } else {
            break;
        }
    }
}
