# Wygenerowane z pomocą: Claude – konfiguracja programu, sprawdzona ręcznie
add_executable(budzet_app
        main.cpp
)

# Nazwa pliku wykonywalnego: BudzetDomowy.exe
set_target_properties(budzet_app PROPERTIES OUTPUT_NAME "BudzetDomowy")

target_link_libraries(budzet_app PRIVATE budzet_core)

if(MSVC)
    target_compile_options(budzet_app PRIVATE /W4 /permissive-)
else()
    target_compile_options(budzet_app PRIVATE -Wall -Wextra -Wpedantic)
endif()