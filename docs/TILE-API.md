# OSV-GUI/1 · Panel V-Bus dla ZX Spectrum 128K

Brama przechowuje układ, ikony, tekst i stan panelu dla jednej sesji. ZX wyświetla obraz, zbiera klawisze, rysuje ramkę FastLine i lokalnie obsługuje BRIGHT oraz AY. Widoki bez zegara czekają na klawisz lokalnie. Pulpit HOME odświeża czas z komputera z bramą.

## Uruchomienie

Zainstaluj OS V i bramę z tego samego wydania. Po połączeniu wpisz `VGUI`. Poniższe API Pythona jest przeznaczone dla kodu bramy. Punkt wejścia znajdziesz w `Registry.dispatch` w pliku `svc2.py`, w gałęzi polecenia `GUI`. Standardowy pulpit to `TilePanel` z `tile_gui.py`. Żeby uruchomić własny panel podczas pracy nad bramą, zaimportuj swoją klasę w tej gałęzi i zwróć `self.open_gui(Mixer())`. Utwórz nową instancję przy każdym otwarciu.

## Przykład

Poniższy panel ustawia wartość demonstracyjną w swojej instancji. Strzałkami przechodzisz między kontrolkami. FIRE na suwaku rozpoczyna i kończy edycję, B przywraca poprzednią wartość. RESET wymaga potwierdzenia.

```python
from tile_api import Panel
from tile_art import CYAN, GOLD

class Mixer(Panel):
    def __init__(self):
        self.level = 6
        super().__init__()

    def home(self):
        self.art.masthead('MIXER', 'LEVEL %02d' % self.level)
        self.art.label(16, 49, 'OUTPUT LEVEL')
        self.slider('level', 2, 8, 28, self.level, 1, 16, vertical=False)
        self.button('reset', 'RESET', 2, 12, 12, 3, GOLD)
        self.bar(CYAN, ('help', 'HELP'), ('apply', 'APPLY'))

    def change(self, action, value):
        if action == 'level':
            self.level = value
        else:
            super().change(action, value)

    def action(self, action):
        if action == 'help':
            self.message('LEVEL', 'FIRE / LEFT OR RIGHT / FIRE', 'B TO CANCEL', kind='help')
        elif action == 'reset':
            self.ask('reset_level', 'RESET LEVEL?', 'RESTORE THE DEFAULT LEVEL.')
        elif action == 'apply':
            self.message('MIXER', 'LEVEL %02d' % self.level)
        else:
            return super().action(action)

    def confirmed(self, command):
        if command == 'reset_level':
            self.level = 6
            self.layout('home', 'level')
        else:
            return super().confirmed(command)
```

## Zasady dla widoków

- Współrzędne kontrolek są w polach 8×8. Wiersze 0–21 są przeznaczone na treść, 22–23 na pasek. Metody `art.box`, `art.label` i `art.icon` używają pikseli. Metoda `art.colour` używa pól atrybutów.
- W każdym widoku wywołaj `bar(akcent, pierwsza, druga)`. Każda akcja to para identyfikatora i etykiety lub `None`. Skrajne miejsca są stałe. Po lewej BACK, po prawej JOY lub GRID. W środku są dwie akcje kontekstowe. Dla niebieskiego lub czerwonego tła używaj etykiet do 9 znaków, dla innych do 11.
- `add(id,x,y,w,h,ink)` rejestruje obszar własnej grafiki. `button(id,opis,x,y,w,h,ink,solid)` również ją rysuje. Identyfikatory muszą być unikalne, a pola rozłączne. Nie używaj identyfikatorów wbudowanych akcji back, joy, more, ok, yes, no.
- `slider(id,x,y,długość,start,widoczne,razem,vertical=True)` zajmuje jedną kolumnę albo wiersz. Minimum 3 pola długości. Wartość od zera do razem minus widoczne. `change` otrzymuje także wartość przywróconą podczas anulowania. Trwałe zmiany wykonuj po zatwierdzeniu.
- `push(nazwa,wybór)` otwiera metodę widoku i zapamiętuje poprzedni wybór. `layout(nazwa,wybór)` odświeża stronę. `back()` wraca do zapamiętanego widoku lub pyta o wyjście.
- `message(tytuł,*linie,kind=...)` obsługuje info, help, warning i error. Powyżej 10 wierszy dodaje suwak. `ask(id,tytuł,*linie)` zaczyna od NO. Tylko YES wywołuje `confirmed(id)`. Zamknij poprzedni dialog przed otwarciem kolejnego.
- `action` może zwrócić parę `('K', b'MAP LONDON')` z propozycją polecenia albo `('T', b'DONE')` z komunikatem końcowym. Oba wymagają 1–48 drukowalnych bajtów ASCII. Przy K użytkownik edytuje polecenie i uruchamia je Enterem. Przydział uprawnień pozostaje w bramie.
- Brama wywołuje `reply()` przy otwarciu i `reply(klawisz)` przy zdarzeniach. Nowy widok może otrzymać pełny SCR lub łatę VP2. Zachowaj ostatni obraz w instancji panelu. Wyjście spacją i podgląd H są lokalne na ZX.

