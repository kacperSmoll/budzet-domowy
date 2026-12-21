#pragma once

#include <chrono>
#include <string>
#include <string_view>

namespace budzet::daty {

    /// Data w formacie ISO 8601, np. "2026-12-05".
    std::string doTekstu(std::chrono::year_month_day data);

    /// Polska nazwa miesiąca w mianowniku, np. "grudzień".
    /// Dla niepoprawnego miesiąca (spoza zakresu 1–12) zwraca pusty tekst.
    std::string_view nazwaMiesiaca(std::chrono::month miesiac);

    /// Miesiąc z rokiem, np. "grudzień 2026".
    std::string doTekstu(std::chrono::year_month miesiac);

} // namespace budzet::daty
