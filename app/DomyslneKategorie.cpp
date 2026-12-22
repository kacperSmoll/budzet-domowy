// Wygenerowane z pomocą: Claude – kategorie dodawane przy pierwszym uruchomieniu
#include "DomyslneKategorie.hpp"

using budzet::Kategoria;
using budzet::RodzajOperacji;

void dodajDomyslneKategorie(budzet::Ewidencja& ewidencja) {
    const Kategoria kategorie[] = {
        Kategoria("Wynagrodzenie", RodzajOperacji::Przychod),
        Kategoria("Inne przychody", RodzajOperacji::Przychod),
        Kategoria("Jedzenie", RodzajOperacji::Wydatek),
        Kategoria("Mieszkanie i rachunki", RodzajOperacji::Wydatek),
        Kategoria("Transport", RodzajOperacji::Wydatek),
        Kategoria("Zdrowie", RodzajOperacji::Wydatek),
        Kategoria("Rozrywka", RodzajOperacji::Wydatek),
        Kategoria("Inne wydatki", RodzajOperacji::Wydatek),
    };
    for (const Kategoria& kategoria : kategorie) {
        ewidencja.dodajKategorie(kategoria);
    }
}