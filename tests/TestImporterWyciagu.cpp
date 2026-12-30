// Wygenerowane z pomocą: Claude – testy zamiany pozycji wyciągu na transakcje
#include <gtest/gtest.h>

#include <chrono>
#include <cstdint>
#include <string>
#include <vector>

#include "budzet/ImporterWyciagu.hpp"
#include "budzet/Wyjatki.hpp"

using namespace std::chrono;
using budzet::Kategoria;
using budzet::Kwota;
using budzet::PozycjaWyciagu;
using budzet::RodzajOperacji;
using budzet::pozycjeNaTransakcje;

namespace {

const Kategoria inneWplywy("Inne przychody", RodzajOperacji::Przychod);
const Kategoria inneWydatki("Inne wydatki", RodzajOperacji::Wydatek);

PozycjaWyciagu pozycja(std::size_t wiersz, std::int64_t grosze, const std::string& opis = "") {
    return PozycjaWyciagu{wiersz, 2026y / December / 5, Kwota::zGroszy(grosze), opis};
}

} // namespace

TEST(PozycjeNaTransakcje, WplywTrafiaDoKategoriiPrzychodow) {
    const auto transakcje = pozycjeNaTransakcje({pozycja(2, 520000, "Pensja")}, inneWplywy, inneWydatki);
    ASSERT_EQ(transakcje.size(), 1u);
    EXPECT_EQ(transakcje[0].kategoria(), inneWplywy);
    EXPECT_EQ(transakcje[0].kwota(), Kwota::zGroszy(520000));
    EXPECT_EQ(transakcje[0].opis(), "Pensja");
}

TEST(PozycjeNaTransakcje, WydatekMaKwoteDodatniaIKategorieWydatkow) {
    const auto transakcje = pozycjeNaTransakcje({pozycja(2, -4599)}, inneWplywy, inneWydatki);
    ASSERT_EQ(transakcje.size(), 1u);
    EXPECT_EQ(transakcje[0].kategoria(), inneWydatki);
    EXPECT_EQ(transakcje[0].kwota(), Kwota::zGroszy(4599));
}

TEST(PozycjeNaTransakcje, PomijaPozycjeZKwotaZerowa) {
    const auto transakcje =
        pozycjeNaTransakcje({pozycja(2, -100), pozycja(3, 0), pozycja(4, 200)}, inneWplywy, inneWydatki);
    EXPECT_EQ(transakcje.size(), 2u);
}

TEST(PozycjeNaTransakcje, ZlyRodzajKategoriiZglaszaWyjatek) {
    EXPECT_THROW(pozycjeNaTransakcje({}, inneWydatki, inneWydatki), budzet::NieprawidlowaKategoria);
    EXPECT_THROW(pozycjeNaTransakcje({}, inneWplywy, inneWplywy), budzet::NieprawidlowaKategoria);
}

TEST(PozycjeNaTransakcje, ZaDlugiOpisZglaszaBladZNumeremWiersza) {
    const std::string dlugiOpis(budzet::Transakcja::maksDlugoscOpisu + 1, 'x');
    try {
        pozycjeNaTransakcje({pozycja(2, -100), pozycja(7, -100, dlugiOpis)}, inneWplywy, inneWydatki);
        FAIL() << "Oczekiwano wyjątku BladImportu";
    } catch (const budzet::BladImportu& e) {
        EXPECT_EQ(e.numerWiersza(), 7u);
    }
}
