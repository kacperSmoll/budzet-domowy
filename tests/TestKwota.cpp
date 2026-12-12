// Wygenerowane z pomocą: Claude – testy klasy Kwota
#include <gtest/gtest.h>

#include "budzet/Kwota.hpp"
#include "budzet/Wyjatki.hpp"

using budzet::Kwota;
using budzet::NieprawidlowaKwota;

// --- Tworzenie ---

TEST(Kwota, DomyslnieJestZerowa) {
    const Kwota kwota;
    EXPECT_EQ(kwota.grosze(), 0);
    EXPECT_TRUE(kwota.jestZerowa());
    EXPECT_FALSE(kwota.jestDodatnia());
}

TEST(Kwota, TworzonaZGroszy) {
    EXPECT_EQ(Kwota::zGroszy(1250).grosze(), 1250);
    EXPECT_EQ(Kwota::zGroszy(-320).grosze(), -320);
}

// --- Parsowanie poprawnego tekstu ---

TEST(KwotaZTekstu, PrzecinekIKropkaJakoSeparator) {
    EXPECT_EQ(Kwota::zTekstu("12,50").grosze(), 1250);
    EXPECT_EQ(Kwota::zTekstu("12.50").grosze(), 1250);
}

TEST(KwotaZTekstu, JednaCyfraGroszyOznaczaDziesiatkiGroszy) {
    EXPECT_EQ(Kwota::zTekstu("12,5").grosze(), 1250);
}

TEST(KwotaZTekstu, BezCzesciGroszowej) {
    EXPECT_EQ(Kwota::zTekstu("12").grosze(), 1200);
    EXPECT_EQ(Kwota::zTekstu("0").grosze(), 0);
}

TEST(KwotaZTekstu, SpacjeJakoSeparatorTysiecy) {
    EXPECT_EQ(Kwota::zTekstu("1 234,56").grosze(), 123456);
    EXPECT_EQ(Kwota::zTekstu("1 000 000").grosze(), 100000000);
}

TEST(KwotaZTekstu, PomijaSpacjeNaKoncach) {
    EXPECT_EQ(Kwota::zTekstu("  7,05  ").grosze(), 705);
}

TEST(KwotaZTekstu, KwotaUjemna) {
    EXPECT_EQ(Kwota::zTekstu("-3,20").grosze(), -320);
}

TEST(KwotaZTekstu, NajmniejszaKwota) {
    EXPECT_EQ(Kwota::zTekstu("0,01").grosze(), 1);
}

// --- Parsowanie błędnego tekstu ---

TEST(KwotaZTekstu, PustyTekstZglaszaWyjatek) {
    EXPECT_THROW(Kwota::zTekstu(""), NieprawidlowaKwota);
    EXPECT_THROW(Kwota::zTekstu("   "), NieprawidlowaKwota);
}

TEST(KwotaZTekstu, LiteryZglaszajaWyjatek) {
    EXPECT_THROW(Kwota::zTekstu("abc"), NieprawidlowaKwota);
    EXPECT_THROW(Kwota::zTekstu("12a"), NieprawidlowaKwota);
    EXPECT_THROW(Kwota::zTekstu("12,5a"), NieprawidlowaKwota);
}

TEST(KwotaZTekstu, ZaDuzoCyfrGroszyZglaszaWyjatek) {
    EXPECT_THROW(Kwota::zTekstu("12,345"), NieprawidlowaKwota);
}

TEST(KwotaZTekstu, BrakCyfrPrzedLubPoSeparatorzeZglaszaWyjatek) {
    EXPECT_THROW(Kwota::zTekstu(",50"), NieprawidlowaKwota);
    EXPECT_THROW(Kwota::zTekstu("12,"), NieprawidlowaKwota);
}

TEST(KwotaZTekstu, KilkaSeparatorowZglaszaWyjatek) {
    EXPECT_THROW(Kwota::zTekstu("1,2,3"), NieprawidlowaKwota);
    EXPECT_THROW(Kwota::zTekstu("1.234,56"), NieprawidlowaKwota);
}

TEST(KwotaZTekstu, BlednyZnakMinusZglaszaWyjatek) {
    EXPECT_THROW(Kwota::zTekstu("--5"), NieprawidlowaKwota);
    EXPECT_THROW(Kwota::zTekstu("- 5"), NieprawidlowaKwota);
    EXPECT_THROW(Kwota::zTekstu("-"), NieprawidlowaKwota);
}

