// Wygenerowane z pomocą: Claude – testy funkcji pomocniczych do tekstu
#include <gtest/gtest.h>

#include <string>

#include "budzet/Tekst.hpp"

using namespace budzet::tekst;

TEST(Przytnij, UsuwaBialeZnakiNaKoncach) {
    EXPECT_EQ(przytnij("  Jedzenie \t\n"), "Jedzenie");
}

TEST(Przytnij, ZostawiaSpacjeWSrodku) {
    EXPECT_EQ(przytnij(" Opłaty za mieszkanie "), "Opłaty za mieszkanie");
}

TEST(Przytnij, TekstZSamychSpacjiDajePustyWynik) {
    EXPECT_EQ(przytnij("   "), "");
    EXPECT_EQ(przytnij(""), "");
}

TEST(LiczbaZnakow, ZnakiAscii) {
    EXPECT_EQ(liczbaZnakow("Kino"), 4u);
    EXPECT_EQ(liczbaZnakow(""), 0u);
}

TEST(LiczbaZnakow, PolskieLiteryLiczaSieJakoJedenZnak) {
    const std::string tekst = "Żółć";
    EXPECT_EQ(tekst.size(), 8u); // 4 litery po 2 bajty w UTF-8
    EXPECT_EQ(liczbaZnakow(tekst), 4u);
}
