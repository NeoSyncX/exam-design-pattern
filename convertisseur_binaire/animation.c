#include <stdio.h>
#include <windows.h>
#include "animation.h"

void afficher_texte_anime(const char* texte, int delai_ms) {
    while (*texte) {
        putchar(*texte++);
        Beep(500, 10);  // Fréquence de 500Hz pendant 10ms
        fflush(stdout);
        Sleep(delai_ms);
    }
}
