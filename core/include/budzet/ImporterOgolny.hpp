// Wygenerowane z pomocą: Claude – importer wyciągu w formacie ogólnym
#pragma once

#include "budzet/ImporterWyciagu.hpp"

namespace budzet {

    /// Importer prostego formatu CSV w kodowaniu UTF-8, z nagłówkiem i średnikiem jako separatorem:
    ///
    ///     data;kwota;opis
    ///     2026-12-05;-45,99;Biedronka
    ///     2026-12-10;5 200,00;Wynagrodzenie
    ///
    /// Data w formacie RRRR-MM-DD, kwota jak w Kwota::zTekstu (ujemna = wydatek).
    /// Opis może być ujęty w cudzysłowy, jeśli zawiera średnik.
    class ImporterOgolny : public ImporterWyciagu {
    public:
        std::string nazwa() const override;
        std::vector<PozycjaWyciagu> importuj(std::istream& dane) const override;
    };

} // namespace budzet