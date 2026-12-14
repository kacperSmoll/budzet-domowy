// Wygenerowane z pomocą: Claude – klasa Kategoria
#pragma once

#include <cstddef>
#include <string>
#include <string_view>

namespace budzet {

    /// Rodzaj operacji finansowej: wpływ albo wydatek pieniędzy.
    enum class RodzajOperacji {
        Przychod,
        Wydatek
    };

    /// Kategoria transakcji, np. "Jedzenie" (wydatek) albo "Wynagrodzenie" (przychód).
    ///
    /// Rodzaj kategorii wyznacza rodzaj należących do niej transakcji, dzięki czemu
    /// nie da się zapisać np. przychodu w kategorii "Jedzenie".
    class Kategoria {
    public:
        /// Maksymalna długość nazwy (w znakach).
        static constexpr std::size_t maksDlugoscNazwy = 30;

        /// Tworzy kategorię. Spacje na początku i końcu nazwy są usuwane.
        /// @throws NieprawidlowaKategoria gdy nazwa jest pusta lub za długa.
        Kategoria(std::string_view nazwa, RodzajOperacji rodzaj);

        const std::string& nazwa() const noexcept { return nazwa_; }
        RodzajOperacji rodzaj() const noexcept { return rodzaj_; }

        /// Kategorie są równe, gdy mają tę samą nazwę i rodzaj.
        bool operator==(const Kategoria&) const = default;

    private:
        std::string nazwa_;
        RodzajOperacji rodzaj_;
    };

} // namespace budzet
