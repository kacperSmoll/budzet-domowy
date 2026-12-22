// Wygenerowane z pomocą: Claude – klasa Transakcja
#pragma once

#include <chrono>
#include <cstddef>
#include <string>
#include <string_view>

#include "budzet/Kategoria.hpp"
#include "budzet/Kwota.hpp"

namespace budzet {

    /// Pojedyncza operacja finansowa: przychód albo wydatek z określonego dnia.
    ///
    /// Kwota jest zawsze dodatnia, a o tym, czy to przychód, czy wydatek, decyduje
    /// kategoria. Obiekt jest niezmienny: poprawność danych sprawdza konstruktor,
    /// a zmiana transakcji polega na utworzeniu nowej.
    class Transakcja {
    public:
        /// Maksymalna długość opisu (w znakach).
        static constexpr std::size_t maksDlugoscOpisu = 200;

        /// @throws NieprawidlowaTransakcja gdy data nie istnieje (np. 30 lutego),
        ///         kwota nie jest dodatnia albo opis jest za długi.
        Transakcja(std::chrono::year_month_day data, Kwota kwota, Kategoria kategoria,
                   std::string_view opis = "");

        /// Tworzy transakcję z tekstu wpisanego przez użytkownika, np. w formularzu.
        /// Data w formacie "RRRR-MM-DD", kwota jak w Kwota::zTekstu (np. "45,99").
        /// @throws NieprawidlowaTransakcja gdy data ma zły format lub nie istnieje,
        ///         NieprawidlowaKwota gdy kwota ma zły format; pozostałe reguły
        ///         sprawdza konstruktor (np. kwota musi być dodatnia).
        static Transakcja zTekstu(std::string_view data, std::string_view kwota, Kategoria kategoria,
                                  std::string_view opis = "");

        std::chrono::year_month_day data() const noexcept { return data_; }
        Kwota kwota() const noexcept { return kwota_; }
        const Kategoria& kategoria() const noexcept { return kategoria_; }
        const std::string& opis() const noexcept { return opis_; }

        RodzajOperacji rodzaj() const noexcept { return kategoria_.rodzaj(); }

        /// Kwota z punktu widzenia salda: dodatnia dla przychodu, ujemna dla wydatku.
        Kwota wplywNaSaldo() const noexcept;

        bool operator==(const Transakcja&) const = default;

    private:
        std::chrono::year_month_day data_;
        Kwota kwota_;
        Kategoria kategoria_; // kompozycja: transakcja zawiera swoją kategorię
        std::string opis_;
    };

} // namespace budzet
