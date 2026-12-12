// Wygenerowane z pomocą: Claude – tymczasowy program konsolowy (przed dodaniem GUI)
#include <iostream>

#include "budzet/Wersja.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    // Konsola Windows domyślnie nie wyświetla poprawnie polskich znaków w UTF-8
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "Budżet domowy z raportami, wersja " << budzet::wersjaProgramu() << '\n';
    std::cout << "Interfejs graficzny zostanie dodany w kolejnych wersjach.\n\n";
    std::cout << "Naciśnij Enter, aby zakończyć...";
    std::cin.get();
    return 0;
}
