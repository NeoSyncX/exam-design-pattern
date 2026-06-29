#include <windows.h>
#include "couleurs.h"

// Fonction pour changer la couleur du texte et du fond
void changerCouleur(int texte, int fond) {
    HANDLE H = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(H, fond * 16 + texte);
}

// Fonction pour remplir l'écran avec une couleur
void remplirEcran(int texte, int fond) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    COORD coordScreen = {0, 0};
    DWORD cCharsWritten;
    DWORD dwConSize;

    // Obtenir les dimensions de la console
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    dwConSize = csbi.dwSize.X * csbi.dwSize.Y;

    // Changer la couleur
    changerCouleur(texte, fond);

    // Remplir l'écran avec des espaces de la couleur choisie
    FillConsoleOutputCharacter(hConsole, ' ', dwConSize, coordScreen, &cCharsWritten);
    FillConsoleOutputAttribute(hConsole, fond * 16 + texte, dwConSize, coordScreen, &cCharsWritten);

    // Replacer le curseur au début
    SetConsoleCursorPosition(hConsole, coordScreen);
}

// Fonction pour faire clignoter le texte
void clignoter_texte(const char* texte, int couleurFond1, int couleurTexte1, 
                     int couleurFond2, int couleurTexte2, int nbClignements, int delai_ms) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coordonnees;
    CONSOLE_SCREEN_BUFFER_INFO csbi;

    // Sauvegarder la position actuelle du curseur
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    coordonnees = csbi.dwCursorPosition;

    for(int i = 0; i < nbClignements; i++) {
        // Première couleur
        SetConsoleTextAttribute(hConsole, couleurFond1 * 16 + couleurTexte1);
        SetConsoleCursorPosition(hConsole, coordonnees);
        printf("%s", texte);
        Sleep(delai_ms);

        // Deuxième couleur
        SetConsoleTextAttribute(hConsole, couleurFond2 * 16 + couleurTexte2);
        SetConsoleCursorPosition(hConsole, coordonnees);
        printf("%s", texte);
        Sleep(delai_ms);
    }

    // Restaurer la position du curseur
    SetConsoleCursorPosition(hConsole, coordonnees);
}
