// Wygenerowane z pomocą: Claude – kategorie dodawane przy pierwszym uruchomieniu
#pragma once

#include "budzet/Ewidencja.hpp"

/// Dodaje do ewidencji podstawowe kategorie przychodów i wydatków. Wywoływana przy
/// pierwszym uruchomieniu programu, gdy nie ma jeszcze zapisanych danych.
void dodajDomyslneKategorie(budzet::Ewidencja& ewidencja);