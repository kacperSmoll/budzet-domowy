// Wygenerowane z pomocą: Claude – klasa Kategoria
#include "budzet/Kategoria.hpp"

#include "budzet/Tekst.hpp"
#include "budzet/Wyjatki.hpp"

namespace budzet {

    Kategoria::Kategoria(std::string_view nazwa, RodzajOperacji rodzaj)
        : nazwa_(tekst::przytnij(nazwa)), rodzaj_(rodzaj) {
        if (nazwa_.empty()) {
            throw NieprawidlowaKategoria("Nazwa kategorii nie może być pusta");
        }
        if (tekst::liczbaZnakow(nazwa_) > maksDlugoscNazwy) {
            throw NieprawidlowaKategoria("Nazwa kategorii \"" + nazwa_ + "\" jest dłuższa niż "
                                         + std::to_string(maksDlugoscNazwy) + " znaków");
        }
    }

} // namespace budzet
