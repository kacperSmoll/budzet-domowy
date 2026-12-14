#pragma once

#include <cstddef>
#include <string>
#include <string_view>

namespace budzet::tekst {

    /// Zwraca tekst bez białych znaków (spacji, tabulatorów, końców linii) na początku i na końcu.
    std::string przytnij(std::string_view tekst);

    /// Liczba znaków w tekście zapisanym w UTF-8.
    /// Polskie litery (np. "ż") zajmują 2 bajty, ale liczą się jako jeden znak.
    std::size_t liczbaZnakow(std::string_view tekst);

} // namespace budzet::tekst
