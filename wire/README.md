# V-Wire · laboratorium wektorów OS V

Na ZX Spectrum 128K z działającą bramą wpisz `LAB VECTOR`, potem `VAPP WIRE` i potwierdź Y. Jeżeli nazwa jest zajęta, wpisz polecenie podane w wyniku. Spacja zwraca sterowanie do OS V. W samodzielnym TAP-ie wrócisz do BASIC-a w trybie 128K.

| Polecenie | Wynik |
| --- | --- |
| `LAB VECTOR CUBE 62` | Kostka o promieniu 62 pikseli |
| `LAB VECTOR DELTA` | Model statku |
| `LAB VECTOR ION 36` | Dwudziestościan w mniejszej skali |
| `LAB VECTOR DRAFT` | Geometria z bieżącego szkicu |
| `LAB VECTOR WIRE.TXT` | Własny model TXT w katalogu sesji DIR |

W panelu V-Bus otwórz **V-Stage → V-Wire**. Zmień geometrię, ustaw obroty i wybierz **Zbuduj i zmierz**. Wartość osi określa liczbę obrotów na 256 faz. Wartości ujemne zmieniają kierunek. Przy 25 kl./s program przechodzi o dwie fazy, zachowując prędkość ruchu. P zatrzymuje obrót, I przesuwa o krok podczas pauzy, O odwraca kierunek.

## Zbliżenie i widoczność

Wpisz `LAB VECTOR ION 36 ZOOM HIDE` i wykonaj polecenie z odpowiedzi. Samo `ZOOM` uruchamia cykl od zera do ustawionego promienia i z powrotem. Samo `HIDE` włącza nieprzezroczyste ściany. W panelu odpowiadają im dwie niezależne opcje. Bez nich program zaczyna od pełnej skali z widoczną całą siatką.

* Z przełącza automatyczną zmianę skali. Zatrzymanie skali nie zatrzymuje obrotu.
* Przytrzymaj A, by zmniejszać model, lub S, by go powiększać. Oba klawisze przełączają na ręczne sterowanie. Przy zerze znika także środkowy piksel.
* H pokazuje lub zasłania tylne krawędzie. Dostępność tej funkcji potwierdza wiersz H HIDE na ZX. P zatrzymuje ruch, I pokazuje następny krok.
* Pełny cykl skali trwa około 5,1 s. W 25 kl./s faza zwiększa się o dwa. W 50 kl./s o jeden. Z80 skaluje tylko sześć współczynników macierzy. W pliku nie ma bitmap klatek.

V-Bus wyznacza widoczne odcinki dla 256 kątów. Współrzędne miejsc przecięcia zapisuje jako ułamki długości krawędzi. Z80 oblicza ich pozycję już po zmianie skali. Taka sama maska działa przy każdym powiększeniu. Wskaźniki wielu klatek mogą prowadzić do tej samej maski.

## Własny model

Wklej poniższy tekst do pola geometrii albo zapisz jako zwykły TXT lub OBJ.

```
v -1 -1 0
v 1 -1 0
v 0 1 0
v 0 0 2
f 1 2 3
l 1 4 2
l 3 4
```

Współrzędne w wierszach v to X, Y, Z. Najpierw zdefiniuj punkty. Numery zaczynają się od 1. Łamana l łączy kolejne indeksy, f domyka obrys. Powtarzające się krawędzie zostają usunięte. Limit wynosi 64 punkty i 96 krawędzi, a o płynności decyduje ich długość i nachylenie. Program wyśrodkuje model, dopasuje rozmiar i wykona rzut ortograficzny. W trybie H ściany f zasłaniają dalsze odcinki z obu stron. Linia l nie tworzy ściany. Zamknij bryłę ścianami, również na bokach. Używaj prostych, płaskich wielokątów bez samoprzecięć. Tryb H obsługuje do 128 trójkątów po podziale ścian i zależy od miejsca na maski. Przy samych liniach lub braku miejsca dostępny jest nadal tryb siatki.

