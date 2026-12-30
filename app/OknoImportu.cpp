// Wygenerowane z pomocą: Claude – okno importu wyciągu bankowego
#include "OknoImportu.hpp"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string_view>

#include <imgui.h>

#include "WyborPliku.hpp"
#include "budzet/Daty.hpp"
#include "budzet/ImporterOgolny.hpp"
#include "budzet/Wyjatki.hpp"

using budzet::Kategoria;
using budzet::PozycjaWyciagu;
using budzet::RodzajOperacji;

namespace {

constexpr const char* tytulOkna = "Import wyciągu";

const ImVec4 kolorPrzychodu{0.40f, 0.85f, 0.40f, 1.0f};
const ImVec4 kolorWydatku{0.95f, 0.45f, 0.45f, 1.0f};
const ImVec4 kolorBledu{0.95f, 0.45f, 0.45f, 1.0f};

/// Ścieżka jako tekst UTF-8 (do wyświetlenia w ImGui), także z polskimi znakami.
std::string sciezkaDoUtf8(const std::filesystem::path& sciezka) {
    const std::u8string utf8 = sciezka.u8string();
    return std::string(utf8.begin(), utf8.end());
}

/// Ścieżka z tekstu UTF-8 wpisanego w polu formularza.
std::filesystem::path sciezkaZUtf8(std::string_view tekst) {
    return std::filesystem::path(std::u8string(tekst.begin(), tekst.end()));
}

/// Indeks kategorii o podanej nazwie i rodzaju; gdy jej nie ma – pierwszej kategorii
/// tego rodzaju; gdy i takiej nie ma – -1.
int domyslnaKategoria(const std::vector<Kategoria>& kategorie, RodzajOperacji rodzaj,
                      std::string_view preferowanaNazwa) {
    int pierwsza = -1;
    for (int i = 0; i < static_cast<int>(kategorie.size()); ++i) {
        const Kategoria& k = kategorie[static_cast<std::size_t>(i)];
        if (k.rodzaj() != rodzaj) {
            continue;
        }
        if (k.nazwa() == preferowanaNazwa) {
            return i;
        }
        if (pierwsza < 0) {
            pierwsza = i;
        }
    }
    return pierwsza;
}

/// Lista rozwijana tylko z kategoriami podanego rodzaju; `indeks` wskazuje element
/// w pełnej liście kategorii ewidencji.
void wyborKategorii(const char* etykieta, const std::vector<Kategoria>& kategorie,
                    RodzajOperacji rodzaj, int& indeks) {
    const char* podglad =
        indeks >= 0 ? kategorie[static_cast<std::size_t>(indeks)].nazwa().c_str() : "(brak)";
    ImGui::SetNextItemWidth(250.0f);
    if (ImGui::BeginCombo(etykieta, podglad)) {
        for (int i = 0; i < static_cast<int>(kategorie.size()); ++i) {
            const Kategoria& k = kategorie[static_cast<std::size_t>(i)];
            if (k.rodzaj() != rodzaj) {
                continue;
            }
            if (ImGui::Selectable(k.nazwa().c_str(), i == indeks)) {
                indeks = i;
            }
        }
        ImGui::EndCombo();
    }
}

} // namespace

OknoImportu::OknoImportu() {
    importery_.push_back(std::make_unique<budzet::ImporterOgolny>());
}

void OknoImportu::otworz(const budzet::Ewidencja& ewidencja) {
    pozycje_.clear();
    wczytano_ = false;
    blad_.clear();
    const auto& kategorie = ewidencja.kategorie();
    indeksKategoriiPrzychodow_ = domyslnaKategoria(kategorie, RodzajOperacji::Przychod, "Inne przychody");
    indeksKategoriiWydatkow_ = domyslnaKategoria(kategorie, RodzajOperacji::Wydatek, "Inne wydatki");
    doOtwarcia_ = true;
}

