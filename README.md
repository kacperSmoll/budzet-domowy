# Budżet domowy z raportami

Aplikacja desktopowa w C++ z interfejsem graficznym (Dear ImGui + ImPlot) dla osób,
które chcą kontrolować swoje domowe finanse. Projekt na przedmiot Zaawansowane
Programowanie Obiektowe (AGH, AiR, 2026/2027).

> Status: wersja 0.2.0 – ewidencja transakcji w GUI, zapis danych, import wyciągów CSV.

## Funkcje
- ewidencja przychodów i wydatków w kategoriach,
- import wyciągów bankowych z plików CSV,
- miesięczne limity budżetowe z ostrzeżeniami,
- raporty miesięczne z wykresami,
- zapis danych w pliku JSON.

## Budowanie i uruchomienie
**Platforma:** Windows 10/11 x64.

**Wymagania:**
- Git,
- Visual Studio Build Tools 2022 lub 2026 z obciążeniem „Programowanie aplikacji klasycznych w C++”,
- CMake 3.24 lub nowszy (dołączony do Build Tools).
- Karta graficzna lub sterownik obsługujący OpenGL 3.0 (każdy współczesny komputer z Windows)

Biblioteki zewnętrzne (GoogleTest, GLFW, Dear ImGui) są pobierane automatycznie przy pierwszej konfiguracji (wymaga internetu).

W **x64 Native Tools Command Prompt for VS** (lub Developer PowerShell for VS), w katalogu projektu:

```
cmake -S . -B build
cmake --build build --config Release
```

Uruchomienie zbudowanego programu:

```
build\app\Release\BudzetDomowy.exe
```

Program otwiera okno z interfejsem graficznym.
Dane są zapisywane automatycznie po każdej zmianie w pliku `%APPDATA%\BudzetDomowy\dane.json`.
Przy pierwszym uruchomieniu program tworzy zestaw domyślnych kategorii.

## Import wyciągu bankowego

Przycisk **Importuj wyciąg** wczytuje operacje z pliku CSV. Obsługiwany format ogólny
(kodowanie UTF-8, separator `;`):

```
data;kwota;opis
2026-12-05;-45,99;Biedronka
2026-12-10;5 200,00;Wynagrodzenie
```

Kwota ujemna oznacza wydatek, dodatnia – wpływ. Przed importem program pokazuje podgląd
i pozwala wybrać kategorie dla wpływów i wydatków. Przykładowy plik: `data/przyklad-wyciagu.csv`
(dołączony też do paczki wydania).

## Pobranie gotowego programu

Gotowe paczki znajdują się w zakładce **Releases** repozytorium, jako pliki
`budzet-domowy-vX.Y.Z-windows-x64.zip`. Wystarczy rozpakować archiwum i uruchomić
`BudzetDomowy.exe`. Program nie wymaga instalacji ani dodatkowych bibliotek.

## Wydania

Pipeline wydania (`.github/workflows/release.yml`) uruchamia się po wypchnięciu tagu
w formacie `vX.Y.Z`. Buduje projekt, uruchamia testy, pakuje program do archiwum .zip
z numerem wersji w nazwie i publikuje je jako GitHub Release.

## Testy

Po zbudowaniu projektu wszystkie testy uruchamia jedno polecenie:

```
ctest --test-dir build -C Release --output-on-failure
```

Testy uruchamiają się też automatycznie w GitHub Actions przy każdym pushu do gałęzi `main`.

## Architektura i diagram klas
_Do uzupełnienia._

