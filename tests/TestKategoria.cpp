// Wygenerowane z pomocą: Claude – testy klasy Kategoria
#include <gtest/gtest.h>

#include <string>

#include "budzet/Kategoria.hpp"
#include "budzet/Wyjatki.hpp"

using budzet::Kategoria;
using budzet::NieprawidlowaKategoria;
using budzet::RodzajOperacji;

TEST(Kategoria, PrzechowujeNazweIRodzaj) {
    const Kategoria kategoria("Jedzenie", RodzajOperacji::Wydatek);
    EXPECT_EQ(kategoria.nazwa(), "Jedzenie");
    EXPECT_EQ(kategoria.rodzaj(), RodzajOperacji::Wydatek);
}

TEST(Kategoria, UsuwaSpacjeNaKoncachNazwy) {
    const Kategoria kategoria("  Wynagrodzenie  ", RodzajOperacji::Przychod);
    EXPECT_EQ(kategoria.nazwa(), "Wynagrodzenie");
}

TEST(Kategoria, PustaNazwaZglaszaWyjatek) {
    EXPECT_THROW(Kategoria("", RodzajOperacji::Wydatek), NieprawidlowaKategoria);
    EXPECT_THROW(Kategoria("    ", RodzajOperacji::Wydatek), NieprawidlowaKategoria);
}

TEST(Kategoria, NazwaOMaksymalnejDlugosciJestPoprawna) {
    const std::string nazwa(Kategoria::maksDlugoscNazwy, 'a');
    EXPECT_NO_THROW(Kategoria(nazwa, RodzajOperacji::Wydatek));
}

TEST(Kategoria, ZaDlugaNazwaZglaszaWyjatek) {
    const std::string nazwa(Kategoria::maksDlugoscNazwy + 1, 'a');
    EXPECT_THROW(Kategoria(nazwa, RodzajOperacji::Wydatek), NieprawidlowaKategoria);
}

TEST(Kategoria, DlugoscLiczonaWZnakachANieWBajtach) {
    // 30 liter "ż" to 60 bajtów, ale tylko 30 znaków, więc nazwa jest poprawna.
    std::string nazwa;
    for (std::size_t i = 0; i < Kategoria::maksDlugoscNazwy; ++i) {
        nazwa += "ż";
    }
    EXPECT_NO_THROW(Kategoria(nazwa, RodzajOperacji::Wydatek));
}

TEST(Kategoria, PorownanieUwzgledniaNazweIRodzaj) {
    const Kategoria jedzenie("Jedzenie", RodzajOperacji::Wydatek);
    EXPECT_EQ(jedzenie, Kategoria("Jedzenie", RodzajOperacji::Wydatek));
    EXPECT_NE(jedzenie, Kategoria("Jedzenie", RodzajOperacji::Przychod));
    EXPECT_NE(jedzenie, Kategoria("Transport", RodzajOperacji::Wydatek));
}
