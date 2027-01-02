# OS V · SVC/2 Lab

Wersja laboratoryjna. Po uruchomieniu V-Bus wpisz NET, potem SVC LIST. NEXT pokazuje dalsze pozycje. SVC HELP ID wyświetla stan i przykład. FM, LAB FM oraz SVC FM prowadzą do tego samego Commandera. Zmiany w sekcji Moduły SVC/2 zapisują się podczas startu bramy.

## Dane dla aplikacji Z80

Od 2.0.0-dev.8 aplikacja VAPP może odczytywać rekordy w standardzie [V-Bus DATA/1](DATA-1-pl.md). EARTH udostępnia pomiary i współrzędne, a ISS pozycje stacji. Przykład własnej usługi jest w pliku [wave.py](../services/wave.py). Dołącz do aplikacji tylko potrzebne urządzenia. Na jej karcie U włącza uprawnienia, a Y rozpoczyna działanie. Komendy DATA/1 przesyła program przez bramkę VAPP.

## Discord

Połącz się przez `DISCORD` albo `SVC DISCORD`. `DISCORD DEMO` to dwa pokoje lokalne, bez wywołań HTTPS. Instrukcję bota, zgód i wymiany plików zawiera V-BUS.md w sekcji „Discord na klawiaturze Spectrum”.

Panel lokalny przekazuje przez POST /api/discord z nagłówkiem X-VBus jednorazowe `action=arm`, `trusted=true`, token bota, listę ID w polu `channels` i opcjonalne flagi logiczne `write` oraz `upload`. Wysyłka pliku wymaga obu flag. `action=close` cofa zgodę. Stan `discord` w /api/state przyjmuje off, armed, active lub demo. Identyfikatory kanałów oraz token pozostają poza odpowiedzią i ustawieniami.

Pierwsza ramka SCR z logo Discorda włącza T2. Opcjonalny znacznik DC w bajtach 18 i 19 pola ścieżki poprzedza T2 w bajtach 20 i 21. Tylko przy otwarciu panelu Z80 czeka 150 przerwań obrazu, a następnie wygasza 6 rzędów atrybutów. Brama rozpoczyna odczyt kanału przed wysłaniem logo. Po animacji zwraca pełny SCR na pierwsze odświeżenie lub klawisz. Starsze klienty T2 mogą pominąć animację.

Kolejne żądania VP2j przesyłają R lub @ i jeden kod klawisza, łącznie z 1B przy wyjściu. Odpowiedź D lub ! może mieć opcjonalną wskazówkę B2 w tym samym polu co T2, aby uruchomić pojedyncze powiadomienie AY po nadejściu wiadomości. Wcześniejsze obrazy ignorują tę wskazówkę. Wpisy z kanału trafiają do obrazu i nigdy do bufora poleceń.

## SSH

1. Użyj wydzielonej sieci albo emulatora na tym samym komputerze. Na odcinku ZX – V-Bus nie ma szyfrowania ani uwierzytelniania kryptograficznego. Sam filtr IPv4 nie chroni przed podszyciem się. Każdy z dostępem do tego łącza może zobaczyć tekst lub przejąć sesję.
2. Przygotuj na serwerze konto o minimalnych uprawnieniach. Na hoście zweryfikuj odcisk klucza serwera niezależnym kanałem, zapisz go w known_hosts i sprawdź logowanie kluczem. Wystarczy systemowy OpenSSH z domyślną tożsamością lub agentem SSH. Aplikacja pomija pliki konfiguracyjne ssh. Nie podawaj hasła, tokenu ani klucza prywatnego na Spectrum.
3. W panelu **Usługi → SSH** podaj serwer, użytkownika i port. Przycisk **Ten komputer** wstawia `127.0.0.1`. Oznacza to komputer z V-Bus. Musi na nim działać serwer SSH na podanym porcie. V-Bus sam nie uruchamia serwera ani nie otwiera portu SSH.
4. Kliknij **Zezwól raz**. Przepisz polecenie z zielonego pola na Spectrum w ciągu minuty. Użyj `SSH 127.0.0.1` dla tego komputera lub `SSH` dla zatwierdzonego serwera. Adres wpisany na ZX musi zgadzać się z adresem w panelu. Pomyłkę poprawisz w ramach tej samej zgody. Próba otwarcia połączenia zużywa zgodę.
5. Na komputerze OpenSSH działa w tle. Z80 wyświetla tekst, prowadzi kursor i przewija ekran. Spróbuj `pwd` lub `ls`. Wskaźniki TX i RX reagują na klawisze i tekst z bramy. `FX OFF` ukrywa wskaźniki i wyłącza efekty w menu. `FX ON` je przywraca.
6. Litery bez modyfikatora są małe. CAPS z literą daje wielką literę. CAPS+4 wysyła Ctrl+C, CAPS+5 wysyła Tab. CAPS+SPACE zamyka połączenie i odsłania poprzedni ekran OS V. Możesz też przerwać połączenie w panelu. Limit wynosi 5 minut bez klawisza albo około 20 sekund bez odświeżenia.

