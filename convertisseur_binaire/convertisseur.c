#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

void convertir_entier_en_binaire(int nombre) {
    if (nombre < 0) {
        printf("-");
        nombre = -nombre;
    }
    
    // Pour stocker le résultat binaire
    int binaire[32];
    int i = 0;
    
    // Si le nombre est 0
    if (nombre == 0) {
        printf("0");
        return;
    }
    
    // Conversion en binaire
    while (nombre > 0) {
        binaire[i] = nombre % 2;
        nombre = nombre / 2;
        i++;
    }
    
    // Affichage du résultat (en ordre inverse)
    for (int j = i - 1; j >= 0; j--) {
        printf("%d", binaire[j]);
    }
}

void convertir_decimal_en_binaire(double partie_decimale) {
    printf(".");
    int precision = 10; // Nombre de bits pour la partie décimale
    
    for (int i = 0; i < precision && partie_decimale > 0; i++) {
        partie_decimale *= 2;
        int bit = (int)partie_decimale;
        printf("%d", bit);
        partie_decimale -= bit;
    }
}

int main() {
    char input[100];
    double nombre;
    
    while (1) {
        printf("Entrez un nombre (ou 'q' pour quitter): ");
        scanf("%s", input);
        
        if (input[0] == 'q' || input[0] == 'Q') {
            break;
        }
        
        nombre = atof(input);
        printf("Le nombre %s en binaire est : ", input);
        
        // Gestion de la partie entière
        int partie_entiere = (int)fabs(nombre);
        convertir_entier_en_binaire(partie_entiere);
        
        // Gestion de la partie décimale si c'est un nombre réel
        double partie_decimale = fabs(nombre) - partie_entiere;
        if (partie_decimale > 0) {
            convertir_decimal_en_binaire(partie_decimale);
        }
        
        printf("\n");
    }
    
    return 0;
}
