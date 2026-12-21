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

} // namespace budzet::daty