## Mapa koncepcji obiektowych
| Koncepcja | Klasy i pliki | Uzasadnienie |
|---|---|---|
| Hermetyzacja | `Kwota`, `Kategoria`, `Transakcja`, `Ewidencja` (`core/include/budzet/`, `core/src/`) | dane są w prywatnych polach; `Kwota` tworzy się tylko przez `zGroszy()` i `zTekstu()`, konstruktory `Kategoria` i `Transakcja` odrzucają niepoprawne dane, a `Ewidencja` udostępnia dane tylko do odczytu i zmienia je wyłącznie metodami, które pilnują spójności (unikalne kategorie, istniejąca kategoria transakcji) |
| Kompozycja | `Transakcja`, `Ewidencja` (`core/include/budzet/Transakcja.hpp`, `Ewidencja.hpp`) | transakcja składa się z obiektów `Kwota` i `Kategoria`; ewidencja zawiera kolekcje kategorii i transakcji i zarządza nimi |
| Dziedziczenie | `BladBudzetu` → `NieprawidlowaKwota`, `NieprawidlowaKategoria`, `NieprawidlowaTransakcja`, `BladEwidencji`, `BladDanych`, `BladImportu` (`core/include/budzet/Wyjatki.hpp`); `RepozytoriumDanych` → `RepozytoriumJSON`; `ImporterWyciagu` → `ImporterOgolny` | klasy pochodne wyjątków określają rodzaj błędu (`BladImportu` dodatkowo przechowuje numer wiersza), a wspólna baza pozwala obsłużyć wszystkie błędy jednym blokiem `catch`; klasy repozytorium i importera realizują interfejsy |
| Obsługa błędów | `Wyjatki.hpp` oraz konstruktory i metody klas domenowych | własne wyjątki z opisem błędu zgłaszane konsekwentnie przy każdej próbie utworzenia obiektu z niepoprawnych danych lub wykonania niedozwolonej operacji |
| Abstrakcja | `RepozytoriumDanych` (`core/include/budzet/RepozytoriumDanych.hpp`), `ImporterWyciagu` (`core/include/budzet/ImporterWyciagu.hpp`) | interfejsy z czysto wirtualnymi metodami; reszta programu nie zależy od formatu pliku z danymi ani od formatu wyciągu banku, a nowy format wymaga tylko nowej klasy pochodnej |
| Polimorfizm | `OknoGlowne` (`app/OknoGlowne.*`) korzysta z `RepozytoriumDanych&`; `OknoImportu` (`app/OknoImportu.*`) przechowuje formaty jako `std::vector<std::unique_ptr<ImporterWyciagu>>` | wywołania `zapisz()`, `wczytaj()`, `importuj()` i `nazwa()` idą przez interfejs, a wykonuje się kod konkretnej klasy (`RepozytoriumJSON`, `ImporterOgolny`); nowy format pliku lub banku nie wymaga zmian w GUI |

## Biblioteki zewnętrzne

