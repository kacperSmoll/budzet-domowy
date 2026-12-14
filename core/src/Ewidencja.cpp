#include "budzet/Ewidencja.hpp"

#include <algorithm>
#include <iterator>
#include <string>

#include "budzet/Wyjatki.hpp"

namespace budzet {

// --- Kategorie ---

void Ewidencja::dodajKategorie(const Kategoria& kategoria) {
    if (maKategorie(kategoria.nazwa())) {
        throw BladEwidencji("Kategoria \"" + kategoria.nazwa() + "\" już istnieje");
    }
    kategorie_.push_back(kategoria);
}

void Ewidencja::usunKategorie(std::string_view nazwa) {
    const auto it = std::ranges::find_if(kategorie_, [nazwa](const Kategoria& k) {
        return k.nazwa() == nazwa;
    });
    if (it == kategorie_.end()) {
        throw BladEwidencji("Nie ma kategorii \"" + std::string(nazwa) + "\"");
    }
    const bool uzywana = std::ranges::any_of(wpisy_, [nazwa](const WpisEwidencji& w) {
        return w.transakcja.kategoria().nazwa() == nazwa;
    });
    if (uzywana) {
        throw BladEwidencji("Kategorii \"" + std::string(nazwa)
                            + "\" nie można usunąć, bo należą do niej transakcje");
    }
    kategorie_.erase(it);
}

bool Ewidencja::maKategorie(std::string_view nazwa) const {
    return std::ranges::any_of(kategorie_, [nazwa](const Kategoria& k) {
        return k.nazwa() == nazwa;
    });
}

// --- Transakcje ---

IdTransakcji Ewidencja::dodajTransakcje(const Transakcja& transakcja) {
    sprawdzKategorie(transakcja);
    const IdTransakcji id = nastepneId_++;
    wpisy_.push_back({id, transakcja});
    return id;
}

void Ewidencja::usunTransakcje(IdTransakcji id) {
    wpisy_.erase(znajdzWpis(id));
}

void Ewidencja::zastapTransakcje(IdTransakcji id, const Transakcja& nowa) {
    const auto it = znajdzWpis(id);
    sprawdzKategorie(nowa);
    it->transakcja = nowa;
}

std::vector<WpisEwidencji> Ewidencja::wpisyZMiesiaca(std::chrono::year_month miesiac) const {
    std::vector<WpisEwidencji> wynik;
    std::ranges::copy_if(wpisy_, std::back_inserter(wynik), [miesiac](const WpisEwidencji& w) {
        const auto data = w.transakcja.data();
        return data.year() == miesiac.year() && data.month() == miesiac.month();
    });
    return wynik;
}

std::vector<WpisEwidencji> Ewidencja::wpisyZKategorii(std::string_view nazwa) const {
    std::vector<WpisEwidencji> wynik;
    std::ranges::copy_if(wpisy_, std::back_inserter(wynik), [nazwa](const WpisEwidencji& w) {
        return w.transakcja.kategoria().nazwa() == nazwa;
    });
    return wynik;
}

// --- Metody pomocnicze ---

void Ewidencja::sprawdzKategorie(const Transakcja& transakcja) const {
    // Kategoria musi istnieć w ewidencji z tą samą nazwą i tym samym rodzajem.
    const bool istnieje = std::ranges::find(kategorie_, transakcja.kategoria()) != kategorie_.end();
    if (!istnieje) {
        throw BladEwidencji("Kategorii \"" + transakcja.kategoria().nazwa()
                            + "\" nie ma w ewidencji");
    }
}

std::vector<WpisEwidencji>::iterator Ewidencja::znajdzWpis(IdTransakcji id) {
    const auto it = std::ranges::find_if(wpisy_, [id](const WpisEwidencji& w) {
        return w.id == id;
    });
    if (it == wpisy_.end()) {
        throw BladEwidencji("Nie ma transakcji o identyfikatorze " + std::to_string(id));
    }
    return it;
}

} // namespace budzet