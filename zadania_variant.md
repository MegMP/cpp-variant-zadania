# `std::variant` – zadania laboratoryjne

**Standard:** C++17  
**CMake:** ≥ 3.12  
**Materiały:** [`materialy_variant.md`](../materialy_variant.md)

| Folder      | Poziom         | Temat                                                  |
| ----------- | -------------- | ------------------------------------------------------ |
| `zadanie_1` | Najprostsze #1 | Wartość konfiguracji (`index`, `get_if`)                  |
| `zadanie_2` | Najprostsze #2 | Wartość i `std::visit` (lambda generyczna)             |
| `zadanie_3` | Konkretne      | Figury geometryczne (`get_if`)                         |
| `zadanie_4` | Praktyczne #1  | Wynik albo błąd (parsowanie liczb)                     |
| `zadanie_5` | Praktyczne #2  | Zamek na kod (maszyna stanów)                          |

## Jak pracować

Każdy folder zawiera `CMakeLists.txt` i `main.cpp`. Typy (struktury i aliasy `std::variant`) definiujesz sam w miejscu opisanym w zadaniu, zaraz po `#include`; dopóki ich nie ma, szkielet się nie kompiluje. Uzupełniasz ciała funkcji opisanych poniżej (w szkielecie zwracają wartość zastępczą). Kodu w sekcji `Testy - NIE MODYFIKUJ` nie zmieniaj. Zadanie jest zrobione, gdy program wypisuje `Wynik: N/N`.

```bash
cd zadanie_1
cmake -S . -B build
cmake --build build
./build/zadanie_1          # Windows: .\build\Debug\zadanie_1.exe
```

---

## Zadanie 1 – Wartość konfiguracji

Opcja konfiguracji może być liczbą całkowitą, rzeczywistą albo napisem.

**Typ do zdefiniowania:** `Wartosc` jako `std::variant<int, double, std::string>`.

Uzupełnij podstawowe operacje na takim wariancie.

- **(a)** `nazwa_typu`: zwróć `"int"`, `"double"` albo `"string"` według numeru aktywnej alternatywy z `index()`.
- **(b)** `dlugosc_napisu`: zwróć długość napisu, a gdy aktywny jest inny typ, zwróć `-1`. Użyj `std::get_if` (przyjmuje **wskaźnik** na wariant).

**Oczekiwane wyjście:**

```text
[OK]   nazwa_typu: int, double, string
[OK]   dlugosc_napisu("text") = 4
[OK]   dlugosc_napisu(5) = -1 (nie napis)
Wynik: 3/3
```

---

## Zadanie 2 – Wartość i `std::visit`

`std::visit` wywołuje podaną funkcję z wartością, która jest aktualnie w wariancie. Jeśli ten sam kod pasuje do wszystkich typów, wystarczy jedna lambda generyczna, czyli lambda z parametrem `auto`, np. `[](const auto& x) { ... }`.

**Typy do zdefiniowania:** `Wartosc` jako `std::variant<int, double, std::string>` oraz `Liczba` jako `std::variant<int, double>`.

- **(a)** `jako_tekst`: zwróć wartość zapisaną jako tekst (`5` → `"5"`, `2.5` → `"2.5"`, `"text"` → `"text"`). Użyj `std::visit` z lambdą generyczną, w której wpiszesz `x` do `std::ostringstream` i zwrócisz `.str()`.
- **(b)** `podwojona`: zwróć liczbę pomnożoną przez 2 jako `double` (`21` → `42.0`). Użyj `std::visit` z lambdą generyczną `[](auto x) { ... }`.

**Oczekiwane wyjście:**

```text
[OK]   jako_tekst(5) = "5"
[OK]   jako_tekst(2.5) = "2.5"
[OK]   jako_tekst("text") = "text"
[OK]   podwojona(21) = 42
[OK]   podwojona(1.25) = 2.5
Wynik: 5/5
```

---

## Zadanie 3 – Figury geometryczne

**Typy do zdefiniowania** (struktury z polami typu `double`, w tej kolejności):

- `Kolo { r }`: promień,
- `Prostokat { a, b }`: długości boków,
- `Trojkat { a, b, c }`: długości trzech boków,
- `Ksztalt`: `std::variant<Kolo, Prostokat, Trojkat>`.

Każda funkcja sprawdza przez `std::get_if`, która figura jest aktywna, i liczy według jej wzoru.

- **(a)** `pole`: pole figury. Trójkąt liczysz wzorem Herona: `p = (a+b+c)/2`, `pole = sqrt(p(p-a)(p-b)(p-c))`.
- **(b)** `obwod`: obwód figury.
- **(c)** `nazwa`: `"kolo"`, `"prostokat"` albo `"trojkat"` (według `index()`).
- **(d)** `skaluj`: figura tego samego rodzaju z wszystkimi wymiarami pomnożonymi przez `wspolczynnik`.
- **(e)** `najwieksza`: nazwa figury o największym polu. Dla pustego wektora `""`. Użyj `std::max_element` z komparatorem porównującym `pole()`.

**Oczekiwane wyjście:**

```text
[OK]   pole: kolo, prostokat, trojkat 3-4-5
[OK]   obwod: kolo, prostokat, trojkat
[OK]   nazwa figury
[OK]   skaluj prostokat x2: ten sam rodzaj, pole x4
[OK]   skaluj trojkat x0.5: pole 1.5
[OK]   najwieksza: prostokat (12)
[OK]   najwieksza: kolo r=3
[OK]   pusty wektor -> ""
Wynik: 8/8
```

---

## Zadanie 4 – Wynik albo błąd

