// Wygenerowane z pomocą: Claude – klasa Kwota
#include "budzet/Kwota.hpp"

#include "budzet/Wyjatki.hpp"

namespace budzet {

namespace {

// Maksymalna liczba cyfr części złotowej: ok. 10 bilionów zł wystarczy
// w budżecie domowym i chroni przed przepełnieniem typu int64_t.
constexpr int maksCyfrZlotych = 13;

bool jestCyfra(char znak) {
    return znak >= '0' && znak <= '9';
}

[[noreturn]] void zglosBlad(std::string_view tekst, const std::string& powod) {
    throw NieprawidlowaKwota("Nieprawidłowa kwota \"" + std::string(tekst) + "\": " + powod);
}

std::string_view bezSpacjiNaKoncach(std::string_view tekst) {
    while (!tekst.empty() && tekst.front() == ' ') {
        tekst.remove_prefix(1);
    }
    while (!tekst.empty() && tekst.back() == ' ') {
        tekst.remove_suffix(1);
    }
    return tekst;
}

} // namespace

Kwota Kwota::zGroszy(std::int64_t grosze) noexcept {
    return Kwota(grosze);
}

Kwota Kwota::zTekstu(std::string_view tekst) {
    std::string_view reszta = bezSpacjiNaKoncach(tekst);
    if (reszta.empty()) {
        zglosBlad(tekst, "pusty tekst");
    }

    const bool ujemna = reszta.front() == '-';
    if (ujemna) {
        reszta.remove_prefix(1);
    }

    // Część złotowa: cyfry, między którymi mogą stać spacje (separator tysięcy).
    std::int64_t zlote = 0;
    int cyfryZlotych = 0;
    bool ostatniaBylaSpacja = false;
    std::size_t i = 0;
    for (; i < reszta.size(); ++i) {
        const char znak = reszta[i];
        if (jestCyfra(znak)) {
            if (++cyfryZlotych > maksCyfrZlotych) {
                zglosBlad(tekst, "za duża wartość");
            }
            zlote = zlote * 10 + (znak - '0');
            ostatniaBylaSpacja = false;
        } else if (znak == ' ' && cyfryZlotych > 0) {
            ostatniaBylaSpacja = true;
        } else {
            break;
        }
    }
    if (cyfryZlotych == 0) {
        zglosBlad(tekst, "brak cyfr przed separatorem dziesiętnym");
    }
    if (ostatniaBylaSpacja) {
        zglosBlad(tekst, "spacja przed separatorem dziesiętnym");
    }

    // Część groszowa (opcjonalna): separator i 1–2 cyfry.
    std::int64_t grosze = 0;
    if (i < reszta.size()) {
        const char separator = reszta[i];
        if (separator != ',' && separator != '.') {
            zglosBlad(tekst, "niedozwolony znak");
        }
        int cyfryGroszy = 0;
        for (++i; i < reszta.size(); ++i) {
            if (!jestCyfra(reszta[i])) {
                zglosBlad(tekst, "niedozwolony znak w części groszowej");
            }
            if (++cyfryGroszy > 2) {
                zglosBlad(tekst, "więcej niż 2 cyfry po separatorze");
            }
            grosze = grosze * 10 + (reszta[i] - '0');
        }
        if (cyfryGroszy == 0) {
            zglosBlad(tekst, "brak cyfr po separatorze");
        }
        if (cyfryGroszy == 1) {
            grosze *= 10; // "12,5" to 12 zł i 50 gr
        }
    }

    const std::int64_t wynik = zlote * 100 + grosze;
    return Kwota(ujemna ? -wynik : wynik);
}

std::string Kwota::doTekstu() const {
    const bool ujemna = grosze_ < 0;
    const std::int64_t wartosc = ujemna ? -grosze_ : grosze_;

    // Część złotowa z separatorem tysięcy co 3 cyfry, licząc od prawej.
    const std::string cyfry = std::to_string(wartosc / 100);
    std::string zlote;
    for (std::size_t i = 0; i < cyfry.size(); ++i) {
        if (i > 0 && (cyfry.size() - i) % 3 == 0) {
            zlote += ' ';
        }
        zlote += cyfry[i];
    }

    const std::int64_t grosze = wartosc % 100;
    const std::string czescGroszowa = (grosze < 10 ? "0" : "") + std::to_string(grosze);

    return (ujemna ? "-" : "") + zlote + "," + czescGroszowa;
}

Kwota& Kwota::operator+=(Kwota inna) noexcept {
    grosze_ += inna.grosze_;
    return *this;
}

Kwota& Kwota::operator-=(Kwota inna) noexcept {
    grosze_ -= inna.grosze_;
    return *this;
}

} // namespace budzet
