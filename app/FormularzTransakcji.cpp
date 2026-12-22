// Wygenerowane z pomocą: Claude – okno dodawania i edycji transakcji
#include "FormularzTransakcji.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <iterator>

#include <imgui.h>

#include "budzet/Daty.hpp"
#include "budzet/Wyjatki.hpp"

namespace {

constexpr const char* tytulOkna = "Transakcja";

/// Kopiuje tekst do bufora pola formularza, w razie potrzeby go obcinając.
template <std::size_t N>
void ustawTekst(std::array<char, N>& bufor, const std::string& tekst) {
    std::snprintf(bufor.data(), bufor.size(), "%s", tekst.c_str());
}

std::string nazwaZRodzajem(const budzet::Kategoria& kategoria) {
    const char* rodzaj =
        kategoria.rodzaj() == budzet::RodzajOperacji::Przychod ? "przychód" : "wydatek";
    return kategoria.nazwa() + " (" + rodzaj + ")";
}

} // namespace

void FormularzTransakcji::otworzDoDodania() {
    const std::chrono::year_month_day dzisiaj{
        std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now())};
    edytowana_.reset();
    ustawTekst(data_, budzet::daty::doTekstu(dzisiaj));
    ustawTekst(kwota_, "");
    ustawTekst(opis_, "");
    indeksKategorii_ = 0;
    blad_.clear();
    doOtwarcia_ = true;
}

void FormularzTransakcji::otworzDoEdycji(const budzet::WpisEwidencji& wpis,
                                          const budzet::Ewidencja& ewidencja) {
    const budzet::Transakcja& t = wpis.transakcja;
    edytowana_ = wpis.id;
    ustawTekst(data_, budzet::daty::doTekstu(t.data()));
    ustawTekst(kwota_, t.kwota().doTekstu());
    ustawTekst(opis_, t.opis());

    const auto& kategorie = ewidencja.kategorie();
    const auto znaleziona = std::ranges::find(kategorie, t.kategoria());
    indeksKategorii_ = znaleziona == kategorie.end()
                           ? 0
                           : static_cast<int>(std::distance(kategorie.begin(), znaleziona));
    blad_.clear();
    doOtwarcia_ = true;
}

bool FormularzTransakcji::rysuj(budzet::Ewidencja& ewidencja) {
    if (doOtwarcia_) {
        ImGui::OpenPopup(tytulOkna);
        doOtwarcia_ = false;
    }

    // Okienko pojawia się na środku ekranu.
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing,
                            ImVec2(0.5f, 0.5f));
    if (!ImGui::BeginPopupModal(tytulOkna, nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        return false;
    }

    ImGui::TextUnformatted(edytowana_ ? "Edycja transakcji" : "Nowa transakcja");
    ImGui::Separator();

    const auto& kategorie = ewidencja.kategorie();
    if (kategorie.empty()) {
        ImGui::TextUnformatted("Najpierw dodaj przynajmniej jedną kategorię.");
        if (ImGui::Button("Zamknij")) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
        return false;
    }
    indeksKategorii_ = std::clamp(indeksKategorii_, 0, static_cast<int>(kategorie.size()) - 1);

    ImGui::SetNextItemWidth(300.0f);
    ImGui::InputTextWithHint("Data", "RRRR-MM-DD", data_.data(), data_.size());

    ImGui::SetNextItemWidth(300.0f);
    ImGui::InputTextWithHint("Kwota [zł]", "np. 45,99", kwota_.data(), kwota_.size());

    // Lista rozwijana kategorii.
    const std::string wybrana = nazwaZRodzajem(kategorie[static_cast<std::size_t>(indeksKategorii_)]);
    ImGui::SetNextItemWidth(300.0f);
    if (ImGui::BeginCombo("Kategoria", wybrana.c_str())) {
        for (int i = 0; i < static_cast<int>(kategorie.size()); ++i) {
            const bool zaznaczona = i == indeksKategorii_;
            const std::string etykieta = nazwaZRodzajem(kategorie[static_cast<std::size_t>(i)]);
            if (ImGui::Selectable(etykieta.c_str(), zaznaczona)) {
                indeksKategorii_ = i;
            }
            if (zaznaczona) {
                ImGui::SetItemDefaultFocus();
            }
        }
        ImGui::EndCombo();
    }

    ImGui::SetNextItemWidth(300.0f);
    ImGui::InputTextWithHint("Opis", "opcjonalnie", opis_.data(), opis_.size());

    if (!blad_.empty()) {
        ImGui::Spacing();
        ImGui::TextColored(ImVec4(0.95f, 0.45f, 0.45f, 1.0f), "%s", blad_.c_str());
    }

    ImGui::Spacing();
    bool zapisano = false;
    if (ImGui::Button("Zapisz", ImVec2(120.0f, 0.0f))) {
        zapisano = zatwierdz(ewidencja);
        if (zapisano) {
            ImGui::CloseCurrentPopup();
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Anuluj", ImVec2(120.0f, 0.0f))) {
        ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
    return zapisano;
}

bool FormularzTransakcji::zatwierdz(budzet::Ewidencja& ewidencja) {
    try {
        const budzet::Kategoria& kategoria =
            ewidencja.kategorie()[static_cast<std::size_t>(indeksKategorii_)];
        const budzet::Transakcja transakcja =
            budzet::Transakcja::zTekstu(data_.data(), kwota_.data(), kategoria, opis_.data());

        if (edytowana_) {
            ewidencja.zastapTransakcje(*edytowana_, transakcja);
        } else {
            ewidencja.dodajTransakcje(transakcja);
        }
        return true;
    } catch (const budzet::BladBudzetu& e) {
        // Komunikat z klas domenowych, np. „Kwota transakcji musi być większa od zera”.
        blad_ = e.what();
        return false;
    }
}
