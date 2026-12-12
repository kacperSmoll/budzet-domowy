// Wygenerowane z pomocą: Claude – klasa Kwota
#pragma once

#include <compare>
#include <cstdint>
#include <string>
#include <string_view>

namespace budzet {

    /// Kwota pieniędzy w złotych, przechowywana jako całkowita liczba groszy.
    ///
    /// Nie używamy typu double, bo liczby zmiennoprzecinkowe nie zapisują dokładnie
    /// wartości takich jak 0,10 (0.1 + 0.2 != 0.3). Przy sumowaniu wielu transakcji
    /// pojawiałyby się błędy zaokrągleń. Kwota może być ujemna (np. saldo miesiąca).
    class Kwota {
    public:
        /// Kwota zerowa.
        Kwota() = default;

        /// Tworzy kwotę z liczby groszy, np. zGroszy(1250) to 12,50 zł.
        static Kwota zGroszy(std::int64_t grosze) noexcept;

        /// Tworzy kwotę z tekstu w polskim formacie, np. "1 234,56", "12.5", "-3,20".
        /// Spacje oddzielają tysiące, separatorem dziesiętnym jest przecinek lub kropka,
        /// a część groszowa ma co najwyżej 2 cyfry.
        /// @throws NieprawidlowaKwota gdy tekst nie jest poprawną kwotą.
        static Kwota zTekstu(std::string_view tekst);

        /// Liczba groszy (wartość, którą przechowuje obiekt).
        std::int64_t grosze() const noexcept { return grosze_; }

        /// Tekst w polskim formacie, np. "1 234,56" albo "-3,20" (bez symbolu waluty).
        std::string doTekstu() const;

        bool jestZerowa() const noexcept { return grosze_ == 0; }
        bool jestDodatnia() const noexcept { return grosze_ > 0; }
        bool jestUjemna() const noexcept { return grosze_ < 0; }

        Kwota operator+(Kwota inna) const noexcept { return Kwota(grosze_ + inna.grosze_); }
        Kwota operator-(Kwota inna) const noexcept { return Kwota(grosze_ - inna.grosze_); }
        Kwota& operator+=(Kwota inna) noexcept;
        Kwota& operator-=(Kwota inna) noexcept;

        /// Porównania (==, !=, <, <=, >, >=) generowane przez kompilator (C++20).
        auto operator<=>(const Kwota&) const = default;

    private:
        explicit Kwota(std::int64_t grosze) noexcept : grosze_(grosze) {}

        std::int64_t grosze_ = 0;
    };

} // namespace budzet