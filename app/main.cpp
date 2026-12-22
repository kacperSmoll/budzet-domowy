// Wygenerowane z pomocą: Claude – okno programu (GLFW + OpenGL 3 + Dear ImGui)
#include <cstdlib>
#include <filesystem>
#include <optional>
#include <string>

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "DomyslneKategorie.hpp"
#include "OknoGlowne.hpp"
#include "budzet/RepozytoriumJSON.hpp"
#include "budzet/Wyjatki.hpp"

namespace {

/// Wczytuje czcionkę Segoe UI z polskimi znakami. Domyślna czcionka ImGui
/// zawiera tylko znaki ASCII, więc litery takie jak "ą" czy "ż" byłyby pominięte.
void ustawCzcionke(ImGuiIO& io) {
    // Zakresy znaków: łaciński podstawowy i Latin-1, Latin Extended-A (polskie litery),
    // interpunkcja ogólna (np. półpauza "–").
    static const ImWchar zakresy[] = {0x0020, 0x00FF, 0x0100, 0x017F, 0x2000, 0x206F, 0};

    const char* sciezka = "C:\\Windows\\Fonts\\segoeui.ttf";
    if (std::filesystem::exists(sciezka)) {
        io.Fonts->AddFontFromFileTTF(sciezka, 20.0f, nullptr, zakresy);
    } else {
        io.Fonts->AddFontDefault();
    }
}

/// Ścieżka pliku z danymi: %APPDATA%\BudzetDomowy\dane.json, czyli standardowe
/// miejsce na dane programów w Windows. Gdy zmiennej APPDATA nie ma, plik
/// powstaje w bieżącym katalogu.
std::filesystem::path sciezkaPlikuDanych() {
#ifdef _WIN32
    // Wersja "szeroka" (wchar_t) poprawnie obsługuje polskie znaki w nazwie użytkownika.
    wchar_t* appdata = nullptr;
    std::size_t dlugosc = 0;
    if (_wdupenv_s(&appdata, &dlugosc, L"APPDATA") == 0 && appdata != nullptr) {
        const std::filesystem::path katalog(appdata);
        std::free(appdata);
        return katalog / "BudzetDomowy" / "dane.json";
    }
#endif
    return "dane.json";
}

} // namespace

int main() {
    if (!glfwInit()) {
        return 1;
    }

    // OpenGL 3.0 i GLSL 1.30 – konfiguracja z przykładów Dear ImGui dla Windows.
    const char* wersjaGlsl = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    GLFWwindow* okno = glfwCreateWindow(1100, 700, "Budżet domowy", nullptr, nullptr);
    if (okno == nullptr) {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(okno);
    glfwSwapInterval(1); // synchronizacja z odświeżaniem ekranu

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr; // nie zapisuj pliku imgui.ini z układem okien
    ustawCzcionke(io);
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(okno, true);
    ImGui_ImplOpenGL3_Init(wersjaGlsl);

    // Wczytanie danych. Przy pierwszym uruchomieniu pliku jeszcze nie ma,
    // więc zaczynamy od pustej ewidencji z domyślnymi kategoriami.
    budzet::RepozytoriumJSON repozytorium(sciezkaPlikuDanych());
    budzet::Ewidencja ewidencja;
    std::optional<std::string> bladWczytywania;
    try {
        ewidencja = repozytorium.wczytaj();
        if (ewidencja.kategorie().empty()) {
            dodajDomyslneKategorie(ewidencja);
        }
    } catch (const budzet::BladDanych& e) {
        bladWczytywania = e.what();
    }

    // Ewidencja i repozytorium muszą istnieć tak długo jak ekran, który z nich korzysta.
    OknoGlowne oknoGlowne(ewidencja, repozytorium, bladWczytywania);

    // Pętla główna: obsługa zdarzeń, zbudowanie interfejsu, narysowanie klatki.
    while (!glfwWindowShouldClose(okno)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        oknoGlowne.rysuj();

        ImGui::Render();
        int szerokosc = 0;
        int wysokosc = 0;
        glfwGetFramebufferSize(okno, &szerokosc, &wysokosc);
        glViewport(0, 0, szerokosc, wysokosc);
        glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(okno);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(okno);
    glfwTerminate();
    return 0;
}