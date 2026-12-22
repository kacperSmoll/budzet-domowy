// Wygenerowane z pomocą: Claude – testy funkcji pomocniczych do dat
#include <gtest/gtest.h>

#include <chrono>

#include "budzet/Daty.hpp"

using namespace std::chrono;
namespace daty = budzet::daty;

TEST(DatyDoTekstu, FormatISOZZeramiWiodacymi) {
    EXPECT_EQ(daty::doTekstu(2026y / December / 5), "2026-12-05");
    EXPECT_EQ(daty::doTekstu(2027y / January / 31), "2027-01-31");
}

TEST(DatyNazwaMiesiaca, PierwszyIOstatniMiesiac) {
    EXPECT_EQ(daty::nazwaMiesiaca(January), "styczeń");
    EXPECT_EQ(daty::nazwaMiesiaca(December), "grudzień");
}

TEST(DatyNazwaMiesiaca, NiepoprawnyMiesiacDajePustyTekst) {
    EXPECT_EQ(daty::nazwaMiesiaca(month{0}), "");
    EXPECT_EQ(daty::nazwaMiesiaca(month{13}), "");
}

TEST(DatyDoTekstu, MiesiacZRokiem) {
    EXPECT_EQ(daty::doTekstu(2026y / December), "grudzień 2026");
    EXPECT_EQ(daty::doTekstu(2027y / October), "październik 2027");
}

TEST(DatyZTekstu, PoprawnaData) {
    EXPECT_EQ(daty::zTekstu("2026-12-05"), 2026y / December / 5);
    EXPECT_EQ(daty::zTekstu("2028-02-29"), 2028y / February / 29); // rok przestępny
}

TEST(DatyZTekstu, NieistniejacaDataDajeNullopt) {
    EXPECT_EQ(daty::zTekstu("2026-02-30"), std::nullopt);
    EXPECT_EQ(daty::zTekstu("2027-02-29"), std::nullopt); // rok nieprzestępny
    EXPECT_EQ(daty::zTekstu("2026-13-01"), std::nullopt);
    EXPECT_EQ(daty::zTekstu("2026-00-10"), std::nullopt);
}

TEST(DatyZTekstu, NieprawidlowyFormatDajeNullopt) {
    EXPECT_EQ(daty::zTekstu(""), std::nullopt);
    EXPECT_EQ(daty::zTekstu("2026-2-5"), std::nullopt);
    EXPECT_EQ(daty::zTekstu("05.12.2026"), std::nullopt);
    EXPECT_EQ(daty::zTekstu("2026-12-05x"), std::nullopt);
    EXPECT_EQ(daty::zTekstu("abcd-ef-gh"), std::nullopt);
}

TEST(DatyZTekstu, ZamianaWObieStronyDajeTeSamaDate) {
    const auto data = 2027y / January / 31;
    EXPECT_EQ(daty::zTekstu(daty::doTekstu(data)), data);
}
