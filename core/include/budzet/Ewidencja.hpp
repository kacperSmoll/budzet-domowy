#pragma once

#include <chrono>
#include <cstdint>
#include <string_view>
#include <vector>

#include "budzet/Kategoria.hpp"
#include "budzet/Transakcja.hpp"

namespace budzet {

/// Identyfikator transakcji w ewidencji. Nie zmienia się po usunięciu innych
/// transakcji i nie jest używany ponownie.
using IdTransakcji = std::uint64_t;

/// Transakcja wraz z jej identyfikatorem w ewidencji.
struct WpisEwidencji {
    IdTransakcji id;
    Transakcja transakcja;
};

/// Zbiór kategorii i transakcji użytkownika.
///
/// Pilnuje spójności danych: nazwy kategorii są unikalne, każda transakcja
/// należy do kategorii z ewidencji, a kategorii używanej przez transakcje
/// nie można usunąć. Wpisy są przechowywane w kolejności dodania.
class Ewidencja {
public:
    // --- Kategorie ---

    /// @throws BladEwidencji gdy kategoria o tej nazwie już istnieje.
    void dodajKategorie(const Kategoria& kategoria);

    /// @throws BladEwidencji gdy kategoria nie istnieje albo należą do niej transakcje.
    void usunKategorie(std::string_view nazwa);

    bool maKategorie(std::string_view nazwa) const;
    const std::vector<Kategoria>& kategorie() const noexcept { return kategorie_; }

    // --- Transakcje ---

    /// Dodaje transakcję i zwraca nadany jej identyfikator.
    /// @throws BladEwidencji gdy kategorii transakcji nie ma w ewidencji.
    IdTransakcji dodajTransakcje(const Transakcja& transakcja);

    /// @throws BladEwidencji gdy nie ma transakcji o podanym identyfikatorze.
    void usunTransakcje(IdTransakcji id);

    /// Zastępuje transakcję nową wersją (edycja), zachowując jej identyfikator.
    /// @throws BladEwidencji gdy nie ma transakcji o podanym identyfikatorze
    ///         albo kategorii nowej transakcji nie ma w ewidencji.
    void zastapTransakcje(IdTransakcji id, const Transakcja& nowa);

    const std::vector<WpisEwidencji>& wpisy() const noexcept { return wpisy_; }

    /// Wpisy z podanego miesiąca, np. std::chrono::year_month{2026y, December}.
    std::vector<WpisEwidencji> wpisyZMiesiaca(std::chrono::year_month miesiac) const;

    /// Wpisy należące do kategorii o podanej nazwie.
    std::vector<WpisEwidencji> wpisyZKategorii(std::string_view nazwa) const;

private:
    void sprawdzKategorie(const Transakcja& transakcja) const;
    std::vector<WpisEwidencji>::iterator znajdzWpis(IdTransakcji id);

    std::vector<Kategoria> kategorie_;
    std::vector<WpisEwidencji> wpisy_;
    IdTransakcji nastepneId_ = 1;
};

} // namespace budzet
