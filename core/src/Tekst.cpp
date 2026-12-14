#include "budzet/Tekst.hpp"

namespace budzet::tekst {

    namespace {

        bool jestBialymZnakiem(char znak) {
            return znak == ' ' || znak == '\t' || znak == '\n' || znak == '\r';
        }

    } // namespace

    std::string przytnij(std::string_view tekst) {
        while (!tekst.empty() && jestBialymZnakiem(tekst.front())) {
            tekst.remove_prefix(1);
        }
        while (!tekst.empty() && jestBialymZnakiem(tekst.back())) {
            tekst.remove_suffix(1);
        }
        return std::string(tekst);
    }

    std::size_t liczbaZnakow(std::string_view tekst) {
        // W UTF-8 bajty kontynuacji znaku wielobajtowego mają postać 10xxxxxx.
        // Liczymy tylko bajty, które rozpoczynają znak.
        std::size_t liczba = 0;
        for (const char bajt : tekst) {
            if ((static_cast<unsigned char>(bajt) & 0xC0) != 0x80) {
                ++liczba;
            }
        }
        return liczba;
    }

} // namespace budzet::tekst
