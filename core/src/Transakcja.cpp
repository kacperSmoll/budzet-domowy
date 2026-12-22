// Wygenerowane z pomocą: Claude – klasa Transakcja
#include "budzet/Transakcja.hpp"

#include <utility>
#include <string>
#include "budzet/Daty.hpp"
#include "budzet/Tekst.hpp"
#include "budzet/Wyjatki.hpp"

namespace budzet {

    Transakcja::Transakcja(std::chrono::year_month_day data, Kwota kwota, Kategoria kategoria,
                           std::string_view opis)
        : data_(data), kwota_(kwota), kategoria_(std::move(kategoria)), opis_(tekst::przytnij(opis)) {
        if (!data_.ok()) {
            throw NieprawidlowaTransakcja("Data transakcji nie istnieje w kalendarzu");
        }
        if (!kwota_.jestDodatnia()) {
            throw NieprawidlowaTransakcja("Kwota transakcji musi być większa od zera, podano "
                                          + kwota_.doTekstu());
        }
        if (tekst::liczbaZnakow(opis_) > maksDlugoscOpisu) {
            throw NieprawidlowaTransakcja("Opis transakcji jest dłuższy niż "
                                          + std::to_string(maksDlugoscOpisu) + " znaków");
        }
    }

    Kwota Transakcja::wplywNaSaldo() const noexcept {
        return rodzaj() == RodzajOperacji::Przychod ? kwota_ : Kwota() - kwota_;
    }

    Transakcja Transakcja::zTekstu(std::string_view data, std::string_view kwota, Kategoria kategoria,
                               std::string_view opis) {
        const auto dataTransakcji = daty::zTekstu(tekst::przytnij(data));
        if (!dataTransakcji) {
            throw NieprawidlowaTransakcja("Nieprawidłowa data \"" + std::string(data)
                                          + "\", oczekiwany format RRRR-MM-DD");
        }
        return Transakcja(*dataTransakcji, Kwota::zTekstu(kwota), std::move(kategoria), opis);
    }

} // namespace budzet