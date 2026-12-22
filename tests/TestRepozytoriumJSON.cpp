// Wygenerowane z pomocą: Claude – testy zapisu i odczytu danych w pliku JSON
#include <gtest/gtest.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>

#include "budzet/RepozytoriumJSON.hpp"
#include "budzet/Wyjatki.hpp"

using namespace std::chrono;
using budzet::BladDanych;
using budzet::Ewidencja;
using budzet::Kategoria;
using budzet::Kwota;
using budzet::RepozytoriumDanych;
using budzet::RepozytoriumJSON;
using budzet::RodzajOperacji;
using budzet::Transakcja;

namespace {

/// Każdy test dostaje własny, pusty katalog tymczasowy, usuwany po teście.
class RepozytoriumJSONTest : public ::testing::Test {
protected:
    void SetUp() override {
        const auto* test = ::testing::UnitTest::GetInstance()->current_test_info();
        katalog = std::filesystem::temp_directory_path() / "budzet_domowy_testy" / test->name();
        std::filesystem::remove_all(katalog);
        std::filesystem::create_directories(katalog);
        sciezka = katalog / "dane.json";
    }

    void TearDown() override {
        std::filesystem::remove_all(katalog);
    }

    void zapiszPlik(const std::string& tresc) const {
        std::ofstream plik(sciezka);
        plik << tresc;
    }

    std::filesystem::path katalog;
    std::filesystem::path sciezka;
};

Ewidencja przykladowaEwidencja() {
    const Kategoria pensja("Wynagrodzenie", RodzajOperacji::Przychod);
    const Kategoria oplaty("Opłaty", RodzajOperacji::Wydatek);
    Ewidencja ewidencja;
    ewidencja.dodajKategorie(pensja);
    ewidencja.dodajKategorie(oplaty);
    ewidencja.dodajTransakcje(Transakcja(2026y / December / 10, Kwota::zGroszy(520000), pensja, "Pensja"));
    ewidencja.dodajTransakcje(
        Transakcja(2026y / December / 12, Kwota::zGroszy(31550), oplaty, "Prąd – grudzień"));
    ewidencja.dodajTransakcje(Transakcja(2027y / January / 2, Kwota::zGroszy(1), oplaty));
    return ewidencja;
}

} // namespace

// --- Odczyt i zapis poprawnych danych ---

TEST_F(RepozytoriumJSONTest, BrakPlikuDajePustaEwidencje) {
    RepozytoriumJSON repozytorium(sciezka);
    const Ewidencja ewidencja = repozytorium.wczytaj();
    EXPECT_TRUE(ewidencja.kategorie().empty());
    EXPECT_TRUE(ewidencja.wpisy().empty());
}

TEST_F(RepozytoriumJSONTest, ZapisIOdczytOdtwarzajaDane) {
    RepozytoriumJSON repozytorium(sciezka);
    const Ewidencja oryginal = przykladowaEwidencja();
    repozytorium.zapisz(oryginal);

    const Ewidencja wczytana = repozytorium.wczytaj();
    EXPECT_EQ(wczytana.kategorie(), oryginal.kategorie());
    ASSERT_EQ(wczytana.wpisy().size(), oryginal.wpisy().size());
    for (std::size_t i = 0; i < oryginal.wpisy().size(); ++i) {
        EXPECT_EQ(wczytana.wpisy()[i].transakcja, oryginal.wpisy()[i].transakcja);
    }
}

TEST_F(RepozytoriumJSONTest, ZachowujePolskieZnaki) {
    RepozytoriumJSON repozytorium(sciezka);
    repozytorium.zapisz(przykladowaEwidencja());
    const Ewidencja wczytana = repozytorium.wczytaj();
    EXPECT_EQ(wczytana.kategorie()[1].nazwa(), "Opłaty");
    EXPECT_EQ(wczytana.wpisy()[1].transakcja.opis(), "Prąd – grudzień");
}

TEST_F(RepozytoriumJSONTest, ZapisNadpisujePoprzedniPlik) {
    RepozytoriumJSON repozytorium(sciezka);
    repozytorium.zapisz(przykladowaEwidencja());
    repozytorium.zapisz(Ewidencja{});
    EXPECT_TRUE(repozytorium.wczytaj().wpisy().empty());
}

TEST_F(RepozytoriumJSONTest, ZapisTworzyBrakujacyKatalog) {
    RepozytoriumJSON repozytorium(katalog / "podkatalog" / "dane.json");
    repozytorium.zapisz(przykladowaEwidencja());
    EXPECT_TRUE(std::filesystem::exists(katalog / "podkatalog" / "dane.json"));
}

