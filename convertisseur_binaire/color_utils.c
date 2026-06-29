#include <windows.h>
#include <stdio.h>
#include "color_utils.h"

void changerCouleur(int texte, int fond) {
    HANDLE H = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(H, fond * 16 + texte);
}

void remplirEcran(int texte, int fond) {
    HANDLE H = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coordScreen = {0, 0};
    DWORD cCharsWritten;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD dwConSize;

    GetConsoleScreenBufferInfo(H, &csbi);
    dwConSize = csbi.dwSize.X * csbi.dwSize.Y;
    
    SetConsoleTextAttribute(H, fond * 16 + texte);
    
    FillConsoleOutputCharacter(H, ' ', dwConSize, coordScreen, &cCharsWritten);
    FillConsoleOutputAttribute(H, fond * 16 + texte, dwConSize, coordScreen, &cCharsWritten);
    
    SetConsoleCursorPosition(H, coordScreen);
}
