// Wygenerowane z pomocą: Claude – dzielenie wierszy pliku CSV na pola
#include "budzet/CSV.hpp"

#include <utility>

namespace budzet::csv {

    std::optional<std::vector<std::string>> podzielWiersz(std::string_view wiersz, char separator) {
        std::vector<std::string> pola;
        std::size_t i = 0;

        while (true) {
            std::string pole;

            if (i < wiersz.size() && wiersz[i] == '"') {
                // Pole w cudzysłowach: czytamy do zamykającego cudzysłowu.
                ++i;
                bool zamkniete = false;
                while (i < wiersz.size()) {
                    if (wiersz[i] == '"') {
                        if (i + 1 < wiersz.size() && wiersz[i + 1] == '"') {
                            pole += '"'; // "" oznacza jeden cudzysłów w treści pola
                            i += 2;
                        } else {
                            zamkniete = true;
                            ++i;
                            break;
                        }
                    } else {
                        pole += wiersz[i];
                        ++i;
                    }
                }
                if (!zamkniete) {
                    return std::nullopt;
                }
                // Po zamykającym cudzysłowie może być tylko separator albo koniec wiersza.
                if (i < wiersz.size() && wiersz[i] != separator) {
                    return std::nullopt;
                }
            } else {
                // Zwykłe pole: czytamy do separatora albo końca wiersza.
                while (i < wiersz.size() && wiersz[i] != separator) {
                    pole += wiersz[i];
                    ++i;
                }
            }

            pola.push_back(std::move(pole));

            if (i >= wiersz.size()) {
                return pola;
            }
            ++i; // pomijamy separator; po nim zawsze jest kolejne pole (może być puste)
        }
    }

} // namespace budzet::csv
