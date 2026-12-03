#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <variant>
#include <vector>

constexpr double PI = 3.14159265358979323846;

double pole(const Ksztalt& k) {
    return 0.0;
}

double obwod(const Ksztalt& k) {
    return 0.0;
}

std::string nazwa(const Ksztalt& k) {
    return "?";
}

Ksztalt skaluj(const Ksztalt& k, double wspolczynnik) {
    return k;
}

std::string najwieksza(const std::vector<Ksztalt>& ksztalty) {
    return "?";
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
bool bliskie(double x, double y) { return std::abs(x - y) < 1e-9; }
} // namespace

int main() {
    const Ksztalt kolo = Kolo{2.0};
    const Ksztalt prost = Prostokat{3.0, 4.0};
    const Ksztalt trojkat = Trojkat{3.0, 4.0, 5.0};

    sprawdz(bliskie(pole(kolo), PI * 4) && bliskie(pole(prost), 12.0) && bliskie(pole(trojkat), 6.0),
            "pole: kolo, prostokat, trojkat 3-4-5");
    sprawdz(bliskie(obwod(kolo), 4 * PI) && bliskie(obwod(prost), 14.0) && bliskie(obwod(trojkat), 12.0),
            "obwod: kolo, prostokat, trojkat");
    sprawdz(nazwa(kolo) == "kolo" && nazwa(prost) == "prostokat" && nazwa(trojkat) == "trojkat",
            "nazwa figury");

    const Ksztalt duze = skaluj(prost, 2.0);
    sprawdz(std::holds_alternative<Prostokat>(duze) && bliskie(pole(duze), 48.0),
            "skaluj prostokat x2: ten sam rodzaj, pole x4");
    sprawdz(std::holds_alternative<Trojkat>(skaluj(trojkat, 0.5)) && bliskie(pole(skaluj(trojkat, 0.5)), 1.5),
            "skaluj trojkat x0.5: pole 1.5");

    sprawdz(najwieksza({prost, trojkat, Kolo{1.0}}) == "prostokat", "najwieksza: prostokat (12)");
    sprawdz(najwieksza({trojkat, Kolo{3.0}}) == "kolo", "najwieksza: kolo r=3");
    sprawdz(najwieksza({}).empty(), "pusty wektor -> \"\"");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
