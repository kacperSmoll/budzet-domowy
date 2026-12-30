// Wygenerowane z pomocą: Claude – testy importu wyciągu w formacie ogólnym
#include <gtest/gtest.h>

#include <chrono>
#include <sstream>
#include <string>

#include "budzet/ImporterOgolny.hpp"
#include "budzet/Wyjatki.hpp"

using namespace std::chrono;
using budzet::BladImportu;
using budzet::ImporterOgolny;
using budzet::ImporterWyciagu;
using budzet::Kwota;
using budzet::PozycjaWyciagu;

namespace {

std::vector<PozycjaWyciagu> importuj(const std::string& tresc) {
    std::istringstream dane(tresc);
    return ImporterOgolny().importuj(dane);
}

/// Numer wiersza z wyjątku BladImportu zgłoszonego przy imporcie (0, gdy nie było wyjątku).
std::size_t wierszBledu(const std::string& tresc) {
    try {
        importuj(tresc);
    } catch (const BladImportu& e) {
        return e.numerWiersza();
    }
    return 0;
}

} // namespace

// --- Poprawne pliki ---

TEST(ImporterOgolny, OdczytujePozycje) {
    const auto pozycje = importuj("data;kwota;opis\n"
                                  "2026-12-05;-45,99;Biedronka\n"
                                  "2026-12-10;5 200,00;Wynagrodzenie\n");
    ASSERT_EQ(pozycje.size(), 2u);
    EXPECT_EQ(pozycje[0].data, 2026y / December / 5);
    EXPECT_EQ(pozycje[0].kwota, Kwota::zGroszy(-4599));
    EXPECT_EQ(pozycje[0].opis, "Biedronka");
    EXPECT_EQ(pozycje[1].kwota, Kwota::zGroszy(520000));
}

TEST(ImporterOgolny, ZapamietujeNumeryWierszy) {
    const auto pozycje = importuj("data;kwota;opis\n"
                                  "\n"
                                  "2026-12-05;-1;a\n");
    ASSERT_EQ(pozycje.size(), 1u);
    EXPECT_EQ(pozycje[0].numerWiersza, 3u);
}

TEST(ImporterOgolny, ObslugujeKonceLiniiWindowsIZnacznikBOM) {
    const auto pozycje = importuj("\xEF\xBB\xBF" "data;kwota;opis\r\n"
                                  "2026-12-05;-45,99;Biedronka\r\n");
    ASSERT_EQ(pozycje.size(), 1u);
    EXPECT_EQ(pozycje[0].opis, "Biedronka");
}

TEST(ImporterOgolny, PomijaPusteWierszeISpacjeWokolPol) {
    const auto pozycje = importuj("data;kwota;opis\n"
                                  "\n"
                                  " 2026-12-05 ; -45,99 ; Biedronka \n"
                                  "   \n");
    ASSERT_EQ(pozycje.size(), 1u);
    EXPECT_EQ(pozycje[0].data, 2026y / December / 5);
    EXPECT_EQ(pozycje[0].opis, "Biedronka");
}

TEST(ImporterOgolny, OpisWCudzyslowachZeSrednikiem) {
    const auto pozycje = importuj("data;kwota;opis\n"
                                  "2026-12-05;-10;\"Prezenty; książki\"\n");
    ASSERT_EQ(pozycje.size(), 1u);
    EXPECT_EQ(pozycje[0].opis, "Prezenty; książki");
}

TEST(ImporterOgolny, SamNaglowekDajePustaListe) {
    EXPECT_TRUE(importuj("data;kwota;opis\n").empty());
}

TEST(ImporterOgolny, DzialaPrzezInterfejs) {
    const ImporterOgolny ogolny;
    const ImporterWyciagu& importer = ogolny;
    std::istringstream dane("data;kwota;opis\n2026-12-05;-1;a\n");
    EXPECT_EQ(importer.importuj(dane).size(), 1u);
    EXPECT_FALSE(importer.nazwa().empty());
}

// --- Błędne pliki: wyjątek z numerem wiersza ---

TEST(ImporterOgolny, PustyPlikZglaszaBlad) {
    EXPECT_THROW(importuj(""), BladImportu);
    EXPECT_THROW(importuj("\n\n"), BladImportu);
}

TEST(ImporterOgolny, ZlyNaglowekZglaszaBladWPierwszymWierszu) {
    EXPECT_EQ(wierszBledu("Data operacji;Kwota;Tytuł\n2026-12-05;-1;a\n"), 1u);
}

TEST(ImporterOgolny, ZlaLiczbaKolumnWskazujeWiersz) {
    EXPECT_EQ(wierszBledu("data;kwota;opis\n2026-12-05;-1;a\n2026-12-06;-2\n"), 3u);
    EXPECT_EQ(wierszBledu("data;kwota;opis\n2026-12-05;-1;a;nadmiarowe\n"), 2u);
}

TEST(ImporterOgolny, ZlaDataWskazujeWiersz) {
    EXPECT_EQ(wierszBledu("data;kwota;opis\n2026-12-05;-1;a\n05.12.2026;-1;b\n"), 3u);
    EXPECT_EQ(wierszBledu("data;kwota;opis\n2026-02-30;-1;a\n"), 2u);
}

TEST(ImporterOgolny, ZlaKwotaWskazujeWiersz) {
    EXPECT_EQ(wierszBledu("data;kwota;opis\n2026-12-05;abc;a\n"), 2u);
    EXPECT_EQ(wierszBledu("data;kwota;opis\n2026-12-05;12,345;a\n"), 2u);
}

TEST(ImporterOgolny, NiezamknietyCudzyslowWskazujeWiersz) {
    EXPECT_EQ(wierszBledu("data;kwota;opis\n2026-12-05;-1;\"bez końca\n"), 2u);
}

TEST(ImporterOgolny, KomunikatZawieraNumerWiersza) {
    try {
        importuj("data;kwota;opis\n2026-12-05;abc;a\n");
        FAIL() << "Oczekiwano wyjątku BladImportu";
    } catch (const BladImportu& e) {
        EXPECT_EQ(std::string(e.what()).rfind("Wiersz 2:", 0), 0u);
    }
}