| Biblioteka | Wersja | Licencja | Do czego |
|---|---|---|---|
| [Dear ImGui](https://github.com/ocornut/imgui) | 1.91.6 | MIT | interfejs graficzny |
| [GLFW](https://www.glfw.org/) | 3.4 | zlib | okno systemowe, obsługa myszy i klawiatury |
| [GoogleTest](https://github.com/google/googletest) | 1.17.0 | BSD-3-Clause | testy jednostkowe |
| [nlohmann/json](https://github.com/nlohmann/json) | 3.12.0 | MIT | zapis i odczyt danych w formacie JSON |

## Rejestr użycia LLM
| Plik / fragment | Narzędzie | Do czego użyto i jak zweryfikowano |
|---|---|---|
| `.gitignore` | Claude | wygenerowany plik; sprawdzony ręcznie pod kątem CLion i MSVC |
| `README.md`, `AI.md` | Claude | wygenerowana treść dokumentacji; README poprawione ręcznie, polecenia przetestowane |
| `CMakeLists.txt`, `core/CMakeLists.txt`, `tests/CMakeLists.txt` | Claude | wygenerowana konfiguracja CMake i GoogleTest; sprawdzona budowaniem w CLion i w terminalu (MSVC) oraz w CI |
| `core/include/budzet/Wersja.hpp`, `core/src/Wersja.cpp` | Claude | wygenerowana funkcja `wersjaProgramu()`; sprawdzona testami |
| `tests/TestWersja.cpp` | Claude | wygenerowany test kontrolny; sprawdzony uruchomieniem lokalnie i w CI |
| `.github/workflows/ci.yml` | Claude | wygenerowany pipeline CI; sprawdzony zielonym przebiegiem na GitHub Actions |
| `app/CMakeLists.txt`, `app/main.cpp` | Claude | wygenerowany tymczasowy program konsolowy; sprawdzony uruchomieniem |
| `CMakeLists.txt`, `tests/CMakeLists.txt` – statyczna biblioteka uruchomieniowa MSVC | Claude | wygenerowana zmiana konfiguracji; sprawdzona budowaniem, testami i `dumpbin /dependents` |
| `.github/workflows/release.yml` | Claude | wygenerowany pipeline wydania; sprawdzony próbnym wydaniem |
| `core/include/budzet/Wyjatki.hpp` | Claude | wygenerowana hierarchia wyjątków; sprawdzona testami |
| `core/include/budzet/Kwota.hpp`, `core/src/Kwota.cpp` | Claude | wygenerowana klasa `Kwota`; sprawdzona 26 testami jednostkowymi |
| `tests/TestKwota.cpp` | Claude | wygenerowane testy, w tym przypadki brzegowe i błędne dane; sprawdzone uruchomieniem lokalnie i w CI |
| `core/include/budzet/Tekst.hpp`, `core/src/Tekst.cpp`, `tests/TestTekst.cpp` | Claude | wygenerowane funkcje pomocnicze i testy; sprawdzone uruchomieniem testów |
| `core/include/budzet/Kategoria.hpp`, `core/src/Kategoria.cpp`, `tests/TestKategoria.cpp` | Claude | wygenerowana klasa i testy; sprawdzone uruchomieniem testów |
| `core/include/budzet/Transakcja.hpp`, `core/src/Transakcja.cpp`, `tests/TestTransakcja.cpp` | Claude | wygenerowana klasa i testy; sprawdzone uruchomieniem testów |
| `core/include/budzet/Ewidencja.hpp`, `core/src/Ewidencja.cpp`, `tests/TestEwidencja.cpp` | Claude | wygenerowana klasa i testy; sprawdzone uruchomieniem 19 testów |
| `core/include/budzet/Wyjatki.hpp` – `NieprawidlowaKategoria`, `NieprawidlowaTransakcja`, `BladEwidencji` | Claude | wygenerowane klasy wyjątków; sprawdzone testami |
| `core/include/budzet/Daty.hpp`, `core/src/Daty.cpp`, `tests/TestDaty.cpp` | Claude | wygenerowane funkcje i testy; sprawdzone uruchomieniem testów |
| `app/CMakeLists.txt`, `app/main.cpp` – okno GUI | Claude | wygenerowana konfiguracja bibliotek GUI i kod okna; sprawdzone budowaniem, uruchomieniem programu i `dumpbin /dependents` |
| `app/DanePrzykladowe.hpp`, `app/DanePrzykladowe.cpp` | Claude | wygenerowane przykładowe dane (tymczasowe); sprawdzone uruchomieniem programu |
| `app/OknoGlowne.hpp`, `app/OknoGlowne.cpp`, zmiany w `app/main.cpp` | Claude | wygenerowany ekran z tabelą transakcji; sprawdzony ręcznie (przełączanie miesięcy, miesiąc bez transakcji, kolory kwot) |
| `core/.../Daty.hpp`, `core/src/Daty.cpp` – `zTekstu()` | Claude | wygenerowana funkcja i 4 testy; sprawdzone uruchomieniem testów |
| `core/include/budzet/RepozytoriumDanych.hpp`, `RepozytoriumJSON.hpp`, `core/src/RepozytoriumJSON.cpp`, wyjątek `BladDanych` | Claude | wygenerowany interfejs, klasa i wyjątek; sprawdzone 16 testami |
| `tests/TestRepozytoriumJSON.cpp` | Claude | wygenerowane testy, w tym uszkodzone i niepoprawne pliki; sprawdzone uruchomieniem lokalnie i w CI |
| `Transakcja::zTekstu()` i 5 testów w `tests/TestTransakcja.cpp` | Claude | wygenerowana metoda i testy; sprawdzone uruchomieniem testów |
| `app/FormularzTransakcji.hpp`, `app/FormularzTransakcji.cpp`, `app/DomyslneKategorie.*`, zmiany w `app/OknoGlowne.*` i `app/main.cpp` | Claude | wygenerowany formularz, usuwanie z potwierdzeniem, wczytywanie i zapis danych; sprawdzone ręcznie (dodawanie, edycja, usuwanie, błędne dane, ponowne uruchomienie, uszkodzony plik) |
| `core/include/budzet/CSV.hpp`, `core/src/CSV.cpp`, `tests/TestCSV.cpp` | Claude | wygenerowana funkcja i 8 testów; sprawdzone uruchomieniem testów |
| `core/include/budzet/ImporterWyciagu.hpp`, `core/src/ImporterWyciagu.cpp`, `tests/TestImporterWyciagu.cpp`, wyjątek `BladImportu` | Claude | wygenerowany interfejs, funkcja, wyjątek i 5 testów; sprawdzone uruchomieniem testów |
| `core/include/budzet/ImporterOgolny.hpp`, `core/src/ImporterOgolny.cpp`, `tests/TestImporterOgolny.cpp`, `data/przyklad-wyciagu.csv` | Claude | wygenerowana klasa, 14 testów i przykładowy plik; sprawdzone uruchomieniem testów |
| `app/OknoImportu.hpp`, `app/OknoImportu.cpp`, `app/WyborPliku.hpp`, `app/WyborPliku.cpp`, zmiany w `app/OknoGlowne.*` i `app/CMakeLists.txt` | Claude | wygenerowane okno importu i wybór pliku; sprawdzone ręcznie (import przykładowego pliku, plik z błędem, ponowne uruchomienie) |
| `.github/workflows/release.yml` – przykładowy plik w paczce | Claude | wygenerowana zmiana; do sprawdzenia przy najbliższym wydaniu |