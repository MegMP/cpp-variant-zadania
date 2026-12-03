#include <iostream>
#include <string>
#include <variant>

std::string nazwa_typu(const Wartosc& w) {
    return "?";
}

int dlugosc_napisu(const Wartosc& w) {
    return 0;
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
    const Wartosc a = 5;
    const Wartosc b = 2.5;
    const Wartosc c = std::string("text");

    sprawdz(nazwa_typu(a) == "int" && nazwa_typu(b) == "double" && nazwa_typu(c) == "string",
            "nazwa_typu: int, double, string");

    sprawdz(dlugosc_napisu(c) == 4, "dlugosc_napisu(\"text\") = 4");
    sprawdz(dlugosc_napisu(a) == -1, "dlugosc_napisu(5) = -1 (nie napis)");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
