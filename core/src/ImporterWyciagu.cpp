// Wygenerowane z pomocą: Claude – zamiana pozycji wyciągu na transakcje
#include "budzet/ImporterWyciagu.hpp"

#include "budzet/Wyjatki.hpp"

namespace budzet {

    std::vector<Transakcja> pozycjeNaTransakcje(const std::vector<PozycjaWyciagu>& pozycje,
                                                const Kategoria& kategoriaPrzychodow,
                                                const Kategoria& kategoriaWydatkow) {
        if (kategoriaPrzychodow.rodzaj() != RodzajOperacji::Przychod) {
            throw NieprawidlowaKategoria("Kategoria \"" + kategoriaPrzychodow.nazwa()
                                         + "\" nie jest kategorią przychodów");
        }
        if (kategoriaWydatkow.rodzaj() != RodzajOperacji::Wydatek) {
            throw NieprawidlowaKategoria("Kategoria \"" + kategoriaWydatkow.nazwa()
                                         + "\" nie jest kategorią wydatków");
        }

        std::vector<Transakcja> transakcje;
        transakcje.reserve(pozycje.size());
        for (const PozycjaWyciagu& pozycja : pozycje) {
            if (pozycja.kwota.jestZerowa()) {
                continue; // np. blokada środków bez faktycznego przepływu pieniędzy
            }
            try {
                if (pozycja.kwota.jestDodatnia()) {
                    transakcje.emplace_back(pozycja.data, pozycja.kwota, kategoriaPrzychodow,
                                            pozycja.opis);
                } else {
                    transakcje.emplace_back(pozycja.data, Kwota() - pozycja.kwota, kategoriaWydatkow,
                                            pozycja.opis);
                }
            } catch (const NieprawidlowaTransakcja& e) {
                throw BladImportu(pozycja.numerWiersza, e.what());
            }
        }
        return transakcje;
    }

} // namespace budzet