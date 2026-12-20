# projekt_informatyka_2026_27
Autor: Mateusz Mysza nr. 208829
Laboratorium informatyki 2026/27
Temat projektu: Prosta gra typu Arcanoid zaimplementowana w języku C++ z wykorzystaniem biblioteki SFML 3

Opis:
Prosta gra typu Arkanoid napisana w C++ z użyciem biblioteki graficznej SFML 3. Gracz steruje paletką i odbija piłkę, która zbija bloki. Gra ma menu główne oraz zapis i wczytywanie stanu gry z pliku.

Sterowane:
STRZAŁKA GÓRA/DÓŁ - poruszanie się po menu gry
ENTER - zatwierdzenie wyboru
A/STRZŁKA W LEWO - rucz paletki w lewo
D/STRZAŁKA W PRAWO - ruch paletki w prawo
F5 - zapis stanu gry
ESC - wyjście do menu

Opcje wyboru w menu:
NOWA GRA - start nowej gry
WCZYTAJ GRE - wczytanie ostatniego zapisu gry (plik zapis.txt)
WYJŚCIE - zamknięcie programu

Zasady gry:
Zadaniem gracza jest zbicie wsszystkich bloków z planszy. Różne kolory bloków korespondują z odpowiadającymi im ilościami punktów życia (ilości potrzebnych do zbicia danego bloku uderzeń piłki) 
BLOK CZERWONY - 1 punkt życia 
BLOK ŻÓŁTY - 2 punkty życia
BLOK NIEBIESKI - 3 punkty życia

Co 10 klatek w konsoli wypisywne są współrzędne piłki i jej składowe prędkośći. Ponadto wyświetlae sa odpowiednie komunikaty przy uderzeniu ściany/bloku, zapisie gry i nietrafieniu paltką w piłke. 

Struktura programu:

Paletka.h - klasa Paletka
Pozycja, rozmiar i ruch paletki, pilnowanie krawedzi okna, rysowanie.
 
Pilka.h - klasa Pilka
Pozycja i predkosc pilki, ruch, odbicia od scian i od paletki, rysowanie.
 
Stone.h, Stone.cpp - klasa Stone
Pojedynczy blok. Dziedziczy po sf::RectangleShape. Przechowuje punkty
życia, zmienia kolor po trafieniu i zapamiętuje, czy jest zniszczony.
 
Game.h, Game.cpp - klasa Game
Logika rozgrywki: tworzy paletke, pilke i plansze blokow, obsługuje
kolizje, usuwa zniszczone bloki, rysuje gre i co 10 klatek wypisuje
w konsoli pozycje i predkość piłki.
 
GameState.h, GameState.cpp - klasa GameState i struktura BlockData
Zapamiętuje zamrożony stan gry (pozycje, predkosc, punkty  życia blokow).
Zapis do pliku i odczyt z pliku.
 
Menu.h - klasa Menu
Menu glowne: lista opcji (Nowa gra, Wczytaj gre, Wyjscie), wybór
strzałkami, rysowanie.
 
main.cpp
Tworzy okno i obiekty, obsługuje zdarzenia i przełącza stany programu
(menu / gra / wyjście).



