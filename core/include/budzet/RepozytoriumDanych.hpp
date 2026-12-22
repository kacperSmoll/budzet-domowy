// Wygenerowane z pomocą: Claude – interfejs trwałego przechowywania danych
#pragma once

#include "budzet/Ewidencja.hpp"

namespace budzet {

    /// Interfejs miejsca, w którym program trwale przechowuje dane użytkownika.
    ///
    /// Reszta programu (np. GUI) korzysta tylko z tego interfejsu i nie wie, czy dane
    /// trafiają do pliku JSON, bazy danych czy innego formatu. Nowy sposób zapisu
    /// wymaga tylko nowej klasy pochodnej (zasada otwarte–zamknięte z SOLID).
    class RepozytoriumDanych {
    public:
        virtual ~RepozytoriumDanych() = default;

        /// Wczytuje zapisaną ewidencję. Gdy danych jeszcze nie ma, zwraca pustą ewidencję.
        /// @throws BladDanych gdy danych nie da się odczytać.
        virtual Ewidencja wczytaj() = 0;

        /// Zapisuje ewidencję, zastępując poprzednio zapisane dane.
        /// @throws BladDanych gdy danych nie da się zapisać.
        virtual void zapisz(const Ewidencja& ewidencja) = 0;
    };

} // namespace budzet