Zamiast wyjątków i kodów błędów funkcje zwracają albo liczbę, albo błąd z komunikatem.

**Typy do zdefiniowania:**

- `Blad`: struktura z jednym polem `std::string komunikat`,
- `Wynik`: `std::variant<int, Blad>`.

- **(a)** `parsuj`: zamień tekst na `int` przez `std::from_chars` (`<charconv>`). Błędy:
  - pusty napis → `Blad{"pusty napis"}`,
  - nie cały tekst jest liczbą (`"abc"`, `"12x"`, `"+5"`) → `Blad{"to nie liczba"}`,
  - liczba poza zakresem `int` → `Blad{"poza zakresem"}`.
- **(b)** `dodaj`: suma dwóch liczb zapisanych tekstem. Jeśli któraś nie daje się sparsować, zwróć błąd pierwszej z nich (najpierw sprawdzasz `a`, potem `b`).
- **(c)** `ile_bledow(wyniki)`: zlicz, ile elementów wektora to błąd (`Blad`), a ile liczba. Przejdź po wektorze pętlą i dla każdego wyniku sprawdź `std::holds_alternative<Blad>(w)`. Przykład: dla wyników `10`, błąd, `5`, błąd zwróć `2`.
- **(d)** `suma_poprawnych(wyniki)`: dodaj do siebie tylko te elementy wektora, które są liczbą, a błędy pomiń. Dla każdego wyniku wywołaj `std::get_if<int>(&w)`: zwraca wskaźnik na liczbę, a gdy w wyniku jest błąd, zwraca `nullptr`. Przykład: dla wyników `10`, błąd, `5`, błąd zwróć `15`.

**Oczekiwane wyjście:**

```text
[OK]   parsuj("42") = 42
[OK]   parsuj("-7") = -7
[OK]   parsuj("") -> pusty napis
[OK]   parsuj("abc") -> to nie liczba
[OK]   parsuj("12x") -> to nie liczba
[OK]   parsuj("99999999999") -> poza zakresem
[OK]   dodaj("2", "3") = 5
[OK]   dodaj("2", "x") -> blad drugiego
[OK]   dodaj("", "x") -> blad pierwszego
[OK]   ile_bledow = 2
[OK]   suma_poprawnych = 15
[OK]   pusty wektor -> 0 i 0
Wynik: 12/12
```

---

## Zadanie 5 – Zamek na kod (maszyna stanów)

Zamek do drzwi jest zawsze w jednym z trzech stanów (każdy to osobna struktura):

- `Zablokowane{proby}`: drzwi zamknięte, `proby` to liczba dotychczasowych błędnych kodów,
- `Odblokowane{pozostale}`: drzwi otwarte, `pozostale` osób może jeszcze wejść,
- `Alarm`: zbyt wiele błędnych kodów.

Do zamka dochodzą zdarzenia: `Wpisz{kod}` (ktoś wpisał kod), `Wejdz` (ktoś wszedł) i `Reset`. Stałe `POPRAWNY_KOD`, `MAKS_PROB` i `WEJSCIA_PO_KODZIE` są w pliku.

**Typy do zdefiniowania:**

- `Zablokowane` z polem `int proby` (domyślnie 0),
- `Odblokowane` z polem `int pozostale`,
- `Alarm` (pusta struktura),
- `Wpisz` z polem `std::string kod`,
- `Wejdz` i `Reset` (puste struktury),
- `Stan`: `std::variant<Zablokowane, Odblokowane, Alarm>`,
- `Zdarzenie`: `std::variant<Wpisz, Wejdz, Reset>`.

- **(a)** `nastepny(stan, zdarzenie)`: zwróć stan zamka po jednym zdarzeniu. Zasady w tabeli:

  | Stan teraz | Zdarzenie | Nowy stan |
  | --- | --- | --- |
  | `Zablokowane` | `Wpisz` z poprawnym kodem | `Odblokowane{WEJSCIA_PO_KODZIE}` |
  | `Zablokowane` | `Wpisz` ze złym kodem | `Zablokowane{proby + 1}`, ale jeśli to była `MAKS_PROB`-ta błędna próba, to `Alarm` |
  | `Odblokowane` | `Wejdz` | `Odblokowane{pozostale - 1}`, ale gdy `pozostale` było 1 (nikt już nie może wejść), to `Zablokowane{}` |
  | `Alarm` | `Reset` | `Zablokowane{}` |
  | każda inna para | | ten sam stan, bez zmian |

  Jak to napisać: najpierw sprawdź stan, np. `if (const auto* s = std::get_if<Zablokowane>(&stan))`, a w środku sprawdź zdarzenie, np. `if (const auto* z = std::get_if<Wpisz>(&zdarzenie))`. Wskaźniki `s` i `z` dają dostęp do pól (`s->proby`, `z->kod`). Na końcu funkcji zwróć `stan` (przypadek „bez zmian”).
- **(b)** `czy_alarm`: `true`, gdy aktywny jest stan `Alarm`.

**Oczekiwane wyjście:**

```text
[OK]   zly kod: zablokowane, proby 1
[OK]   zly kod: zablokowane, proby 2
[OK]   trzeci zly kod -> alarm
[OK]   dobry kod: odblokowane, 2 wejscia
[OK]   wejscie: zostalo 1
[OK]   ostatnie wejscie -> zablokowane, proby 0
[OK]   zdarzenia niepasujace do stanu nic nie zmieniaja
[OK]   alarm ignoruje kod i wejscie
[OK]   reset w alarmie -> zablokowane
Wynik: 9/9
```
