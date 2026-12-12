# Wygenerowane z pomocą: Claude – główna konfiguracja CMake, sprawdzona ręcznie
cmake_minimum_required(VERSION 3.24)

# Ustawienie biblioteki uruchomieniowej MSVC (niżej) obowiązuje też w zależnościach z FetchContent
set(CMAKE_POLICY_DEFAULT_CMP0091 NEW)

project(BudzetDomowy
        VERSION 0.1.0
        DESCRIPTION "Budżet domowy z raportami"
        LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Statyczna biblioteka uruchomieniowa MSVC (/MT): program z paczki działa
# bez doinstalowywania Visual C++ Redistributable
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Pliki źródłowe są w UTF-8 (polskie znaki w napisach)
if(MSVC)
    add_compile_options(/utf-8)
endif()

add_subdirectory(core)
add_subdirectory(app)

option(BUDZET_BUDUJ_TESTY "Buduj testy jednostkowe" ON)

if(BUDZET_BUDUJ_TESTY)
    enable_testing()
    add_subdirectory(tests)
endif()