// Wygenerowane z pomocą: Claude – przykładowe dane do pokazania interfejsu
#include "DanePrzykladowe.hpp"

#include <chrono>
#include <string_view>

using namespace std::chrono;
using budzet::Ewidencja;
using budzet::Kategoria;
using budzet::Kwota;
using budzet::RodzajOperacji;
using budzet::Transakcja;

namespace {

void dodaj(Ewidencja& ewidencja, year_month_day data, std::string_view kwota,
           const Kategoria& kategoria, std::string_view opis) {
    ewidencja.dodajTransakcje(Transakcja(data, Kwota::zTekstu(kwota), kategoria, opis));
}

} // namespace

Ewidencja utworzDanePrzykladowe() {
    const Kategoria wynagrodzenie("Wynagrodzenie", RodzajOperacji::Przychod);
    const Kategoria jedzenie("Jedzenie", RodzajOperacji::Wydatek);
    const Kategoria transport("Transport", RodzajOperacji::Wydatek);
    const Kategoria rachunki("Rachunki", RodzajOperacji::Wydatek);
    const Kategoria rozrywka("Rozrywka", RodzajOperacji::Wydatek);

    Ewidencja ewidencja;
    for (const Kategoria& kategoria : {wynagrodzenie, jedzenie, transport, rachunki, rozrywka}) {
        ewidencja.dodajKategorie(kategoria);
    }

    dodaj(ewidencja, 2026y / November / 3, "182,45", jedzenie, "Biedronka");
    dodaj(ewidencja, 2026y / November / 7, "99,00", transport, "Bilet miesięczny");
    dodaj(ewidencja, 2026y / November / 10, "5 200,00", wynagrodzenie, "Pensja");
    dodaj(ewidencja, 2026y / November / 12, "320,00", rachunki, "Prąd");
    dodaj(ewidencja, 2026y / November / 20, "45,00", rozrywka, "Kino");
    dodaj(ewidencja, 2026y / November / 25, "96,30", jedzenie, "Lidl");

    dodaj(ewidencja, 2026y / December / 2, "210,90", jedzenie, "Biedronka");
    dodaj(ewidencja, 2026y / December / 5, "99,00", transport, "Bilet miesięczny");
    dodaj(ewidencja, 2026y / December / 10, "5 200,00", wynagrodzenie, "Pensja");
    dodaj(ewidencja, 2026y / December / 12, "315,50", rachunki, "Prąd");
    dodaj(ewidencja, 2026y / December / 15, "129,99", rozrywka, "Koncert");
    dodaj(ewidencja, 2026y / December / 18, "340,15", jedzenie, "Zakupy świąteczne");
    dodaj(ewidencja, 2026y / December / 22, "59,99", rachunki, "Internet");

    dodaj(ewidencja, 2027y / January / 5, "120,40", jedzenie, "Biedronka");
    dodaj(ewidencja, 2027y / January / 7, "99,00", transport, "Bilet miesięczny");
    dodaj(ewidencja, 2027y / January / 10, "5 300,00", wynagrodzenie, "Pensja");
    dodaj(ewidencja, 2027y / January / 14, "330,00", rachunki, "Prąd");

    return ewidencja;
}