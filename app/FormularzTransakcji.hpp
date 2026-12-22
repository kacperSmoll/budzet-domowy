// Wygenerowane z pomocą: Claude – okno dodawania i edycji transakcji
#pragma once

#include <array>
#include <optional>
#include <string>

#include "budzet/Ewidencja.hpp"

/// Okienko (popup) z formularzem dodawania albo edycji transakcji.
///
/// Formularz przechowuje tekst wpisany przez użytkownika. Po kliknięciu „Zapisz”
/// zamienia go na obiekt Transakcja; sprawdzanie poprawności danych należy do klas
/// z biblioteki core, a formularz tylko wyświetla ich komunikaty o błędach.
class FormularzTransakcji {
public:
    /// Przygotowuje pusty formularz nowej transakcji z dzisiejszą datą.
    void otworzDoDodania();

    /// Wypełnia formularz danymi istniejącej transakcji.
    void otworzDoEdycji(const budzet::WpisEwidencji& wpis, const budzet::Ewidencja& ewidencja);

    /// Rysuje formularz, jeśli jest otwarty. Zwraca true, gdy w tej klatce
    /// zapisano zmianę w ewidencji (trzeba wtedy zapisać dane do pliku).
    bool rysuj(budzet::Ewidencja& ewidencja);

private:
    bool zatwierdz(budzet::Ewidencja& ewidencja);

    bool doOtwarcia_ = false;
    std::optional<budzet::IdTransakcji> edytowana_; // brak wartości = nowa transakcja

    // Bufory tekstowe pól formularza (ImGui::InputText działa na tablicach znaków).
    std::array<char, 16> data_{};
    std::array<char, 32> kwota_{};
    std::array<char, 801> opis_{}; // 200 znaków po maks. 4 bajty w UTF-8 i znak końca
    int indeksKategorii_ = 0;

    std::string blad_;
};
