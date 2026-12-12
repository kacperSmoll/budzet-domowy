// Wygenerowane z pomocą: Claude – hierarchia wyjątków projektu
#pragma once

#include <stdexcept>
#include <string>

namespace budzet {

    /// Klasa bazowa wszystkich wyjątków projektu.
    /// Pozwala złapać każdy błąd programu jednym `catch (const BladBudzetu&)`.
    class BladBudzetu : public std::runtime_error {
    public:
        explicit BladBudzetu(const std::string& opis) : std::runtime_error(opis) {}
    };

    /// Zgłaszany, gdy tekstu nie da się zamienić na kwotę (np. "abc", "12,345").
    class NieprawidlowaKwota : public BladBudzetu {
    public:
        explicit NieprawidlowaKwota(const std::string& opis) : BladBudzetu(opis) {}
    };

} // namespace budzet