## Otwieranie aplikacji

Standardowy pulpit korzysta z `TilePanel.launch`. Najpierw sprawdza aktualny katalog, uprawnienia i argumenty. Odpowiedź tekstowa otwiera okno. Dla aplikacji interaktywnej brama przygotowuje pierwszy ekran i zapamiętuje właściciela pulpitu. Sygnały `G` i `V` są wewnętrzne. Po zatwierdzeniu FIRE panel pakuje je jako K z treścią GUI i znacznikiem G2 albo V2 w bajtach 20–21 ścieżki VP2. ZX sprawdza rodzaj klawisza i wybiera jedną ze stałych operacji `U GUI GO` albo `L @GUI`. Treść dowolnego K nie jest wykonywana automatycznie.

Pierwsza klatka jest przeznaczona wyłącznie dla następnego zgodnego żądania. Powrót przez `U GUI` wznawia właściciela, przebudowuje listę usług i przesyła pełny SCR. Rozpoczynaj nowe widoki przez `push`, używaj `layout` do zmiany zaznaczenia i przewijania. W ten sposób powrót nie prowadzi przez wszystkie kroki edycji. Panel zapamiętuje stan w sesji. Trwały profil `desktop.json` zawiera wyłącznie przypięcia, motyw i wyciszenie.

## Pamięć i efekty

Po czterech taktach bez ruchu VGUI próbuje zabezpieczyć obraz terminala w dwóch wolnych stronach po 4 KiB. Jeżeli to się uda, przygotowuje drugi wariant BRIGHT i przełącza ekrany 5 i 7. Przy braku odpowiednich stron przełącza BRIGHT zaznaczenia na jednym ekranie. Po klawiszu zwalnia rezerwację przed kolejną transakcją. `FX OFF` wyłącza efekty. `SOUND OFF` wycisza dźwięk.

W 24-bajtowym polu ścieżki VP2 po zerze kończącym tekst bajty 4–7 zawierają okresy tonów A i B, bajty 8–10 są wyzerowane, bajt 11 określa szczyt obwiedni. Z80 obniża poziom co 20 ms o trzy stopnie. Ruch korzysta tylko z kanału A. Przy mocniejszych akcentach kanał B zaczyna sześć stopni ciszej. Szum jest wyłączony. Bajty 12–15 oraz 16–19 opisują poprzednią i bieżącą ramkę jako x, y, szerokość i wysokość. ZX sprawdza granice, sam ustawia mikser i głośność. Zachowaj te pola dla renderera.

Na pulpicie HOME, w katalogu, w RECENT i na karcie usługi bajt 20 ścieżki ma wartość 192. Przy FX ON po tylu taktach bez klawisza ZX zwalnia strony i wysyła ciche zdarzenie `~`. Pulpit reaguje na zmianę stanu usługi lub zegara. Wyłączony kafel zachowuje atrybut 7 i pokazuje OFF. W trakcie regulacji suwaka odświeżanie czeka na zakończenie edycji. Wartość zero pozostawia oczekiwanie lokalne. Ta sama pozycja w odpowiedzi K należy do znacznika uruchomienia.

### Pole IPv4

Panel może otworzyć klawiaturę numeryczną przez `edit_ip('peer', seed)` dla adresu ZX albo `edit_ip('ssh', seed)` dla klienta SSH. Widok `ip_pad` przyjmuje cyfry bez mapowania ich na Sinclair 1 po naciśnięciu K. Po wyjściu z pola przywraca się mapowanie 6–0. W obu trybach obowiązuje walidacja IPv4 przed przekazaniem adresu do odpowiedniej usługi.

### Pola tekstowe od 3.0.4

W pulpicie wywołaj `self.input_text('FILE NAME', initial, 24, apply_name)`. Funkcja `apply_name(text)` dostaje napis po zatwierdzeniu. Zweryfikuj go w kontekście pola. Wróć przez `layout` do właściwego widoku. Samo wpisanie tekstu niczego nie wykonuje.

K na klawiaturze ekranowej uruchamia bezpośredni odczyt. W widoku `keyboard` flaga 0x80 w bajcie 21 ścieżki ramki VP2 oznacza dosłowne klawisze. ZX wysyła `@<znak>` tą samą drogą co w trybie tekstowym. Poza polem odbiornik pomija takie pakiety. Enter (13) zatwierdza, BREAK (27) wznawia obsługę padem. W starszym kliencie K pozwala wrócić na pad. Pola adresów IPv4 zachowują własną klawiaturę numeryczną.
