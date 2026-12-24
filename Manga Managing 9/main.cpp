#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include <QApplication>
#include "apli.h"

int main(int argc, char *argv[]) {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    #endif

    // Crée l'instance Qt une seule fois pour toute la durée du programme
    QApplication app(argc, argv);

    apli program;
    program.executer();

    return 0;
}
