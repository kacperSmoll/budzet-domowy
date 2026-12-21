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
