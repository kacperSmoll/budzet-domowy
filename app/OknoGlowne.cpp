// Wygenerowane z pomocą: Claude – główny ekran programu
#include "OknoGlowne.hpp"

#include <string>

#include <imgui.h>

#include "budzet/Daty.hpp"
#include "budzet/Wersja.hpp"

using budzet::Kwota;
using budzet::WpisEwidencji;

namespace {

const ImVec4 kolorPrzychodu{0.40f, 0.85f, 0.40f, 1.0f};
const ImVec4 kolorWydatku{0.95f, 0.45f, 0.45f, 1.0f};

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

OknoGlowne::OknoGlowne(budzet::Ewidencja& ewidencja)
    : ewidencja_(ewidencja), miesiac_(biezacyMiesiac()) {}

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

    rysujWyborMiesiaca();
    ImGui::Spacing();

    const std::vector<WpisEwidencji> wpisy = ewidencja_.wpisyZMiesiaca(miesiac_);
    if (wpisy.empty()) {
        ImGui::TextDisabled("Brak transakcji w tym miesiącu.");
    } else {
        rysujTabeleTransakcji(wpisy);
        ImGui::Text("Liczba transakcji: %zu", wpisy.size());
    }

    ImGui::End();
}

void OknoGlowne::rysujWyborMiesiaca() {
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
        // Checkbox zwraca true w klatce, w której zmieniono jego stan;
        // jasnyMotyw_ ma już wtedy nową wartość.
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
    // Wysokość tabeli: całe dostępne miejsce poza jedną linią na podsumowanie pod tabelą.
    const ImVec2 rozmiar{0.0f, -ImGui::GetFrameHeightWithSpacing()};

    if (!ImGui::BeginTable("transakcje", 4, flagi, rozmiar)) {
        return;
    }
    ImGui::TableSetupScrollFreeze(0, 1); // nagłówek widoczny przy przewijaniu
    ImGui::TableSetupColumn("Data", ImGuiTableColumnFlags_WidthFixed, 110.0f);
    ImGui::TableSetupColumn("Kategoria", ImGuiTableColumnFlags_WidthFixed, 170.0f);
    ImGui::TableSetupColumn("Opis", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn("Kwota", ImGuiTableColumnFlags_WidthFixed, 150.0f);
    ImGui::TableHeadersRow();

    for (const WpisEwidencji& wpis : wpisy) {
        const budzet::Transakcja& t = wpis.transakcja;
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
    }

    ImGui::EndTable();
}

std::chrono::year_month OknoGlowne::biezacyMiesiac() {
    // Data według zegara systemowego (UTC).
    const std::chrono::year_month_day dzisiaj{
        std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now())};
    return dzisiaj.year() / dzisiaj.month();
}
