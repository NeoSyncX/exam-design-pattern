#include <stdio.h>
#include <stdlib.h>
#include "menu.h"
#include "codage.h"
#include "couleurs.h"
#include "historique.h"
#include "animation.h"

void repet3(int n, char str[]) {
    for (int i = 0; i < n; i++) {
        printf("%s", str);
    }
    printf("\n");
}

void menu_codage(void) {
    char choix;
    char entree[100];
    int premiere_fois = 1;

    while(1) {
        if(premiere_fois) {
            remplirEcran(NOIR,VERT);
            char rep[] = "*-";
            repet3(66, rep);
            char rep2[] = "-";
            repet3(133, rep2);
            repet3(66, rep);
            printf("\n");

            printf("\t\t\t\t\t\t\t MENU CODAGE\n\n");

            printf("\t\t\t----------------------------------------------------------------------------\n");
            printf("\t\t\t\t\t\t ");
            afficher_texte_anime("1.........DECIMAL EN BINAIRE\n", 50);

            printf("\t\t\t----------------------------------------------------------------------------\n");
            printf("\t\t\t\t\t\t ");
            afficher_texte_anime("2.........OCTAL EN BINAIRE\n", 50);

            printf("\t\t\t----------------------------------------------------------------------------\n");
            printf("\t\t\t\t\t\t ");
            afficher_texte_anime("3.........HEXADECIMAL EN BINAIRE\n", 50);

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
                decimal_vers_binaire(entree);
                break;
            case '2':
                octal_vers_binaire(entree);
                break;
            case '3':
                hexa_vers_binaire(entree);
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