## Kod Z80

W archiwum pobranym dla modelu zbuduj przykład poleceniem `sjasmplus --nologo --raw=SCENE.BIN SCENE.ASM`. Ten wariant uruchom pod $C000 w RAM 0 jako kod do BASIC-a 128K. VAPP ma własną flagę powrotu do systemu. Kod sceny jest wyspecjalizowany do wybranego modelu. Po zmianie geometrii pobierz go jeszcze raz. Zachowaj adresy sekcji albo ponownie zbuduj tablice i kod w panelu. Procedurę linii z wire.inc możesz przenieść osobno.

### Własne odcinki

Umieść `include "wire.inc"` za swoim kodem w zapisywalnym RAM-ie ($8000–$BFFF). Używaj sjasmplus. Jedna niezagnieżdżona instancja. Kod sam zmienia argumenty. Przerwania muszą zachować rejestry i nie mogą równocześnie wywoływać rysowania.

```asm
        ; Przed wejściem bank 7 pod $C000, ULA pokazuje bank 5.
        ld a,$80           ; raz przed rysowaniem całej klatki
        call wireBank
        ld de,$3030        ; Y=48, X=48
        ld hl,$90d0        ; Y=144, X=208
        call draw
```

`wireBank` ustawia stronę zapisu, zachowuje BC, DE i HL. A=0 wybiera $4000, A=$80 wybiera $C000. Wywołanie nie zmienia portu $7FFD. `draw` przyjmuje DE=Y0:X0 i HL=Y1:X1. Niszczy AF, AF′, BC, DE i HL. Końce wliczone, także dla jednego punktu. Zapis ustawia bity, więc linie nie gaszą się w miejscu przecięcia. **Przed CALL przytnij odcinek do 0..255 i 0..191.** Szybka procedura nie sprawdza Y. Program przykładowy sprawdza obwiednię wszystkich 256 orientacji w V-Bus.

### Dwa ekrany

Renderer pracuje z banku 2. $17 na $7FFD pokazuje 5 i udostępnia 7 pod $C000. $1F pokazuje 7 i nadal udostępnia 7. Bit 5 portu pozostaje wyzerowany. Na początku ramki program kasuje tylko kwadrat zawierający cały ruch obiektu na ukrytym ekranie. Po pełnym renderze czeka na przerwanie i zamienia ekrany. Przy wyjściu odtwarza SP, IM 1, ROM 1, bank 0 i ekran 5.

V-Bus liczy tablicę macierzy 3D w formacie stałoprzecinkowym Q6. Z80 oblicza położenie każdego wierzchołka raz w ramce i współdzieli wyniki pomiędzy krawędziami. Kompilator wykorzystuje powtarzające się współrzędne, sumy i podwajanie. Dla gęstych siatek ma też krótszą procedurę opartą na różnicy kwadratów. Obraz liczy lokalnie Spectrum. Podczas animacji nie przesyła się klatek.

V-Bus bada po cztery wymagające położenia w każdym dostępnym trybie widoczności w symulatorze Z80 z opóźnieniami ULA. Raport obejmuje kasowanie, rzut i rysowanie. Pozostały czas uwzględnij przy dodawaniu muzyki, przerwań i obsługi klawiatury. Cztery próbki nie gwarantują tempa w każdym położeniu. Zmienna late zlicza przekroczenia terminu w działającym programie modulo 256.

Pamięć robocza mieści się w $8000–$BCBE. Dane chwilowe zaczynają się pod $B800, stos rośnie w dół od $BB00. Tablica IM 2 zajmuje $BB00–$BC00, wektor pod $BCBC. Pozostałe banki użytkownika pozostają dostępne. Własne procedury dodawaj poza obszarem jądra i zostaw zapas na stos.

Punktem odniesienia w testach były archiwalne procedury Alex Raider 1.1 oraz Unwinder 1995 z pliku vitamin.asm. SDK zawiera osobny generator kodu V-Wire i jego wynik.
