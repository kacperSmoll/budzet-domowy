# Wygenerowane z pomocą: Claude – konfiguracja biblioteki core, sprawdzona ręcznie
include(FetchContent)

# nlohmann/json: odczyt i zapis plików JSON (biblioteka tylko z nagłówków)
FetchContent_Declare(
        json
        URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(json)

add_library(budzet_core
        src/Wersja.cpp
        src/Kwota.cpp
        src/Tekst.cpp
        src/Kategoria.cpp
        src/Transakcja.cpp
        src/Ewidencja.cpp
        src/Daty.cpp
        src/RepozytoriumJSON.cpp
        src/CSV.cpp
        src/ImporterWyciagu.cpp
        src/ImporterOgolny.cpp
)

target_include_directories(budzet_core PUBLIC include)

# Biblioteka JSON jest używana tylko wewnątrz core (w plikach .cpp), stąd PRIVATE
target_link_libraries(budzet_core PRIVATE nlohmann_json::nlohmann_json)

# Numer wersji z project() w głównym CMakeLists.txt
target_compile_definitions(budzet_core PRIVATE BUDZET_WERSJA="${PROJECT_VERSION}")

if(MSVC)
    target_compile_options(budzet_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(budzet_core PRIVATE -Wall -Wextra -Wpedantic)
endif()