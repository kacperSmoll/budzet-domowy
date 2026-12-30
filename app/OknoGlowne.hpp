// Wygenerowane z pomocą: Claude – główny ekran programu
#pragma once

#include <chrono>
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "FormularzTransakcji.hpp"
#include "OknoImportu.hpp"
#include "budzet/Ewidencja.hpp"
#include "budzet/RepozytoriumDanych.hpp"

/// Główny ekran programu: wybór miesiąca, tabela transakcji z tego miesiąca
/// oraz dodawanie, edycja i usuwanie transakcji.
///
/// Klasa należy do warstwy GUI: wyświetla dane z ewidencji i przekazuje do niej
/// polecenia użytkownika, a po każdej zmianie zapisuje dane przez repozytorium.
/// Korzysta z interfejsu RepozytoriumDanych, więc nie zależy od formatu pliku.
class OknoGlowne {
public:
    /// @param bladWczytywania komunikat błędu, jeśli danych nie udało się wczytać;
    ///        wtedy zapis jest wyłączony, żeby nie nadpisać uszkodzonego pliku.
    OknoGlowne(budzet::Ewidencja& ewidencja, budzet::RepozytoriumDanych& repozytorium,
               std::optional<std::string> bladWczytywania);

    /// Rysuje cały ekran. Wywoływana w każdej klatce pętli głównej.
    void rysuj();

private:
    void rysujPasekNarzedzi();
    void rysujTabeleTransakcji(const std::vector<budzet::WpisEwidencji>& wpisy);
    void rysujPotwierdzenieUsuniecia();
    void rysujStopke(std::size_t liczbaTransakcji);
    void zapiszDane();

    static std::chrono::year_month biezacyMiesiac();

    budzet::Ewidencja& ewidencja_;
    budzet::RepozytoriumDanych& repozytorium_;
    std::chrono::year_month miesiac_;
    bool jasnyMotyw_ = false;

    FormularzTransakcji formularz_;
    OknoImportu oknoImportu_;
    std::optional<budzet::IdTransakcji> doUsuniecia_;
    bool otworzPotwierdzenie_ = false;

    bool zapisWlaczony_ = true;
    std::string komunikatBledu_;
    std::string komunikatInfo_;
};