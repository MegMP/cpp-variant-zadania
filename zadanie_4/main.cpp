#include <charconv>
#include <iostream>
#include <string>
#include <system_error>
#include <variant>
#include <vector>

Wynik parsuj(const std::string& tekst) {
    return Blad{"?"};
}

Wynik dodaj(const std::string& a, const std::string& b) {
    return Blad{"?"};
}

int ile_bledow(const std::vector<Wynik>& wyniki) {
    return -1;
}

int suma_poprawnych(const std::vector<Wynik>& wyniki) {
    return -1;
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

namespace {
bool jest_liczba(const Wynik& w, int oczekiwana) {
    const int* i = std::get_if<int>(&w);
    return i != nullptr && *i == oczekiwana;
}

bool jest_bledem(const Wynik& w, const std::string& komunikat) {
    const Blad* b = std::get_if<Blad>(&w);
    return b != nullptr && b->komunikat == komunikat;
}
} // namespace

int main() {
    sprawdz(jest_liczba(parsuj("42"), 42), "parsuj(\"42\") = 42");
    sprawdz(jest_liczba(parsuj("-7"), -7), "parsuj(\"-7\") = -7");
    sprawdz(jest_bledem(parsuj(""), "pusty napis"), "parsuj(\"\") -> pusty napis");
    sprawdz(jest_bledem(parsuj("abc"), "to nie liczba"), "parsuj(\"abc\") -> to nie liczba");
    sprawdz(jest_bledem(parsuj("12x"), "to nie liczba"), "parsuj(\"12x\") -> to nie liczba");
    sprawdz(jest_bledem(parsuj("99999999999"), "poza zakresem"), "parsuj(\"99999999999\") -> poza zakresem");

    sprawdz(jest_liczba(dodaj("2", "3"), 5), "dodaj(\"2\", \"3\") = 5");
    sprawdz(jest_bledem(dodaj("2", "x"), "to nie liczba"), "dodaj(\"2\", \"x\") -> blad drugiego");
    sprawdz(jest_bledem(dodaj("", "x"), "pusty napis"), "dodaj(\"\", \"x\") -> blad pierwszego");

    const std::vector<Wynik> wyniki{parsuj("10"), parsuj("x"), parsuj("5"), parsuj("")};
    sprawdz(ile_bledow(wyniki) == 2, "ile_bledow = 2");
    sprawdz(suma_poprawnych(wyniki) == 15, "suma_poprawnych = 15");
    sprawdz(ile_bledow({}) == 0 && suma_poprawnych({}) == 0, "pusty wektor -> 0 i 0");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
