#include <windows.h>
#include <locale.h>
#include "encodage.h"

void initialiser_console(void) {
    // Définir le code page à UTF-8
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    
    // Définir la locale en français
    setlocale(LC_ALL, "fr_FR.UTF-8");
}

void activer_utf8(void) {
    // Activer le support UTF-8 pour la console Windows
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
