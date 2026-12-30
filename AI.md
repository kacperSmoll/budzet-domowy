# Użycie narzędzi AI w projekcie

Zestawienie zgodne z zasadami przedmiotu: narzędzie, cel użycia, pliki i sposób weryfikacji.
Szczegółowy rejestr per plik znajduje się również w README.md.

| Narzędzie | Do czego | Pliki | Jak sprawdzono poprawność |
|---|---|---|---|
| Claude | szablon .gitignore | `.gitignore` | przegląd ręczny; `git status` nie pokazuje plików IDE ani katalogów budowania |
| Claude | dokumentacja | `README.md`, `AI.md` | przegląd ręczny i własne poprawki treści README; polecenia budowania i testów uruchomione lokalnie |
| Claude | konfiguracja budowania i testów | `CMakeLists.txt`, `core/CMakeLists.txt`, `tests/CMakeLists.txt` | budowanie lokalne (CLion i terminal, MSVC) i w GitHub Actions |
| Claude | funkcja wersji i test kontrolny | `core/include/budzet/Wersja.hpp`, `core/src/Wersja.cpp`, `tests/TestWersja.cpp` | uruchomienie testów lokalnie i w CI |
| Claude | pipeline CI | `.github/workflows/ci.yml` | zielony przebieg na GitHub Actions |
| Claude | tymczasowy program konsolowy | `app/CMakeLists.txt`, `app/main.cpp` | uruchomienie programu lokalnie i z paczki |
| Claude | statyczna biblioteka uruchomieniowa MSVC | `CMakeLists.txt`, `tests/CMakeLists.txt` | budowanie, testy, `dumpbin /dependents` |
| Claude | pipeline wydania | `.github/workflows/release.yml` | próbne wydanie na GitHub Actions, uruchomienie programu z pobranej paczki |
| Claude | hierarchia wyjątków i klasa Kwota | `core/include/budzet/Wyjatki.hpp`, `core/include/budzet/Kwota.hpp`, `core/src/Kwota.cpp` | 26 testów jednostkowych uruchomionych lokalnie i w CI, przegląd kodu |
| Claude | testy klasy Kwota | `tests/TestKwota.cpp` | uruchomienie lokalnie i w CI; przegląd przypadków brzegowych |
| Claude | funkcje pomocnicze, klasy Kategoria, Transakcja, Ewidencja i nowe wyjątki | `core/include/budzet/Tekst.hpp`, `Kategoria.hpp`, `Transakcja.hpp`, `Ewidencja.hpp`, `Wyjatki.hpp`, `core/src/Tekst.cpp`, `Kategoria.cpp`, `Transakcja.cpp`, `Ewidencja.cpp` | 41 testów jednostkowych uruchomionych lokalnie i w CI, przegląd kodu |
| Claude | testy | `tests/TestTekst.cpp`, `TestKategoria.cpp`, `TestTransakcja.cpp`, `TestEwidencja.cpp` | uruchomienie lokalnie i w CI; przegląd przypadków brzegowych |
| Claude | funkcje do dat | `core/include/budzet/Daty.hpp`, `core/src/Daty.cpp`, `tests/TestDaty.cpp` | testy jednostkowe uruchomione lokalnie i w CI |
| Claude | okno programu (GLFW, Dear ImGui) | `app/CMakeLists.txt`, `app/main.cpp` | budowanie lokalne i w CI, ręczne uruchomienie programu, sprawdzenie zależności `dumpbin /dependents` |
| Claude | ekran z tabelą transakcji i przykładowe dane | `app/OknoGlowne.hpp`, `app/OknoGlowne.cpp`, `app/DanePrzykladowe.hpp`, `app/DanePrzykladowe.cpp`, `app/main.cpp` | budowanie lokalne i w CI, ręczne przetestowanie ekranu |
| Claude | odczyt dat, zapis i odczyt danych w JSON, wyjątek BladDanych | `core/include/budzet/Daty.hpp`, `RepozytoriumDanych.hpp`, `RepozytoriumJSON.hpp`, `Wyjatki.hpp`, `core/src/Daty.cpp`, `RepozytoriumJSON.cpp`, `core/CMakeLists.txt` | 20 testów jednostkowych uruchomionych lokalnie i w CI, przegląd kodu |
| Claude | testy repozytorium | `tests/TestRepozytoriumJSON.cpp` | uruchomienie lokalnie i w CI |
| Claude | tworzenie transakcji z tekstu | `core/include/budzet/Transakcja.hpp`, `core/src/Transakcja.cpp`, `tests/TestTransakcja.cpp` | 5 testów jednostkowych |
| Claude | formularz transakcji, zapis i odczyt danych w GUI | `app/FormularzTransakcji.*`, `app/DomyslneKategorie.*`, `app/OknoGlowne.*`, `app/main.cpp` | budowanie lokalne i w CI, ręczne przetestowanie wszystkich operacji |
| Claude | import wyciągów CSV: parser, interfejs importera, importer formatu ogólnego, wyjątek BladImportu | `core/include/budzet/CSV.hpp`, `ImporterWyciagu.hpp`, `ImporterOgolny.hpp`, `Wyjatki.hpp`, `core/src/CSV.cpp`, `ImporterWyciagu.cpp`, `ImporterOgolny.cpp` | 27 testów jednostkowych uruchomionych lokalnie i w CI, przegląd kodu |
| Claude | testy importu i przykładowy plik | `tests/TestCSV.cpp`, `TestImporterWyciagu.cpp`, `TestImporterOgolny.cpp`, `data/przyklad-wyciagu.csv` | uruchomienie lokalnie i w CI |
| Claude | okno importu wyciągu i systemowe okno wyboru pliku | `app/OknoImportu.*`, `app/WyborPliku.*`, `app/OknoGlowne.*`, `app/CMakeLists.txt`, `.github/workflows/release.yml` | budowanie lokalne i w CI, ręczne przetestowanie importu |