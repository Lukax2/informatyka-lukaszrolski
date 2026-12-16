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

| Klasa         | Co robi                                         |
|---------------|-------------------------------------------------|
| `Paletka`     | Pozycja i ruch paletki                          |
| `Pilka`       | Pozycja, ruch i odbicia piłki                   |
| `Klocek`      | HP, trafienie, zniszczenie klocka               |
| `Gra`         | Reguły gry, koordynacja obiektów                |
| `Menu`        | Nawigacja po menu i pozycje                     |
| `Sterowanie`  | Zbieranie inputów, zamiana klawiszy na polecenia |
| `Kolizje`     | Kolizje piłki z paletką i klockami              |
| `StanGry`     | Zapis i odczyt stanu gry z pliku                |


## założenia

- logika gry oddzielone od rysowania i inputów z klawiatury
- Pola prywatne, publiczne tylko z potrzebnymi metodami
- Klocki w `std::vector`

## Gameplay
- x



## Plan
- [x] 1. okno,paletka i piłka
- [x] 2. odbicie piłki od paletki
- [x] 3. klocki i logika klocków 
- [x] 4. menu i stany (maszyna stanów)
- [x] 5. System przegrania - zapis gry do pliku
- [x] 6. odczyt zapisu /Resume gry
- [ ] 7. Wynik jako SCORE + zapis i odczyt
- [ ] 8. tbd.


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