TEST(KwotaZTekstu, SpacjaPrzedSeparatoremZglaszaWyjatek) {
    EXPECT_THROW(Kwota::zTekstu("12 ,50"), NieprawidlowaKwota);
}

TEST(KwotaZTekstu, ZaDuzaWartoscZglaszaWyjatek) {
    EXPECT_THROW(Kwota::zTekstu("12345678901234"), NieprawidlowaKwota);
}

TEST(KwotaZTekstu, WyjatekJestTakzeBledemBudzetu) {
    // Dzięki hierarchii wyjątków błąd kwoty można złapać przez klasę bazową.
    EXPECT_THROW(Kwota::zTekstu("abc"), budzet::BladBudzetu);
}

// --- Zamiana na tekst ---

TEST(KwotaDoTekstu, FormatujeZSeparatoremTysiecy) {
    EXPECT_EQ(Kwota::zGroszy(123456).doTekstu(), "1 234,56");
    EXPECT_EQ(Kwota::zGroszy(100000000).doTekstu(), "1 000 000,00");
    EXPECT_EQ(Kwota::zGroszy(12345).doTekstu(), "123,45");
}

TEST(KwotaDoTekstu, MaleIZeroweKwoty) {
    EXPECT_EQ(Kwota::zGroszy(5).doTekstu(), "0,05");
    EXPECT_EQ(Kwota::zGroszy(0).doTekstu(), "0,00");
}

TEST(KwotaDoTekstu, KwotaUjemna) {
    EXPECT_EQ(Kwota::zGroszy(-320).doTekstu(), "-3,20");
    EXPECT_EQ(Kwota::zGroszy(-123456).doTekstu(), "-1 234,56");
}

TEST(KwotaDoTekstu, ZamianaWObieStronyDajeTeSamaKwote) {
    const Kwota kwota = Kwota::zGroszy(9876543);
    EXPECT_EQ(Kwota::zTekstu(kwota.doTekstu()), kwota);
}

// --- Arytmetyka i porównania ---

TEST(KwotaArytmetyka, DodawanieJestDokladne) {
    // Na liczbach double 0.1 + 0.2 != 0.3; na groszach wynik jest dokładny.
    EXPECT_EQ(Kwota::zTekstu("0,10") + Kwota::zTekstu("0,20"), Kwota::zTekstu("0,30"));
}

TEST(KwotaArytmetyka, OdejmowanieMozeDacKwoteUjemna) {
    EXPECT_EQ((Kwota::zGroszy(100) - Kwota::zGroszy(250)).grosze(), -150);
}

TEST(KwotaArytmetyka, OperatoryZPrzypisaniem) {
    Kwota suma;
    suma += Kwota::zGroszy(1000);
    suma += Kwota::zGroszy(550);
    suma -= Kwota::zGroszy(50);
    EXPECT_EQ(suma.grosze(), 1500);
}

TEST(KwotaPorownania, PorownujePoWartosci) {
    EXPECT_LT(Kwota::zGroszy(100), Kwota::zGroszy(200));
    EXPECT_GT(Kwota::zGroszy(0), Kwota::zGroszy(-1));
    EXPECT_EQ(Kwota::zTekstu("5"), Kwota::zGroszy(500));
    EXPECT_NE(Kwota::zGroszy(1), Kwota::zGroszy(2));
}

TEST(Kwota, JestUjemna) {
    // ujemna
    EXPECT_TRUE(budzet::Kwota::zGroszy(-1).jestUjemna());
    EXPECT_TRUE(budzet::Kwota::zTekstu("-12,50").jestUjemna());

    // zerowa
    EXPECT_FALSE(budzet::Kwota::zGroszy(0).jestUjemna());
    EXPECT_FALSE(budzet::Kwota::zTekstu("-0,00").jestUjemna()); // "-0" to zero, a nie kwota ujemna

    // dodatnia
    EXPECT_FALSE(budzet::Kwota::zGroszy(1).jestUjemna());
    EXPECT_FALSE(budzet::Kwota::zTekstu("12,50").jestUjemna());
}