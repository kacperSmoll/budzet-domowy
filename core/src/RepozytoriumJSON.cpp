// Wygenerowane z pomocą: Claude – zapis i odczyt danych w pliku JSON
#include "budzet/RepozytoriumJSON.hpp"

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <string>
#include <system_error>
#include <utility>

#include <nlohmann/json.hpp>

#include "budzet/Daty.hpp"
#include "budzet/Wyjatki.hpp"

namespace budzet {

namespace {

using nlohmann::json;

constexpr int wersjaFormatu = 1;

/// Ścieżka jako tekst UTF-8 (do komunikatów o błędach), także dla polskich znaków.
std::string sciezkaDoTekstu(const std::filesystem::path& sciezka) {
    const std::u8string utf8 = sciezka.u8string();
    return std::string(utf8.begin(), utf8.end());
}

std::string rodzajDoTekstu(RodzajOperacji rodzaj) {
    return rodzaj == RodzajOperacji::Przychod ? "przychod" : "wydatek";
}

RodzajOperacji rodzajZTekstu(const std::string& tekst) {
    if (tekst == "przychod") {
        return RodzajOperacji::Przychod;
    }
    if (tekst == "wydatek") {
        return RodzajOperacji::Wydatek;
    }
    throw BladDanych("Nieznany rodzaj kategorii \"" + tekst + "\"");
}

json doJson(const Ewidencja& ewidencja) {
    json dane;
    dane["wersjaFormatu"] = wersjaFormatu;

    dane["kategorie"] = json::array();
    for (const Kategoria& kategoria : ewidencja.kategorie()) {
        json k;
        k["nazwa"] = kategoria.nazwa();
        k["rodzaj"] = rodzajDoTekstu(kategoria.rodzaj());
        dane["kategorie"].push_back(k);
    }

    dane["transakcje"] = json::array();
    for (const WpisEwidencji& wpis : ewidencja.wpisy()) {
        const Transakcja& transakcja = wpis.transakcja;
        json t;
        t["data"] = daty::doTekstu(transakcja.data());
        t["kwotaGrosze"] = transakcja.kwota().grosze();
        t["kategoria"] = transakcja.kategoria().nazwa();
        t["opis"] = transakcja.opis();
        dane["transakcje"].push_back(t);
    }
    return dane;
}

Ewidencja zJson(const json& dane) {
    if (dane.at("wersjaFormatu").get<int>() != wersjaFormatu) {
        throw BladDanych("Nieobsługiwana wersja formatu pliku");
    }

    Ewidencja ewidencja;
    for (const json& k : dane.at("kategorie")) {
        ewidencja.dodajKategorie(Kategoria(k.at("nazwa").get<std::string>(),
                                           rodzajZTekstu(k.at("rodzaj").get<std::string>())));
    }

    for (const json& t : dane.at("transakcje")) {
        const std::string tekstDaty = t.at("data").get<std::string>();
        const auto data = daty::zTekstu(tekstDaty);
        if (!data) {
            throw BladDanych("Nieprawidłowa data transakcji \"" + tekstDaty + "\"");
        }

        // Kategoria transakcji musi być jedną z kategorii zapisanych w pliku.
        const std::string nazwaKategorii = t.at("kategoria").get<std::string>();
        const auto& kategorie = ewidencja.kategorie();
        const auto kategoria = std::ranges::find_if(kategorie, [&](const Kategoria& k) {
            return k.nazwa() == nazwaKategorii;
        });
        if (kategoria == kategorie.end()) {
            throw BladDanych("Transakcja odwołuje się do nieznanej kategorii \"" + nazwaKategorii
                             + "\"");
        }

        ewidencja.dodajTransakcje(Transakcja(*data,
                                             Kwota::zGroszy(t.at("kwotaGrosze").get<std::int64_t>()),
                                             *kategoria, t.at("opis").get<std::string>()));
    }
    return ewidencja;
}

} // namespace

RepozytoriumJSON::RepozytoriumJSON(std::filesystem::path sciezka) : sciezka_(std::move(sciezka)) {}

Ewidencja RepozytoriumJSON::wczytaj() {
    if (!std::filesystem::exists(sciezka_)) {
        return Ewidencja{};
    }

    std::ifstream plik(sciezka_);
    if (!plik) {
        throw BladDanych("Nie można otworzyć pliku " + sciezkaDoTekstu(sciezka_));
    }

    const std::string kontekst = "Plik " + sciezkaDoTekstu(sciezka_) + " jest uszkodzony: ";
    try {
        return zJson(json::parse(plik));
    } catch (const json::exception& e) {
        // Błąd składni JSON, brak wymaganego pola albo pole złego typu.
        throw BladDanych(kontekst + e.what());
    } catch (const BladDanych& e) {
        throw BladDanych(kontekst + e.what());
    } catch (const BladBudzetu& e) {
        // Dane w pliku naruszają reguły klas domenowych (np. kwota 0, pusta nazwa).
        throw BladDanych(kontekst + e.what());
    }
}

void RepozytoriumJSON::zapisz(const Ewidencja& ewidencja) {
    std::error_code blad;
    if (sciezka_.has_parent_path()) {
        std::filesystem::create_directories(sciezka_.parent_path(), blad);
        if (blad) {
            throw BladDanych("Nie można utworzyć katalogu dla pliku " + sciezkaDoTekstu(sciezka_));
        }
    }

    std::filesystem::path tymczasowy = sciezka_;
    tymczasowy += ".tmp";
    {
        std::ofstream plik(tymczasowy, std::ios::trunc);
        plik << doJson(ewidencja).dump(2) << '\n';
        if (!plik) {
            throw BladDanych("Nie można zapisać pliku " + sciezkaDoTekstu(tymczasowy));
        }
    } // tu plik jest zamykany

    std::filesystem::rename(tymczasowy, sciezka_, blad);
    if (blad) {
        throw BladDanych("Nie można zastąpić pliku " + sciezkaDoTekstu(sciezka_));
    }
}

} // namespace budzet
