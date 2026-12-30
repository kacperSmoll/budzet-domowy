// Wygenerowane z pomocą: Claude – testy dzielenia wierszy CSV
#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "budzet/CSV.hpp"

using budzet::csv::podzielWiersz;
using Pola = std::vector<std::string>;

TEST(PodzielWiersz, ZwyklePola) {
    EXPECT_EQ(podzielWiersz("2026-12-05;-45,99;Biedronka", ';'),
              (Pola{"2026-12-05", "-45,99", "Biedronka"}));
}

TEST(PodzielWiersz, InnySeparator) {
    EXPECT_EQ(podzielWiersz("a,b,c", ','), (Pola{"a", "b", "c"}));
}

TEST(PodzielWiersz, PustePola) {
    EXPECT_EQ(podzielWiersz(";;", ';'), (Pola{"", "", ""}));
    EXPECT_EQ(podzielWiersz("a;", ';'), (Pola{"a", ""}));
    EXPECT_EQ(podzielWiersz("", ';'), (Pola{""}));
}

TEST(PodzielWiersz, SeparatorWCudzyslowachNieDzieliPola) {
    EXPECT_EQ(podzielWiersz(R"(2026-12-05;-10,00;"Zakupy; prezenty")", ';'),
              (Pola{"2026-12-05", "-10,00", "Zakupy; prezenty"}));
}

TEST(PodzielWiersz, PodwojnyCudzyslowOznaczaJedenZnak) {
    EXPECT_EQ(podzielWiersz(R"("Sklep ""Pod Lipą""";x)", ';'),
              (Pola{R"(Sklep "Pod Lipą")", "x"}));
}

TEST(PodzielWiersz, PustePoleWCudzyslowach) {
    EXPECT_EQ(podzielWiersz(R"(a;"";b)", ';'), (Pola{"a", "", "b"}));
}

TEST(PodzielWiersz, NiezamknietyCudzyslowDajeNullopt) {
    EXPECT_EQ(podzielWiersz(R"(a;"niezamknięte)", ';'), std::nullopt);
}

TEST(PodzielWiersz, TekstPoZamykajacymCudzyslowieDajeNullopt) {
    EXPECT_EQ(podzielWiersz(R"("abc"def;x)", ';'), std::nullopt);
}