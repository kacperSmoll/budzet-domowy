// Wygenerowane z pomocą: Claude – systemowe okno wyboru pliku
#pragma once

#include <filesystem>
#include <optional>

/// Otwiera systemowe okno Windows „Otwórz plik” z filtrem plików CSV.
/// Zwraca wybraną ścieżkę albo std::nullopt, gdy użytkownik anulował wybór
/// (na innych systemach niż Windows zawsze std::nullopt).
std::optional<std::filesystem::path> wybierzPlikCSV();