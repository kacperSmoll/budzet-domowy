# Wygenerowane z pomocą: Claude – konfiguracja programu z GUI (GLFW, Dear ImGui), sprawdzona ręcznie
include(FetchContent)

# --- GLFW: okno systemowe, obsługa myszy i klawiatury ---
FetchContent_Declare(
        glfw
        URL https://github.com/glfw/glfw/archive/refs/tags/3.4.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
# Statyczna biblioteka uruchomieniowa MSVC (/MT), tak jak w reszcie projektu
set(USE_MSVC_RUNTIME_LIBRARY_DLL OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

# --- Dear ImGui: interfejs graficzny ---
# Repozytorium ImGui nie ma własnego CMakeLists.txt, więc bibliotekę budujemy sami.
FetchContent_Declare(
        imgui
        URL https://github.com/ocornut/imgui/archive/refs/tags/v1.91.6.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(imgui)

find_package(OpenGL REQUIRED)

add_library(imgui STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)
target_link_libraries(imgui PUBLIC glfw OpenGL::GL)

# --- Program ---
add_executable(budzet_app
        main.cpp
        DomyslneKategorie.cpp
        FormularzTransakcji.cpp
        OknoGlowne.cpp
        OknoImportu.cpp
        WyborPliku.cpp
)

# Nazwa pliku: BudzetDomowy.exe; program okienkowy (bez okna konsoli)
set_target_properties(budzet_app PROPERTIES
        OUTPUT_NAME "BudzetDomowy"
        WIN32_EXECUTABLE TRUE
)

target_link_libraries(budzet_app PRIVATE budzet_core imgui)
# comdlg32: biblioteka Windows z systemowym oknem wyboru pliku
if(WIN32)
    target_link_libraries(budzet_app PRIVATE comdlg32)
endif()

if(MSVC)
    target_compile_options(budzet_app PRIVATE /W4 /permissive-)
    # Program okienkowy ze zwykłą funkcją main() zamiast WinMain()
    target_link_options(budzet_app PRIVATE /ENTRY:mainCRTStartup)
else()
    target_compile_options(budzet_app PRIVATE -Wall -Wextra -Wpedantic)
endif()