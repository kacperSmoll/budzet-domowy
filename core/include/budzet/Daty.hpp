// Wygenerowane z pomocą: Claude – funkcje pomocnicze do dat
#pragma once

#include <chrono>
#include <optional>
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

    /// Odczytuje datę w formacie ISO 8601 "RRRR-MM-DD", np. "2026-12-05".
    /// Zwraca std::nullopt, gdy tekst ma inny format albo data nie istnieje (np. "2026-02-30").
    std::optional<std::chrono::year_month_day> zTekstu(std::string_view tekst);

} // namespace budzet::daty