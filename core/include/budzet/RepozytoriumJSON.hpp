// Wygenerowane z pomocą: Claude – zapis i odczyt danych w pliku JSON
#pragma once

#include <filesystem>

#include "budzet/RepozytoriumDanych.hpp"

namespace budzet {

    /// Przechowuje ewidencję w pliku JSON.
    ///
    /// Format pliku:
    /// {
    ///   "wersjaFormatu": 1,
    ///   "kategorie":  [ { "nazwa": "Jedzenie", "rodzaj": "wydatek" }, ... ],
    ///   "transakcje": [ { "data": "2026-12-05", "kwotaGrosze": 4599,
    ///                     "kategoria": "Jedzenie", "opis": "Biedronka" }, ... ]
    /// }
    class RepozytoriumJSON : public RepozytoriumDanych {
    public:
        explicit RepozytoriumJSON(std::filesystem::path sciezka);

        /// Gdy plik nie istnieje (pierwsze uruchomienie), zwraca pustą ewidencję.
        /// @throws BladDanych gdy plik jest uszkodzony albo zawiera niepoprawne dane.
        Ewidencja wczytaj() override;

        /// Zapisuje najpierw do pliku tymczasowego, a potem podmienia nim właściwy plik,
        /// dzięki czemu przerwany zapis nie niszczy wcześniej zapisanych danych.
        /// @throws BladDanych gdy zapis się nie powiódł.
        void zapisz(const Ewidencja& ewidencja) override;

        const std::filesystem::path& sciezka() const noexcept { return sciezka_; }

    private:
        std::filesystem::path sciezka_;
    };

} // namespace budzet