std::optional<WynikImportu> OknoImportu::rysuj(budzet::Ewidencja& ewidencja) {
    if (doOtwarcia_) {
        ImGui::OpenPopup(tytulOkna);
        doOtwarcia_ = false;
    }

    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing,
                            ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(850.0f, 600.0f), ImGuiCond_Appearing);
    if (!ImGui::BeginPopupModal(tytulOkna)) {
        return std::nullopt;
    }

    // --- 1. Plik i format ---
    ImGui::SetNextItemWidth(500.0f);
    ImGui::InputTextWithHint("##sciezka", "ścieżka do pliku CSV", sciezka_.data(), sciezka_.size());
    ImGui::SameLine();
    if (ImGui::Button("Wybierz plik...")) {
        if (const auto wybrany = wybierzPlikCSV()) {
            std::snprintf(sciezka_.data(), sciezka_.size(), "%s", sciezkaDoUtf8(*wybrany).c_str());
        }
    }

    ImGui::SetNextItemWidth(500.0f);
    if (ImGui::BeginCombo("Format", importery_[static_cast<std::size_t>(indeksImportera_)]->nazwa().c_str())) {
        for (int i = 0; i < static_cast<int>(importery_.size()); ++i) {
            if (ImGui::Selectable(importery_[static_cast<std::size_t>(i)]->nazwa().c_str(),
                                  i == indeksImportera_)) {
                indeksImportera_ = i;
            }
        }
        ImGui::EndCombo();
    }

    if (ImGui::Button("Wczytaj plik")) {
        wczytajPlik();
    }

    if (!blad_.empty()) {
        ImGui::TextColored(kolorBledu, "%s", blad_.c_str());
    }

    // --- 2. Podgląd i kategorie ---
    std::optional<WynikImportu> wynik;
    if (wczytano_) {
        ImGui::Separator();
        rysujPodglad();

        const auto& kategorie = ewidencja.kategorie();
        ImGui::TextUnformatted("Kategorie dla importowanych operacji:");
        wyborKategorii("Wpływy", kategorie, RodzajOperacji::Przychod, indeksKategoriiPrzychodow_);
        ImGui::SameLine();
        wyborKategorii("Wydatki", kategorie, RodzajOperacji::Wydatek, indeksKategoriiWydatkow_);

        const bool moznaImportowac = !pozycje_.empty() && indeksKategoriiPrzychodow_ >= 0
                                     && indeksKategoriiWydatkow_ >= 0;
        ImGui::BeginDisabled(!moznaImportowac);
        const std::string napis = "Importuj " + std::to_string(pozycje_.size()) + " pozycji";
        if (ImGui::Button(napis.c_str())) {
            wynik = importuj(ewidencja);
            if (wynik) {
                ImGui::CloseCurrentPopup();
            }
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
    }

    if (ImGui::Button("Zamknij")) {
        ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
    return wynik;
}

void OknoImportu::wczytajPlik() {
    pozycje_.clear();
    wczytano_ = false;
    blad_.clear();

    const std::filesystem::path sciezka = sciezkaZUtf8(sciezka_.data());
    std::ifstream plik(sciezka);
    if (!plik) {
        blad_ = "Nie można otworzyć pliku.";
        return;
    }

    try {
        pozycje_ = importery_[static_cast<std::size_t>(indeksImportera_)]->importuj(plik);
        wczytano_ = true;
    } catch (const budzet::BladImportu& e) {
        blad_ = e.what(); // np. "Wiersz 7: Nieprawidłowa data ..."
    }
}

std::optional<WynikImportu> OknoImportu::importuj(budzet::Ewidencja& ewidencja) {
    try {
        const auto& kategorie = ewidencja.kategorie();
        // Najpierw zamieniamy wszystkie pozycje; jeśli któraś jest błędna, wyjątek
        // przerywa import, zanim cokolwiek trafi do ewidencji.
        const std::vector<budzet::Transakcja> transakcje = budzet::pozycjeNaTransakcje(
            pozycje_, kategorie[static_cast<std::size_t>(indeksKategoriiPrzychodow_)],
            kategorie[static_cast<std::size_t>(indeksKategoriiWydatkow_)]);

        if (transakcje.empty()) {
            blad_ = "Brak pozycji do zaimportowania (wszystkie mają kwotę zerową).";
            return std::nullopt;
        }

        for (const budzet::Transakcja& transakcja : transakcje) {
            ewidencja.dodajTransakcje(transakcja);
        }

        const auto data = transakcje.front().data();
        return WynikImportu{transakcje.size(), data.year() / data.month()};
    } catch (const budzet::BladBudzetu& e) {
        blad_ = e.what();
        return std::nullopt;
    }
}

void OknoImportu::rysujPodglad() const {
    std::size_t wplywy = 0;
    std::size_t wydatki = 0;
    for (const PozycjaWyciagu& p : pozycje_) {
        if (p.kwota.jestDodatnia()) {
            ++wplywy;
        } else if (p.kwota.jestUjemna()) {
            ++wydatki;
        }
    }
    ImGui::Text("Odczytano pozycji: %zu (wpływy: %zu, wydatki: %zu)", pozycje_.size(), wplywy, wydatki);

    const ImGuiTableFlags flagi = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg
                                  | ImGuiTableFlags_ScrollY;
    if (!ImGui::BeginTable("podglad", 3, flagi, ImVec2(0.0f, 300.0f))) {
        return;
    }
    ImGui::TableSetupScrollFreeze(0, 1);
    ImGui::TableSetupColumn("Data", ImGuiTableColumnFlags_WidthFixed, 110.0f);
    ImGui::TableSetupColumn("Opis", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn("Kwota", ImGuiTableColumnFlags_WidthFixed, 140.0f);
    ImGui::TableHeadersRow();

    for (const PozycjaWyciagu& p : pozycje_) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(budzet::daty::doTekstu(p.data).c_str());
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(p.opis.c_str());
        ImGui::TableNextColumn();
        const std::string kwota = p.kwota.doTekstu() + " zł";
        ImGui::TextColored(p.kwota.jestUjemna() ? kolorWydatku : kolorPrzychodu, "%s", kwota.c_str());
    }
    ImGui::EndTable();
}