TEST_F(RepozytoriumJSONTest, ZapisNieZostawiaPlikuTymczasowego) {
    RepozytoriumJSON repozytorium(sciezka);
    repozytorium.zapisz(przykladowaEwidencja());
    std::filesystem::path tymczasowy = sciezka;
    tymczasowy += ".tmp";
    EXPECT_FALSE(std::filesystem::exists(tymczasowy));
}

TEST_F(RepozytoriumJSONTest, DzialaPrzezInterfejsRepozytoriumDanych) {
    // Polimorfizm: kod korzysta z interfejsu, a nie z konkretnej klasy.
    RepozytoriumJSON json(sciezka);
    RepozytoriumDanych& repozytorium = json;
    repozytorium.zapisz(przykladowaEwidencja());
    EXPECT_EQ(repozytorium.wczytaj().wpisy().size(), 3u);
}

// --- Uszkodzone i niepoprawne pliki ---

TEST_F(RepozytoriumJSONTest, NiepoprawnyJsonZglaszaBladDanych) {
    zapiszPlik("{ to nie jest json");
    EXPECT_THROW(RepozytoriumJSON(sciezka).wczytaj(), BladDanych);
}

TEST_F(RepozytoriumJSONTest, BrakujacePoleZglaszaBladDanych) {
    zapiszPlik(R"({ "wersjaFormatu": 1, "kategorie": [] })");
    EXPECT_THROW(RepozytoriumJSON(sciezka).wczytaj(), BladDanych);
}

TEST_F(RepozytoriumJSONTest, PoleZlegoTypuZglaszaBladDanych) {
    zapiszPlik(R"({ "wersjaFormatu": 1, "kategorie": [ { "nazwa": 5, "rodzaj": "wydatek" } ],
                    "transakcje": [] })");
    EXPECT_THROW(RepozytoriumJSON(sciezka).wczytaj(), BladDanych);
}

TEST_F(RepozytoriumJSONTest, NieobslugiwanaWersjaFormatuZglaszaBladDanych) {
    zapiszPlik(R"({ "wersjaFormatu": 99, "kategorie": [], "transakcje": [] })");
    EXPECT_THROW(RepozytoriumJSON(sciezka).wczytaj(), BladDanych);
}

TEST_F(RepozytoriumJSONTest, NieznanyRodzajKategoriiZglaszaBladDanych) {
    zapiszPlik(R"({ "wersjaFormatu": 1, "kategorie": [ { "nazwa": "Jedzenie", "rodzaj": "inny" } ],
                    "transakcje": [] })");
    EXPECT_THROW(RepozytoriumJSON(sciezka).wczytaj(), BladDanych);
}

TEST_F(RepozytoriumJSONTest, NieznanaKategoriaTransakcjiZglaszaBladDanych) {
    zapiszPlik(R"({ "wersjaFormatu": 1, "kategorie": [],
                    "transakcje": [ { "data": "2026-12-01", "kwotaGrosze": 100,
                                      "kategoria": "Kino", "opis": "" } ] })");
    EXPECT_THROW(RepozytoriumJSON(sciezka).wczytaj(), BladDanych);
}

TEST_F(RepozytoriumJSONTest, NieistniejacaDataZglaszaBladDanych) {
    zapiszPlik(R"({ "wersjaFormatu": 1, "kategorie": [ { "nazwa": "Jedzenie", "rodzaj": "wydatek" } ],
                    "transakcje": [ { "data": "2026-02-30", "kwotaGrosze": 100,
                                      "kategoria": "Jedzenie", "opis": "" } ] })");
    EXPECT_THROW(RepozytoriumJSON(sciezka).wczytaj(), BladDanych);
}

TEST_F(RepozytoriumJSONTest, NiepoprawnaKwotaZglaszaBladDanych) {
    // Kwota 0 narusza regułę klasy Transakcja; błąd domenowy zamienia się w BladDanych.
    zapiszPlik(R"({ "wersjaFormatu": 1, "kategorie": [ { "nazwa": "Jedzenie", "rodzaj": "wydatek" } ],
                    "transakcje": [ { "data": "2026-12-01", "kwotaGrosze": 0,
                                      "kategoria": "Jedzenie", "opis": "" } ] })");
    EXPECT_THROW(RepozytoriumJSON(sciezka).wczytaj(), BladDanych);
}

TEST_F(RepozytoriumJSONTest, PowtorzonaKategoriaZglaszaBladDanych) {
    zapiszPlik(R"({ "wersjaFormatu": 1,
                    "kategorie": [ { "nazwa": "Jedzenie", "rodzaj": "wydatek" },
                                   { "nazwa": "Jedzenie", "rodzaj": "wydatek" } ],
                    "transakcje": [] })");
    EXPECT_THROW(RepozytoriumJSON(sciezka).wczytaj(), BladDanych);
}