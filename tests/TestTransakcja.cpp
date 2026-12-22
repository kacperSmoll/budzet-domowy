// Wygenerowane z pomocą: Claude – testy klasy Transakcja
#include <gtest/gtest.h>

#include <chrono>
#include <string>

#include "budzet/Transakcja.hpp"
#include "budzet/Wyjatki.hpp"

using namespace std::chrono;
using budzet::Kategoria;
using budzet::Kwota;
using budzet::NieprawidlowaTransakcja;
using budzet::RodzajOperacji;
using budzet::Transakcja;

namespace {

const Kategoria jedzenie("Jedzenie", RodzajOperacji::Wydatek);
const Kategoria pensja("Wynagrodzenie", RodzajOperacji::Przychod);

} // namespace

TEST(Transakcja, PrzechowujeDane) {
    const Transakcja t(2026y / December / 12, Kwota::zTekstu("45,99"), jedzenie, "Zakupy");
    EXPECT_EQ(t.data(), 2026y / December / 12);
    EXPECT_EQ(t.kwota(), Kwota::zGroszy(4599));
    EXPECT_EQ(t.kategoria(), jedzenie);
    EXPECT_EQ(t.opis(), "Zakupy");
}

TEST(Transakcja, OpisJestOpcjonalny) {
    const Transakcja t(2026y / December / 12, Kwota::zGroszy(100), jedzenie);
    EXPECT_EQ(t.opis(), "");
}

TEST(Transakcja, UsuwaSpacjeNaKoncachOpisu) {
    const Transakcja t(2026y / December / 12, Kwota::zGroszy(100), jedzenie, "  Biedronka ");
    EXPECT_EQ(t.opis(), "Biedronka");
}

TEST(Transakcja, RodzajWynikaZKategorii) {
    EXPECT_EQ(Transakcja(2026y / December / 1, Kwota::zGroszy(100), jedzenie).rodzaj(),
              RodzajOperacji::Wydatek);
    EXPECT_EQ(Transakcja(2026y / December / 1, Kwota::zGroszy(100), pensja).rodzaj(),
              RodzajOperacji::Przychod);
}

TEST(Transakcja, WplywNaSaldoZaleznyOdRodzaju) {
    const Kwota kwota = Kwota::zGroszy(5000);
    EXPECT_EQ(Transakcja(2026y / December / 1, kwota, pensja).wplywNaSaldo(), Kwota::zGroszy(5000));
    EXPECT_EQ(Transakcja(2026y / December / 1, kwota, jedzenie).wplywNaSaldo(), Kwota::zGroszy(-5000));
}

TEST(Transakcja, KwotaZerowaLubUjemnaZglaszaWyjatek) {
    EXPECT_THROW(Transakcja(2026y / December / 1, Kwota(), jedzenie), NieprawidlowaTransakcja);
    EXPECT_THROW(Transakcja(2026y / December / 1, Kwota::zGroszy(-100), jedzenie),
                 NieprawidlowaTransakcja);
}

TEST(Transakcja, NieistniejacaDataZglaszaWyjatek) {
    EXPECT_THROW(Transakcja(2026y / February / 30, Kwota::zGroszy(100), jedzenie),
                 NieprawidlowaTransakcja);
    EXPECT_THROW(Transakcja(2026y / April / 31, Kwota::zGroszy(100), jedzenie),
                 NieprawidlowaTransakcja);
}

TEST(Transakcja, ZaDlugiOpisZglaszaWyjatek) {
    const std::string opis(Transakcja::maksDlugoscOpisu + 1, 'x');
    EXPECT_THROW(Transakcja(2026y / December / 1, Kwota::zGroszy(100), jedzenie, opis),
                 NieprawidlowaTransakcja);
}

TEST(Transakcja, OpisOMaksymalnejDlugosciJestPoprawny) {
    const std::string opis(Transakcja::maksDlugoscOpisu, 'x');
    EXPECT_NO_THROW(Transakcja(2026y / December / 1, Kwota::zGroszy(100), jedzenie, opis));
}

TEST(Transakcja, WyjatekJestTakzeBledemBudzetu) {
    EXPECT_THROW(Transakcja(2026y / December / 1, Kwota(), jedzenie), budzet::BladBudzetu);
}

// --- Tworzenie z tekstu (formularz) ---

TEST(TransakcjaZTekstu, TworzyTransakcjeZDanychFormularza) {
    const Transakcja t = Transakcja::zTekstu("2026-12-05", "45,99", jedzenie, "Biedronka");
    EXPECT_EQ(t.data(), 2026y / December / 5);
    EXPECT_EQ(t.kwota(), Kwota::zGroszy(4599));
    EXPECT_EQ(t.kategoria(), jedzenie);
    EXPECT_EQ(t.opis(), "Biedronka");
}

TEST(TransakcjaZTekstu, PomijaSpacjeWokolDaty) {
    EXPECT_EQ(Transakcja::zTekstu(" 2026-12-05 ", "10", jedzenie).data(), 2026y / December / 5);
}

TEST(TransakcjaZTekstu, NieprawidlowaDataZglaszaWyjatek) {
    EXPECT_THROW(Transakcja::zTekstu("05.12.2026", "10", jedzenie), NieprawidlowaTransakcja);
    EXPECT_THROW(Transakcja::zTekstu("2026-02-30", "10", jedzenie), NieprawidlowaTransakcja);
    EXPECT_THROW(Transakcja::zTekstu("", "10", jedzenie), NieprawidlowaTransakcja);
}

TEST(TransakcjaZTekstu, NieprawidlowaKwotaZglaszaWyjatek) {
    EXPECT_THROW(Transakcja::zTekstu("2026-12-05", "abc", jedzenie), budzet::NieprawidlowaKwota);
    EXPECT_THROW(Transakcja::zTekstu("2026-12-05", "", jedzenie), budzet::NieprawidlowaKwota);
}

TEST(TransakcjaZTekstu, KwotaZerowaZglaszaWyjatek) {
    EXPECT_THROW(Transakcja::zTekstu("2026-12-05", "0", jedzenie), NieprawidlowaTransakcja);
}