// Wygenerowane z pomocą: Claude – hierarchia wyjątków projektu
#pragma once

#include <stdexcept>
#include <string>
#include <cstddef>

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

    /// Zgłaszany przy próbie utworzenia kategorii z niepoprawną nazwą.
    class NieprawidlowaKategoria : public BladBudzetu {
    public:
        explicit NieprawidlowaKategoria(const std::string& opis) : BladBudzetu(opis) {}
    };

    /// Zgłaszany przy próbie utworzenia transakcji z niepoprawnymi danymi.
    class NieprawidlowaTransakcja : public BladBudzetu {
    public:
        explicit NieprawidlowaTransakcja(const std::string& opis) : BladBudzetu(opis) {}
    };
    
    /// Zgłaszany przy niedozwolonej operacji na ewidencji, np. dodaniu kategorii,
    /// która już istnieje, albo usunięciu transakcji o nieznanym identyfikatorze.
    class BladEwidencji : public BladBudzetu {
    public:
        explicit BladEwidencji(const std::string& opis) : BladBudzetu(opis) {}
    };

    /// Zgłaszany, gdy danych nie da się odczytać z pliku (np. plik jest uszkodzony)
    /// albo zapisać do pliku (np. brak uprawnień).
    class BladDanych : public BladBudzetu {
    public:
        explicit BladDanych(const std::string& opis) : BladBudzetu(opis) {}
    };

    /// Zgłaszany, gdy pliku z wyciągiem nie da się zaimportować. Przechowuje numer
    /// wiersza pliku, w którym wystąpił błąd (liczony od 1), żeby użytkownik mógł go znaleźć.
    class BladImportu : public BladBudzetu {
    public:
        BladImportu(std::size_t numerWiersza, const std::string& opis)
            : BladBudzetu("Wiersz " + std::to_string(numerWiersza) + ": " + opis),
              numerWiersza_(numerWiersza) {}

        std::size_t numerWiersza() const noexcept { return numerWiersza_; }

    private:
        std::size_t numerWiersza_;
    };

} // namespace budzet