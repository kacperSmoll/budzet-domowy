// Wygenerowane z pomocą: Claude – główny ekran programu
#include "OknoGlowne.hpp"

#include <string>
#include <utility>

#include <imgui.h>

#include "budzet/Daty.hpp"
#include "budzet/Wersja.hpp"
#include "budzet/Wyjatki.hpp"

using budzet::Kwota;
using budzet::WpisEwidencji;

namespace {

constexpr const char* tytulPotwierdzenia = "Usuwanie transakcji";

const ImVec4 kolorPrzychodu{0.40f, 0.85f, 0.40f, 1.0f};
const ImVec4 kolorWydatku{0.95f, 0.45f, 0.45f, 1.0f};
const ImVec4 kolorBledu{0.95f, 0.45f, 0.45f, 1.0f};

/// Kwota ze znakiem i walutą, np. "+5 200,00 zł" albo "-45,99 zł".
std::string kwotaDoWyswietlenia(Kwota wplywNaSaldo) {
    const std::string znak = wplywNaSaldo.jestDodatnia() ? "+" : "";
    return znak + wplywNaSaldo.doTekstu() + " zł";
}

/// Wyświetla tekst wyrównany do prawej krawędzi bieżącej komórki tabeli.
void tekstDoPrawej(const ImVec4& kolor, const std::string& tekst) {
    const float szerokoscTekstu = ImGui::CalcTextSize(tekst.c_str()).x;
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - szerokoscTekstu);
    ImGui::TextColored(kolor, "%s", tekst.c_str());
}

} // namespace

OknoGlowne::OknoGlowne(budzet::Ewidencja& ewidencja, budzet::RepozytoriumDanych& repozytorium,
                       std::optional<std::string> bladWczytywania)
    : ewidencja_(ewidencja), repozytorium_(repozytorium), miesiac_(biezacyMiesiac()) {
    if (bladWczytywania) {
        zapisWlaczony_ = false;
        komunikatBledu_ = std::move(*bladWczytywania)
                          + " Zapis jest wyłączony, żeby nie nadpisać pliku z danymi.";
    }
}

void OknoGlowne::rysuj() {
    // Okno ImGui wypełnia całe okno systemowe.
    const ImGuiViewport* widok = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(widok->WorkPos);
    ImGui::SetNextWindowSize(widok->WorkSize);
    ImGui::Begin("Budżet domowy", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove
                     | ImGuiWindowFlags_NoSavedSettings);

    ImGui::Text("Budżet domowy z raportami, wersja %s", budzet::wersjaProgramu().c_str());
    ImGui::Separator();
    ImGui::Spacing();

    rysujPasekNarzedzi();
    ImGui::Spacing();

    const std::vector<WpisEwidencji> wpisy = ewidencja_.wpisyZMiesiaca(miesiac_);
    if (wpisy.empty()) {
        ImGui::TextDisabled("Brak transakcji w tym miesiącu.");
    } else {
        rysujTabeleTransakcji(wpisy);
    }
    rysujStopke(wpisy.size());

    // Okienka (popupy) rysujemy poza tabelą, na poziomie głównego okna.
    if (formularz_.rysuj(ewidencja_)) {
        zapiszDane();
    }
    if (const auto wynik = oknoImportu_.rysuj(ewidencja_)) {
        zapiszDane();
        miesiac_ = wynik->miesiac; // pokaż miesiąc z zaimportowanymi transakcjami
        komunikatInfo_ = "Zaimportowano transakcji: " + std::to_string(wynik->liczbaTransakcji);
    }
    rysujPotwierdzenieUsuniecia();

    ImGui::End();
}

void OknoGlowne::rysujPasekNarzedzi() {
    if (ImGui::Button("Dodaj transakcję")) {
        formularz_.otworzDoDodania();
    }
    ImGui::SameLine();
    if (ImGui::Button("Importuj wyciąg")) {
        oknoImportu_.otworz(ewidencja_);
    }
    ImGui::SameLine();
    ImGui::TextUnformatted("   ");
    ImGui::SameLine();

    // ImGui::ArrowButton zwraca true w klatce, w której przycisk kliknięto.
    if (ImGui::ArrowButton("##poprzedniMiesiac", ImGuiDir_Left)) {
        miesiac_ -= std::chrono::months{1};
    }
    ImGui::SameLine();
    ImGui::Text("%s", budzet::daty::doTekstu(miesiac_).c_str());
    ImGui::SameLine();
    if (ImGui::ArrowButton("##nastepnyMiesiac", ImGuiDir_Right)) {
        miesiac_ += std::chrono::months{1};
    }
    ImGui::SameLine();
    if (ImGui::Button("Bieżący miesiąc")) {
        miesiac_ = biezacyMiesiac();
    }

    ImGui::SameLine();
    if (ImGui::Checkbox("Jasny motyw", &jasnyMotyw_)) {
        if (jasnyMotyw_) {
            ImGui::StyleColorsLight();
        } else {
            ImGui::StyleColorsDark();
        }
    }
}

