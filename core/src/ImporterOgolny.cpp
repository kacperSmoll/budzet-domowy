// Wygenerowane z pomocą: Claude – importer wyciągu w formacie ogólnym
#include "budzet/ImporterOgolny.hpp"

#include <string>

#include "budzet/CSV.hpp"
#include "budzet/Daty.hpp"
#include "budzet/Tekst.hpp"
#include "budzet/Wyjatki.hpp"

namespace budzet {

namespace {

constexpr char separator = ';';
constexpr std::size_t liczbaKolumn = 3;

/// Znacznik kolejności bajtów (BOM), który niektóre programy (np. Notatnik)
/// dopisują na początku plików UTF-8.
constexpr std::string_view znacznikBOM = "\xEF\xBB\xBF";

/// Usuwa znak '\r' z końca wiersza (pliki z Windows mają końce linii "\r\n").
void usunPowrotKaretki(std::string& wiersz) {
    if (!wiersz.empty() && wiersz.back() == '\r') {
        wiersz.pop_back();
    }
}

std::vector<std::string> podzielLubZglos(const std::string& wiersz, std::size_t numer) {
    auto pola = csv::podzielWiersz(wiersz, separator);
    if (!pola) {
        throw BladImportu(numer, "Niepoprawne użycie cudzysłowów");
    }
    for (std::string& pole : *pola) {
        pole = tekst::przytnij(pole);
    }
    return *pola;
}

void sprawdzNaglowek(const std::string& wiersz, std::size_t numer) {
    const std::vector<std::string> pola = podzielLubZglos(wiersz, numer);
    if (pola != std::vector<std::string>{"data", "kwota", "opis"}) {
        throw BladImportu(numer, "Nieprawidłowy nagłówek, oczekiwano: data;kwota;opis");
    }
}

PozycjaWyciagu odczytajPozycje(const std::string& wiersz, std::size_t numer) {
    const std::vector<std::string> pola = podzielLubZglos(wiersz, numer);
    if (pola.size() != liczbaKolumn) {
        throw BladImportu(numer, "Oczekiwano " + std::to_string(liczbaKolumn) + " kolumn, jest "
                                     + std::to_string(pola.size()));
    }

    const auto data = daty::zTekstu(pola[0]);
    if (!data) {
        throw BladImportu(numer, "Nieprawidłowa data \"" + pola[0] + "\", oczekiwano RRRR-MM-DD");
    }

    try {
        return PozycjaWyciagu{numer, *data, Kwota::zTekstu(pola[1]), pola[2]};
    } catch (const NieprawidlowaKwota& e) {
        throw BladImportu(numer, e.what());
    }
}

} // namespace

std::string ImporterOgolny::nazwa() const {
    return "Format ogólny (data;kwota;opis)";
}

std::vector<PozycjaWyciagu> ImporterOgolny::importuj(std::istream& dane) const {
    std::vector<PozycjaWyciagu> pozycje;
    bool naglowekWczytany = false;
    std::size_t numer = 0;
    std::string wiersz;

    while (std::getline(dane, wiersz)) {
        ++numer;
        usunPowrotKaretki(wiersz);
        if (numer == 1 && wiersz.starts_with(znacznikBOM)) {
            wiersz.erase(0, znacznikBOM.size());
        }
        if (tekst::przytnij(wiersz).empty()) {
            continue; // puste wiersze (np. na końcu pliku) pomijamy
        }

        if (!naglowekWczytany) {
            sprawdzNaglowek(wiersz, numer);
            naglowekWczytany = true;
        } else {
            pozycje.push_back(odczytajPozycje(wiersz, numer));
        }
    }

    if (!naglowekWczytany) {
        throw BladImportu(1, "Plik jest pusty");
    }
    return pozycje;
}

} // namespace budzet
