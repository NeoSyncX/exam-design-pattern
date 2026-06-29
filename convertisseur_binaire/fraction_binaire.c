#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "couleurs.h"
#include "historique.h"

#define PRECISION 32

typedef struct {
    long long numerateur;
    long long denominateur;
    int estNegatif;
} Fraction;

int estFractionValide(const char *str, Fraction *frac) {
    char *slash = strchr(str, '/');
    if (!slash) return 0;
    
    char num[50], den[50];
    int i = 0, j = 0;
    
    frac->estNegatif = 0;
    
    if (str[0] == '-') {
        frac->estNegatif = 1;
        i = 1;
    }
    
    while (str + i != slash) {
        if (!isdigit(str[i])) return 0;
        num[j++] = str[i++];
    }
    num[j] = '\0';
    
    i = 1;
    j = 0;
    while (slash[i] != '\0') {
        if (!isdigit(slash[i])) return 0;
        den[j++] = slash[i++];
    }
    den[j] = '\0';
    
    if (strlen(num) == 0 || strlen(den) == 0) return 0;
    
    frac->numerateur = atoll(num);
    frac->denominateur = atoll(den);
    
    return frac->denominateur != 0;
}

void simplifierFraction(Fraction *frac) {
    long long a = llabs(frac->numerateur);
    long long b = llabs(frac->denominateur);
    long long temp;
    
    while (b != 0) {
        temp = a % b;
        a = b;
        b = temp;
    }
    
    frac->numerateur /= a;
    frac->denominateur /= a;
}

void fractionVersBinaire(Fraction frac, char *resultat) {
    char binaire[PRECISION + 10] = "";
    int pos = 0;
    long long quotient;
    
    if (frac.estNegatif) {
        binaire[pos++] = '-';
    }
    
    quotient = llabs(frac.numerateur) / frac.denominateur;
    long long reste = llabs(frac.numerateur) % frac.denominateur;
    
    if (quotient == 0) {
        binaire[pos++] = '0';
    } else {
        char temp[64];
        int tempPos = 0;
        
        while (quotient > 0) {
            temp[tempPos++] = (quotient % 2) + '0';
            quotient /= 2;
        }
        
        while (tempPos > 0) {
            binaire[pos++] = temp[--tempPos];
        }
    }
    
    if (reste > 0) {
        binaire[pos++] = '.';
        int precision = PRECISION;
        
        while (reste > 0 && precision > 0) {
            reste *= 2;
            if (reste >= frac.denominateur) {
                binaire[pos++] = '1';
                reste -= frac.denominateur;
            } else {
                binaire[pos++] = '0';
            }
            precision--;
        }
    }
    
    binaire[pos] = '\0';
    strcpy(resultat, binaire);
}

void lireEntree(char *buffer, int taille) {
    int i = 0;
    char c;
    
    while((c = getchar()) != '\n' && c != EOF && i < taille - 1) {
        buffer[i++] = c;
    }
    buffer[i] = '\0';
    
    while(c != '\n' && c != EOF) {
        c = getchar();
    }
}

int main() {
    char entree[100];
    char resultat[PRECISION + 10];
    Fraction frac;
    
    while(1) {
        remplirEcran(BLANC, NOIR);
        printf("\n\t=== CONVERTISSEUR FRACTION VERS BINAIRE ===\n\n");
        printf("Entrez une fraction (n/d) ou 'q' pour quitter : ");
        
        lireEntree(entree, sizeof(entree));
        
        if(entree[0] == 'q' || entree[0] == 'Q') {
            remplirEcran(BLANC, MAGENTA);
            printf("\nAu revoir!\n");
            break;
        }
        
        if(!estFractionValide(entree, &frac)) {
            remplirEcran(BLANC, ROUGE);
            printf("\nErreur : Veuillez entrer une fraction valide!\n");
            printf("Exemple: 1/2, 3/4, -5/8\n");
            printf("Appuyez sur Entree pour continuer...");
            getchar();
            continue;
        }
        
        simplifierFraction(&frac);
        fractionVersBinaire(frac, resultat);
        
        remplirEcran(NOIR, VERT);
        printf("\nLa fraction %s en binaire est : %s\n", entree, resultat);
        
        ajouterHistorique("Fraction vers Binaire", entree, resultat);
        
        if (strchr(resultat, '.')) {
            printf("(Affichage limite a %d bits apres la virgule)\n", PRECISION);
        }
        printf("\nAppuyez sur Entree pour continuer...");
        getchar();
    }
    
    return 0;
}
