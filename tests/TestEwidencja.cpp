// Wygenerowane z pomocą: Claude – testy klasy Ewidencja
#include <gtest/gtest.h>

#include <chrono>
#include <cstdint>

#include "budzet/Ewidencja.hpp"
#include "budzet/Wyjatki.hpp"

using namespace std::chrono;
using budzet::BladEwidencji;
using budzet::Ewidencja;
using budzet::Kategoria;
using budzet::Kwota;
using budzet::RodzajOperacji;
using budzet::Transakcja;

namespace {

const Kategoria jedzenie("Jedzenie", RodzajOperacji::Wydatek);
const Kategoria transport("Transport", RodzajOperacji::Wydatek);
const Kategoria pensja("Wynagrodzenie", RodzajOperacji::Przychod);

Transakcja wydatek(year_month_day data, std::int64_t grosze, const Kategoria& kategoria = jedzenie) {
    return Transakcja(data, Kwota::zGroszy(grosze), kategoria);
}

/// Ewidencja z trzema kategoriami, gotowa do dodawania transakcji.
class EwidencjaTest : public ::testing::Test {
protected:
    void SetUp() override {
        ewidencja.dodajKategorie(jedzenie);
        ewidencja.dodajKategorie(transport);
        ewidencja.dodajKategorie(pensja);
    }

    Ewidencja ewidencja;
};

} // namespace

// --- Kategorie ---

TEST(EwidencjaKategorie, NowaEwidencjaJestPusta) {
    const Ewidencja ewidencja;
    EXPECT_TRUE(ewidencja.kategorie().empty());
    EXPECT_TRUE(ewidencja.wpisy().empty());
}

TEST_F(EwidencjaTest, DodajeKategorie) {
    EXPECT_EQ(ewidencja.kategorie().size(), 3u);
    EXPECT_TRUE(ewidencja.maKategorie("Jedzenie"));
    EXPECT_FALSE(ewidencja.maKategorie("Kino"));
}

TEST_F(EwidencjaTest, KategoriaOIstniejacejNazwieZglaszaWyjatek) {
    EXPECT_THROW(ewidencja.dodajKategorie(Kategoria("Jedzenie", RodzajOperacji::Przychod)),
                 BladEwidencji);
}

TEST_F(EwidencjaTest, UsuwaNieuzywanaKategorie) {
    ewidencja.usunKategorie("Transport");
    EXPECT_FALSE(ewidencja.maKategorie("Transport"));
    EXPECT_EQ(ewidencja.kategorie().size(), 2u);
}

TEST_F(EwidencjaTest, UsuniecieNieistniejacejKategoriiZglaszaWyjatek) {
    EXPECT_THROW(ewidencja.usunKategorie("Kino"), BladEwidencji);
}

TEST_F(EwidencjaTest, UsuniecieUzywanejKategoriiZglaszaWyjatek) {
    ewidencja.dodajTransakcje(wydatek(2026y / December / 1, 100));
    EXPECT_THROW(ewidencja.usunKategorie("Jedzenie"), BladEwidencji);
    EXPECT_TRUE(ewidencja.maKategorie("Jedzenie"));
}

// --- Dodawanie transakcji ---

TEST_F(EwidencjaTest, DodajeTransakcjeINadajeKolejneIdentyfikatory) {
    const auto id1 = ewidencja.dodajTransakcje(wydatek(2026y / December / 1, 100));
    const auto id2 = ewidencja.dodajTransakcje(wydatek(2026y / December / 2, 200));
    EXPECT_NE(id1, id2);
    ASSERT_EQ(ewidencja.wpisy().size(), 2u);
    EXPECT_EQ(ewidencja.wpisy()[0].id, id1);
    EXPECT_EQ(ewidencja.wpisy()[1].transakcja.kwota(), Kwota::zGroszy(200));
}

TEST_F(EwidencjaTest, TransakcjaZNieznanaKategoriaZglaszaWyjatek) {
    const Kategoria kino("Kino", RodzajOperacji::Wydatek);
    EXPECT_THROW(ewidencja.dodajTransakcje(wydatek(2026y / December / 1, 100, kino)), BladEwidencji);
    EXPECT_TRUE(ewidencja.wpisy().empty());
}

TEST_F(EwidencjaTest, KategoriaOTejSamejNazwieAleInnymRodzajuZglaszaWyjatek) {
    const Kategoria jedzenieJakoPrzychod("Jedzenie", RodzajOperacji::Przychod);
    EXPECT_THROW(ewidencja.dodajTransakcje(wydatek(2026y / December / 1, 100, jedzenieJakoPrzychod)),
                 BladEwidencji);
}

// --- Usuwanie i edycja transakcji ---

TEST_F(EwidencjaTest, UsuwaTransakcjePoIdentyfikatorze) {
    const auto id1 = ewidencja.dodajTransakcje(wydatek(2026y / December / 1, 100));
    const auto id2 = ewidencja.dodajTransakcje(wydatek(2026y / December / 2, 200));
    ewidencja.usunTransakcje(id1);
    ASSERT_EQ(ewidencja.wpisy().size(), 1u);
    EXPECT_EQ(ewidencja.wpisy()[0].id, id2);
}