### Gdy coś nie działa

- **NO GRANT** oznacza, że brama czeka na zgodę. Sprawdź, czy `NET` wskazuje właściwą bramę i kliknij **Zezwól raz**.
- **HOST MISMATCH** oznacza różnicę w adresach. Porównaj komendę z panelem lub użyj samego `SSH`.
- **Connection refused** oznacza odrzucenie połączenia. Sprawdź, gdzie działa serwer SSH i na którym porcie nasłuchuje. Przy połączeniu z V-Bus na osobnym komputerze komenda `HOST` w OS V nadal wskazuje jego adres w sieci lokalnej.
- W razie błędu klucza hosta lub odmowy logowania zweryfikuj klucze i nazwę konta na komputerze. Każde następne logowanie wymaga nowej zgody.

Tryb znakowy mieści **64 kolumny × 28 wierszy**. Służy do krótkich poleceń, kompilacji i czytania wyników. Obsługuje drukowalne ASCII, powrót karetki, nową linię, cofnięcie, tabulację i czyszczenie. Brak pełnego VT100, kolorów ANSI i obsługi edytorów pełnoekranowych. Na powłoce uniksowej z PTY można ustawić `stty cols 64 rows 28`. Starszy tryb graficzny 48 × 18 pozostaje dostępny pod `SVC SSH` bez argumentów.

## Interfejs

OSV-SVC/2 jest katalogiem i warstwą wywołań nad VP2. Zachowuje OSV-SVC/1 do transferu plików. Moduły wbudowane w bramę mają zaufane adaptery. Wyłączanie modułu steruje dostępem do jego poleceń, nie stanowi izolacji kodu. Instalowane narzędzia plikowe pozostają w oddzielnym procesie. Uruchamiaj wyłącznie sprawdzony kod.

Lokalne GET /api/state wymaga nagłówka panelu X-VBus. Zwraca protocol oraz modules z id, kind, command, example, title, switch i status. Rodzaje TEXT, PANEL, TERM, FILES, FILE i NATIVE odróżniają tekst, widok interaktywny, terminal, katalog sesji, narzędzie plikowe i polecenie przełączające lokalny tryb ZX. NATIVE wymaga uruchomienia z promptu, SVC pokazuje właściwe polecenie. Własne narzędzie FILE dodasz według V-BUS-AGENT.md. Nazwy systemowe są zarezerwowane.

VP2U z kodem monitora i poleceniem ASCII kończy się zerem. Odpowiedź ma bajt rodzaju, długość little-endian i 24 bajty pola ścieżki. T przenosi 1–895 bajtów tekstu. ! przenosi 6912 bajtów SCR. Za terminatorem w polu ścieżki bajty o indeksach 20 i 21 określają tryb. R2 oznacza odświeżanie. W starszym T2 odpowiedź D zawiera zmiany obrazu w formacie offset LE16, długość 1–255, dane. Odpowiedź T bez znacznika kończy sesję.

### C3 · strumień znaków

`VP2UgSSH 127.0.0.1` z końcowym NUL wybiera tryb znakowy i zielony monitor. Pierwsza odpowiedź T ze znacznikiem C3 przenosi tytuł sesji. Dalej VP2j, jeden bajt parametru i R pobierają dane. Zamiast R można wysłać @ oraz jeden niezerowy kod klawisza. Odpowiedzi T/C3 mają do 192 bajtów tekstu. Sam bajt 01 oznacza brak nowych znaków. Bajty 08, 09, 0A, 0B, 0C i 0D oznaczają kolejno cofnięcie, tabulator, nowy wiersz, kasowanie do końca wiersza, wyczyszczenie ekranu tekstowego i powrót karetki. Brama filtruje sekwencje sterujące i trzyma maksymalnie 8192 bajty oczekujących znaków. Klawisz 1B rozłącza. V-Bus pobiera parametry połączenia wyłącznie z jednorazowej zgody.
