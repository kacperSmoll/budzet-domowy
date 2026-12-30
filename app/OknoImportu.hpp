// Wygenerowane z pomocą: Claude – okno importu wyciągu bankowego
#pragma once

#include <array>
#include <chrono>
#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "budzet/Ewidencja.hpp"
#include "budzet/ImporterWyciagu.hpp"

/// Wynik udanego importu, potrzebny ekranowi głównemu.
struct WynikImportu {
    std::size_t liczbaTransakcji;
    std::chrono::year_month miesiac; ///< miesiąc pierwszej zaimportowanej transakcji
};

/// Okienko (popup) importu wyciągu: wybór pliku i formatu, podgląd odczytanych
/// pozycji, wybór kategorii dla wpływów i wydatków oraz dodanie transakcji do ewidencji.
///
/// Odczyt pliku i zamianę pozycji na transakcje wykonują klasy z biblioteki core;
/// okienko tylko zbiera wybory użytkownika i wyświetla wyniki oraz błędy.
class OknoImportu {
public:
    OknoImportu();

    /// Przygotowuje okienko do nowego importu i otwiera je w najbliższej klatce.
    void otworz(const budzet::Ewidencja& ewidencja);

    /// Rysuje okienko, jeśli jest otwarte. Zwraca wynik, gdy w tej klatce
    /// zaimportowano transakcje (trzeba wtedy zapisać dane do pliku).
    std::optional<WynikImportu> rysuj(budzet::Ewidencja& ewidencja);

private:
    void wczytajPlik();
    std::optional<WynikImportu> importuj(budzet::Ewidencja& ewidencja);
    void rysujPodglad() const;

    // Dostępne formaty wyciągów. Przechowujemy je przez wskaźnik na interfejs,
    // więc nowy bank to tylko kolejny element tej listy.
    std::vector<std::unique_ptr<budzet::ImporterWyciagu>> importery_;
    int indeksImportera_ = 0;

    bool doOtwarcia_ = false;
    std::array<char, 1024> sciezka_{}; // ścieżka pliku w UTF-8
    std::vector<budzet::PozycjaWyciagu> pozycje_;
    bool wczytano_ = false;
    std::string blad_;

    // Indeksy wybranych kategorii w ewidencja.kategorie() (-1 = brak odpowiedniej kategorii).
    int indeksKategoriiPrzychodow_ = -1;
    int indeksKategoriiWydatkow_ = -1;
};