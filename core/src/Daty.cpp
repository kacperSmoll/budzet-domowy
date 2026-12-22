// Wygenerowane z pomocą: Claude – funkcje pomocnicze do dat
#include "budzet/Daty.hpp"

#include <array>
#include <format>

namespace budzet::daty {

namespace {

constexpr std::array<std::string_view, 12> nazwyMiesiecy = {
    "styczeń", "luty",     "marzec",   "kwiecień", "maj",      "czerwiec",
    "lipiec",  "sierpień", "wrzesień", "październik", "listopad", "grudzień",
};

bool jestCyfra(char znak) {
    return znak >= '0' && znak <= '9';
}

/// Zamienia ciąg cyfr na liczbę; wywoływana tylko dla tekstu złożonego z cyfr.
int liczba(std::string_view cyfry) {
    int wynik = 0;
    for (const char znak : cyfry) {
        wynik = wynik * 10 + (znak - '0');
    }
    return wynik;
}

} // namespace

std::string doTekstu(std::chrono::year_month_day data) {
    return std::format("{:04}-{:02}-{:02}", static_cast<int>(data.year()),
                       static_cast<unsigned>(data.month()), static_cast<unsigned>(data.day()));
}

std::string_view nazwaMiesiaca(std::chrono::month miesiac) {
    if (!miesiac.ok()) {
        return {};
    }
    return nazwyMiesiecy[static_cast<unsigned>(miesiac) - 1];
}

std::string doTekstu(std::chrono::year_month miesiac) {
    return std::string(nazwaMiesiaca(miesiac.month())) + " "
           + std::to_string(static_cast<int>(miesiac.year()));
}

std::optional<std::chrono::year_month_day> zTekstu(std::string_view tekst) {
    // Dokładnie 10 znaków: RRRR-MM-DD
    if (tekst.size() != 10 || tekst[4] != '-' || tekst[7] != '-') {
        return std::nullopt;
    }
    for (const std::size_t i : {0u, 1u, 2u, 3u, 5u, 6u, 8u, 9u}) {
        if (!jestCyfra(tekst[i])) {
            return std::nullopt;
        }
    }

    const std::chrono::year_month_day data{
        std::chrono::year{liczba(tekst.substr(0, 4))},
        std::chrono::month{static_cast<unsigned>(liczba(tekst.substr(5, 2)))},
        std::chrono::day{static_cast<unsigned>(liczba(tekst.substr(8, 2)))}};
    if (!data.ok()) {
        return std::nullopt;
    }
    return data;
}

} // namespace budzet::daty