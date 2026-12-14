# Wygenerowane z pomocą: Claude – konfiguracja testów (GoogleTest przez FetchContent), sprawdzona ręcznie
include(FetchContent)

FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
# GoogleTest używa tej samej, statycznej biblioteki uruchomieniowej MSVC (/MT) co projekt
set(gtest_force_shared_crt OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(budzet_testy
        TestWersja.cpp
        TestTekst.cppgit add core/include/budzet/Tekst.hpp core/src/Tekst.cpp tests/TestTekst.cpp core/CMakeLists.txt tests/CMakeLists.txt
        TestKwota.cpp
)

target_link_libraries(budzet_testy PRIVATE budzet_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(budzet_testy)