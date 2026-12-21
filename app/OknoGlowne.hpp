// Wygenerowane z pomocą: Claude – główny ekran programu
#pragma once

#include <chrono>
#include <vector>

#include "budzet/Ewidencja.hpp"

/// Główny ekran programu: wybór miesiąca i tabela transakcji z tego miesiąca.
///
/// Klasa należy do warstwy GUI: tylko wyświetla dane z ewidencji i przekazuje
/// do niej polecenia użytkownika. Cała logika jest w bibliotece core.
class OknoGlowne {
public:
    explicit OknoGlowne(budzet::Ewidencja& ewidencja);

    /// Rysuje cały ekran. Wywoływana w każdej klatce pętli głównej.
    void rysuj();

private:
    void rysujWyborMiesiaca();
    void rysujTabeleTransakcji(const std::vector<budzet::WpisEwidencji>& wpisy);

    static std::chrono::year_month biezacyMiesiac();

    budzet::Ewidencja& ewidencja_;
    std::chrono::year_month miesiac_;
    bool jasnyMotyw_ = false;
};
