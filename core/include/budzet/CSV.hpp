// Wygenerowane z pomocą: Claude – dzielenie wierszy pliku CSV na pola
#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace budzet::csv {

    /// Dzieli jeden wiersz pliku CSV na pola rozdzielone znakiem `separator`.
    ///
    /// Pole może być ujęte w cudzysłowy, np. "Zakupy; prezenty" – wtedy separator
    /// wewnątrz nie dzieli pola, a podwójny cudzysłów "" oznacza jeden znak ".
    /// Zwraca std::nullopt, gdy wiersz jest niepoprawny (niezamknięty cudzysłów
    /// albo tekst między zamykającym cudzysłowem a separatorem).
    std::optional<std::vector<std::string>> podzielWiersz(std::string_view wiersz, char separator);

} // namespace budzet::csv
