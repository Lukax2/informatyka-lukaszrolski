ŁUKASZ ROLSKI - INFORMATYKA 2

# Temat projektu to Arkanoid w C++

- Wybrałem pomysł gry, którą robiliśmy na zajęciach projektowych, w języku C++ oraz biblioteki graficznej SFML.

## Zasady gry
- Menu głowne posiada 4 opcje: Start, Wczytaj grę, Ostatnie Wyniki, Wyjście.
- Gracz steruję paletką która jest umieszczona w dolnej części ekranu przyciskami A/D lub strzałkami
- Piłka odbija się od paletki oraz bloków.
- Każdy z bloczków ma 1-3HP(odroznienie kolorem), po każdym HIT przez piłkę traci -1HP, aż do zniknięcia klocka (kiedy HP = 0)
- Zbicie wszystkich bloczków kończy poziom
- Piłka która spadnie w doł (Brak trafienia paletką) kończy gre //Planuje Dodanie 2 Serduszek na każde podejście 


## Model

| Klasa         | Co robi                                                  |
|---------------|----------------------------------------------------------|
| `paletka`     | Pozycja i ruch paletki                                   |
| `Pilka`       | Pozycja, ruch i odbicia piłki                            |
| `Klocek`      | HP, trafienie, zniszczenie klocka                        |
| `Kolizje`     | Kolizje piłki z paletką i klockami                       |
| `Gra`         | Reguły gry, wynik, koordynacja obiektów                  |
| `Menu`        | Nawigacja po menu i pozycje                              |
| `Sterowanie`  | Zbieranie inputów, zamiana klawiszy na polecenia         |
| `StanGry`     | Dane do zapisu i odczytu gry z pliku (`savegame.txt`)    |
| `Wyniki`      | Zapis i odczyt listy wyników (`wyniki.txt`)              |

## zależności klas
```main
    |-> menu
    |-> sterowanie -> StanWejscia -> gra
    |-> wyniki
    |-> gra
        |->paletka
        |->pilka
        |->vector<unique_ptr<klocek>>
        |   |-> klocekZloty
        |
        |->kolizje
        |->stanGry
     ```

## założenia

- logika gry oddzielone od rysowania i inputów z klawiatury
- Pola prywatne, publiczne tylko z potrzebnymi metodami
- Klocki w `std::vector<std::unique_ptr<Klocek>>`, zniszczone są od razu usuwane
- Różne typy klocków przez dziedziczenie i metody `virtual`

## Gameplay
- Strzałki góra/dół: wybór W menu, Enter: zatwierdzenie
- A/D lub strzałki: pruch paletką
- Esc w grze: zapis i powrót do menu
- Esc na liście wyników: powrót do menu

## Jak zbudować i uruchomić
Wymagania: kompilator C++17, SFML 3, CMake 3.22+ i Ninja (np. z MSYS2 UCRT64).

```
cmake -S . -B build -G Ninja
cmake --build build
.\arkanoid.exe
```

## Testy
Testy są w pliku `testy/testy.cpp`. Uruchomienie:

```
cmake --build build
ctest --test-dir build
```

## Plan
- [x] 1. okno,paletka i piłka
- [x] 2. odbicie piłki od paletki
- [x] 3. klocki i logika klocków 
- [x] 4. menu i stany (maszyna stanów)
- [x] 5. System przegrania - zapis gry do pliku
- [x] 6. odczyt zapisu /Resume gry
- [x] 7. Wynik jako SCORE + zapis i odczyt
- [x] 8. testy jednostkowe
- [x] 9. dynamiczne klocki i złoty klocek


## Update'y
- **2026-12-15** - README, wstepny model klas
- **2026-12-15** - main.cpp, paletka .h, .cpp
- **2026-12-15** - implementacja sterowania w sterowanie.h, .cpp
- **2026-12-15** - dodanie sterowania paletką w main.cpp
- **2026-12-16** - dodanie klocków i logika kolizja pilka-klocek
- **2026-12-16** - dodanie menu, implementacja menu
- **2026-12-16** - naprawnienie menu, reset gry i warunek wygranej (zbicie wszystkich klockow)
- **2026-12-16** - klasa Gra
- **2026-12-16** - zapis i odczyt stanu gry (StanGry)
- **2026-12-17** - dodanie klasy wynik
- **2026-12-17** - dodanie wyniku do zapisu gry (StanGry)
- **2026-12-17** - wynik  i lista ostatnich wyników (klasa Wyniki)
- **2026-12-18** - testy jednostkowe
- **2026-12-21** - maszyna stanów i enum Opcja w menu
- **2026-12-21** - unique_ptr w klasie Gra i KlocekZloty
- **2026-12-21** - unique_ptr w klasie Gra i KlocekZloty
- **2026-12-22** - CMake i automatyczne testy (ctest)