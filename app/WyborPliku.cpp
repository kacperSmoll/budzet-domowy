// Wygenerowane z pomocą: Claude – systemowe okno wyboru pliku
#include "WyborPliku.hpp"

#ifdef _WIN32
#include <array>

// NOMINMAX: windows.h nie definiuje wtedy makr min i max, które kolidują z std::min i std::max.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commdlg.h>
#endif

std::optional<std::filesystem::path> wybierzPlikCSV() {
#ifdef _WIN32
    std::array<wchar_t, 4096> sciezka{};

    OPENFILENAMEW ustawienia{};
    ustawienia.lStructSize = sizeof(ustawienia);
    // Filtr: pary "opis\0wzorzec\0", zakończone dodatkowym znakiem \0.
    ustawienia.lpstrFilter = L"Pliki CSV (*.csv)\0*.csv\0Wszystkie pliki (*.*)\0*.*\0";
    ustawienia.lpstrFile = sciezka.data();
    ustawienia.nMaxFile = static_cast<DWORD>(sciezka.size());
    ustawienia.lpstrTitle = L"Wybierz plik z wyciągiem";
    // OFN_NOCHANGEDIR: okno nie zmienia bieżącego katalogu programu.
    ustawienia.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;

    if (GetOpenFileNameW(&ustawienia)) {
        return std::filesystem::path(sciezka.data());
    }
#endif
    return std::nullopt;
}
