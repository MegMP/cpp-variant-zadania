#include <iostream>
#include <string>
#include <variant>
#include <vector>

inline constexpr const char* POPRAWNY_KOD = "1234";
inline constexpr int MAKS_PROB = 3;
inline constexpr int WEJSCIA_PO_KODZIE = 2;

Stan nastepny(const Stan& stan, const Zdarzenie& zdarzenie) {
    return stan;
}

bool czy_alarm(const Stan& stan) {
    return false;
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
bool zablokowane(const Stan& s, int proby) {
    const Zablokowane* z = std::get_if<Zablokowane>(&s);
    return z != nullptr && z->proby == proby;
}

bool odblokowane(const Stan& s, int pozostale) {
    const Odblokowane* o = std::get_if<Odblokowane>(&s);
    return o != nullptr && o->pozostale == pozostale;
}

const Zdarzenie zly = Wpisz{"0000"};
const Zdarzenie dobry = Wpisz{POPRAWNY_KOD};
const Zdarzenie wejscie = Wejdz{};
const Zdarzenie reset = Reset{};
} // namespace

int main() {
    const Stan start = Zablokowane{};

    const Stan po1 = nastepny(start, zly);
    sprawdz(zablokowane(po1, 1), "zly kod: zablokowane, proby 1");
    const Stan po2 = nastepny(po1, zly);
    sprawdz(zablokowane(po2, 2), "zly kod: zablokowane, proby 2");
    sprawdz(czy_alarm(nastepny(po2, zly)), "trzeci zly kod -> alarm");

    const Stan otwarte = nastepny(po1, dobry);
    sprawdz(odblokowane(otwarte, 2), "dobry kod: odblokowane, 2 wejscia");
    const Stan wszedl = nastepny(otwarte, wejscie);
    sprawdz(odblokowane(wszedl, 1), "wejscie: zostalo 1");
    sprawdz(zablokowane(nastepny(wszedl, wejscie), 0), "ostatnie wejscie -> zablokowane, proby 0");

    sprawdz(zablokowane(nastepny(start, wejscie), 0) && zablokowane(nastepny(po1, reset), 1),
            "zdarzenia niepasujace do stanu nic nie zmieniaja");
    sprawdz(czy_alarm(nastepny(Alarm{}, dobry)) && czy_alarm(nastepny(Alarm{}, wejscie)),
            "alarm ignoruje kod i wejscie");
    sprawdz(zablokowane(nastepny(Alarm{}, reset), 0), "reset w alarmie -> zablokowane");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