TEST_F(EwidencjaTest, UsuniecieNieistniejacejTransakcjiZglaszaWyjatek) {
    EXPECT_THROW(ewidencja.usunTransakcje(42), BladEwidencji);
}

TEST_F(EwidencjaTest, IdentyfikatoryNieSaUzywanePonownie) {
    const auto id1 = ewidencja.dodajTransakcje(wydatek(2026y / December / 1, 100));
    ewidencja.usunTransakcje(id1);
    const auto id2 = ewidencja.dodajTransakcje(wydatek(2026y / December / 1, 100));
    EXPECT_NE(id1, id2);
}

TEST_F(EwidencjaTest, ZastepujeTransakcjeZachowujacIdentyfikator) {
    const auto id = ewidencja.dodajTransakcje(wydatek(2026y / December / 1, 100));
    ewidencja.zastapTransakcje(id, wydatek(2026y / December / 5, 999, transport));
    ASSERT_EQ(ewidencja.wpisy().size(), 1u);
    EXPECT_EQ(ewidencja.wpisy()[0].id, id);
    EXPECT_EQ(ewidencja.wpisy()[0].transakcja.kwota(), Kwota::zGroszy(999));
    EXPECT_EQ(ewidencja.wpisy()[0].transakcja.kategoria(), transport);
}

TEST_F(EwidencjaTest, ZastapienieNieistniejacejTransakcjiZglaszaWyjatek) {
    EXPECT_THROW(ewidencja.zastapTransakcje(42, wydatek(2026y / December / 1, 100)), BladEwidencji);
}

TEST_F(EwidencjaTest, ZastapienieTransakcjaZNieznanaKategoriaZglaszaWyjatekINieZmieniaDanych) {
    const auto id = ewidencja.dodajTransakcje(wydatek(2026y / December / 1, 100));
    const Kategoria kino("Kino", RodzajOperacji::Wydatek);
    EXPECT_THROW(ewidencja.zastapTransakcje(id, wydatek(2026y / December / 1, 500, kino)),
                 BladEwidencji);
    EXPECT_EQ(ewidencja.wpisy()[0].transakcja.kwota(), Kwota::zGroszy(100));
}

// --- Filtrowanie ---

TEST_F(EwidencjaTest, WpisyZMiesiacaPomijajaSasiednieMiesiace) {
    ewidencja.dodajTransakcje(wydatek(2026y / November / 30, 1));  // ostatni dzień poprzedniego
    ewidencja.dodajTransakcje(wydatek(2026y / December / 1, 2));   // pierwszy dzień miesiąca
    ewidencja.dodajTransakcje(wydatek(2026y / December / 31, 3));  // ostatni dzień miesiąca
    ewidencja.dodajTransakcje(wydatek(2027y / January / 1, 4));    // pierwszy dzień następnego

    const auto grudzien = ewidencja.wpisyZMiesiaca(2026y / December);
    ASSERT_EQ(grudzien.size(), 2u);
    EXPECT_EQ(grudzien[0].transakcja.kwota(), Kwota::zGroszy(2));
    EXPECT_EQ(grudzien[1].transakcja.kwota(), Kwota::zGroszy(3));
}

TEST_F(EwidencjaTest, WpisyZMiesiacaRozrozniajaLata) {
    ewidencja.dodajTransakcje(wydatek(2025y / December / 10, 1));
    ewidencja.dodajTransakcje(wydatek(2026y / December / 10, 2));
    const auto grudzien2026 = ewidencja.wpisyZMiesiaca(2026y / December);
    ASSERT_EQ(grudzien2026.size(), 1u);
    EXPECT_EQ(grudzien2026[0].transakcja.kwota(), Kwota::zGroszy(2));
}

TEST_F(EwidencjaTest, WpisyZMiesiacaBezTransakcjiSaPuste) {
    ewidencja.dodajTransakcje(wydatek(2026y / December / 10, 1));
    EXPECT_TRUE(ewidencja.wpisyZMiesiaca(2026y / March).empty());
}

TEST_F(EwidencjaTest, WpisyZKategorii) {
    ewidencja.dodajTransakcje(wydatek(2026y / December / 1, 100, jedzenie));
    ewidencja.dodajTransakcje(wydatek(2026y / December / 2, 200, transport));
    ewidencja.dodajTransakcje(wydatek(2026y / December / 3, 300, jedzenie));

    const auto wynik = ewidencja.wpisyZKategorii("Jedzenie");
    ASSERT_EQ(wynik.size(), 2u);
    EXPECT_EQ(wynik[0].transakcja.kwota(), Kwota::zGroszy(100));
    EXPECT_EQ(wynik[1].transakcja.kwota(), Kwota::zGroszy(300));
    EXPECT_TRUE(ewidencja.wpisyZKategorii("Kino").empty());
}