#ifndef COULEURS_H
#define COULEURS_H

// Codes des couleurs disponibles
enum Couleurs {
    NOIR = 0,
    BLEU = 1,
    VERT = 2,
    CYAN = 3,
    ROUGE = 4,
    MAGENTA = 5,
    JAUNE = 6,
    BLANC = 7
};

// Prototypes des fonctions
void changerCouleur(int texte, int fond);
void remplirEcran(int texte, int fond);
void clignoter_texte(const char* texte, int couleurFond1, int couleurTexte1, 
                     int couleurFond2, int couleurTexte2, int nbClignements, int delai_ms);

#endif // COULEURS_H