void OknoGlowne::rysujTabeleTransakcji(const std::vector<WpisEwidencji>& wpisy) {
    const ImGuiTableFlags flagi = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg
                                  | ImGuiTableFlags_ScrollY;
    // Wysokość tabeli: całe dostępne miejsce poza trzema liniami na stopkę.
    const ImVec2 rozmiar{0.0f, -3.0f * ImGui::GetFrameHeightWithSpacing()};

    if (!ImGui::BeginTable("transakcje", 5, flagi, rozmiar)) {
        return;
    }
    ImGui::TableSetupScrollFreeze(0, 1); // nagłówek widoczny przy przewijaniu
    ImGui::TableSetupColumn("Data", ImGuiTableColumnFlags_WidthFixed, 110.0f);
    ImGui::TableSetupColumn("Kategoria", ImGuiTableColumnFlags_WidthFixed, 200.0f);
    ImGui::TableSetupColumn("Opis", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn("Kwota", ImGuiTableColumnFlags_WidthFixed, 150.0f);
    ImGui::TableSetupColumn("Akcje", ImGuiTableColumnFlags_WidthFixed, 130.0f);
    ImGui::TableHeadersRow();

    for (const WpisEwidencji& wpis : wpisy) {
        const budzet::Transakcja& t = wpis.transakcja;
        // Unikalne ID wiersza, żeby przyciski "Edytuj"/"Usuń" w różnych wierszach się nie myliły.
        ImGui::PushID(static_cast<int>(wpis.id));
        ImGui::TableNextRow();

        ImGui::TableNextColumn();
        ImGui::TextUnformatted(budzet::daty::doTekstu(t.data()).c_str());

        ImGui::TableNextColumn();
        ImGui::TextUnformatted(t.kategoria().nazwa().c_str());

        ImGui::TableNextColumn();
        ImGui::TextUnformatted(t.opis().c_str());

        ImGui::TableNextColumn();
        const Kwota wplyw = t.wplywNaSaldo();
        tekstDoPrawej(wplyw.jestDodatnia() ? kolorPrzychodu : kolorWydatku,
                      kwotaDoWyswietlenia(wplyw));

        ImGui::TableNextColumn();
        if (ImGui::SmallButton("Edytuj")) {
            formularz_.otworzDoEdycji(wpis, ewidencja_);
        }
        ImGui::SameLine();
        if (ImGui::SmallButton("Usuń")) {
            doUsuniecia_ = wpis.id;
            otworzPotwierdzenie_ = true;
        }

        ImGui::PopID();
    }

    ImGui::EndTable();
}

void OknoGlowne::rysujPotwierdzenieUsuniecia() {
    if (otworzPotwierdzenie_) {
        ImGui::OpenPopup(tytulPotwierdzenia);
        otworzPotwierdzenie_ = false;
    }

    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing,
                            ImVec2(0.5f, 0.5f));
    if (!ImGui::BeginPopupModal(tytulPotwierdzenia, nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        return;
    }

    ImGui::TextUnformatted("Czy na pewno usunąć tę transakcję?");
    ImGui::Spacing();
    if (ImGui::Button("Usuń", ImVec2(120.0f, 0.0f))) {
        if (doUsuniecia_) {
            try {
                ewidencja_.usunTransakcje(*doUsuniecia_);
                zapiszDane();
            } catch (const budzet::BladBudzetu& e) {
                komunikatBledu_ = e.what();
            }
        }
        doUsuniecia_.reset();
        ImGui::CloseCurrentPopup();
    }
    ImGui::SameLine();
    if (ImGui::Button("Anuluj", ImVec2(120.0f, 0.0f))) {
        doUsuniecia_.reset();
        ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
}

void OknoGlowne::rysujStopke(std::size_t liczbaTransakcji) {
    ImGui::Text("Liczba transakcji w miesiącu: %zu", liczbaTransakcji);
    if (!komunikatInfo_.empty()) {
        ImGui::TextColored(kolorPrzychodu, "%s", komunikatInfo_.c_str());
    }
    if (!komunikatBledu_.empty()) {
        ImGui::TextColored(kolorBledu, "%s", komunikatBledu_.c_str());
    }
}

void OknoGlowne::zapiszDane() {
    if (!zapisWlaczony_) {
        return;
    }
    try {
        repozytorium_.zapisz(ewidencja_); // wywołanie polimorficzne przez interfejs
        komunikatBledu_.clear();
    } catch (const budzet::BladDanych& e) {
        komunikatBledu_ = e.what();
    }
}

std::chrono::year_month OknoGlowne::biezacyMiesiac() {
    // Data według zegara systemowego (UTC).
    const std::chrono::year_month_day dzisiaj{
        std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now())};
    return dzisiaj.year() / dzisiaj.month();
}