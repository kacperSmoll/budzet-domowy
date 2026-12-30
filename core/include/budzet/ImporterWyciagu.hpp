// Wygenerowane z pomocą: Claude – interfejs importu wyciągów bankowych
#pragma once

#include <chrono>
#include <cstddef>
#include <istream>
#include <string>
#include <vector>

#include "budzet/Kategoria.hpp"
#include "budzet/Kwota.hpp"
#include "budzet/Transakcja.hpp"

namespace budzet {

    /// Jedna operacja odczytana z wyciągu bankowego, jeszcze bez kategorii.
    struct PozycjaWyciagu {
        std::size_t numerWiersza;           ///< numer wiersza w pliku (od 1), do komunikatów o błędach
        std::chrono::year_month_day data;
        Kwota kwota;                        ///< dodatnia dla wpływu, ujemna dla wydatku
        std::string opis;
    };

    /// Interfejs importera wyciągu bankowego.
    ///
    /// Każdy bank zapisuje wyciąg w innym formacie CSV (kolejność kolumn, separator,
    /// format daty i kwoty), więc każdy format ma własną klasę pochodną. Reszta programu
    /// korzysta tylko z tego interfejsu.
    class ImporterWyciagu {
    public:
        virtual ~ImporterWyciagu() = default;

        /// Nazwa formatu wyświetlana użytkownikowi, np. "Format ogólny (data;kwota;opis)".
        virtual std::string nazwa() const = 0;

        /// Odczytuje wszystkie pozycje z wyciągu.
        /// @throws BladImportu z numerem wiersza, gdy plik ma niepoprawny format.
        virtual std::vector<PozycjaWyciagu> importuj(std::istream& dane) const = 0;
    };

    /// Zamienia pozycje wyciągu na transakcje: wpływy trafiają do `kategoriaPrzychodow`,
    /// wydatki do `kategoriaWydatkow` (z kwotą zamienioną na dodatnią). Pozycje z kwotą
    /// zerową są pomijane.
    /// @throws NieprawidlowaKategoria gdy podane kategorie mają zły rodzaj,
    ///         BladImportu gdy pozycja narusza reguły transakcji (np. za długi opis);
    ///         komunikat zawiera wtedy numer wiersza pliku.
    std::vector<Transakcja> pozycjeNaTransakcje(const std::vector<PozycjaWyciagu>& pozycje,
                                                const Kategoria& kategoriaPrzychodow,
                                                const Kategoria& kategoriaWydatkow);

} // namespace budzet
