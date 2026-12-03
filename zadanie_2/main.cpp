#include <iostream>
#include <sstream>
#include <string>
#include <variant>

std::string jako_tekst(const Wartosc& w) {
    return "?";
}

double podwojona(const Liczba& l) {
    return 0.0;
}

// ---------------------------------------------------------------------------
// Testy - NIE MODYFIKUJ
// ---------------------------------------------------------------------------
namespace {
int zaliczone = 0;
int wszystkie = 0;

void sprawdz(bool warunek, const std::string& opis) {
    ++wszystkie;
    if (warunek) {
        ++zaliczone;
    }
    std::cout << (warunek ? "[OK]   " : "[BLAD] ") << opis << '\n';
}
}

int main() {
    sprawdz(jako_tekst(5) == "5", "jako_tekst(5) = \"5\"");
    sprawdz(jako_tekst(2.5) == "2.5", "jako_tekst(2.5) = \"2.5\"");
    sprawdz(jako_tekst(std::string("text")) == "text", "jako_tekst(\"text\") = \"text\"");

    sprawdz(podwojona(Liczba{21}) == 42.0, "podwojona(21) = 42");
    sprawdz(podwojona(Liczba{1.25}) == 2.5, "podwojona(1.25) = 2.5");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
