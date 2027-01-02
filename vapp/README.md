# OS V · VAPP/1
## Game Lab na Spectrum

1. Wpisz `GAME` lub `SVC GAME`. `GAME 1`, `GAME 2` i `GAME 3` otwierają osobne projekty w profilu `VAPP USER`. Działają z lokalną bramą również bez internetu.
2. Klawiszami **Q/A** wybierz pole, **O/P** zmień wartość. Możesz zmienić model, prędkość, cel, szerokość bramki, kolor i liczbę okrążeń. **R** obraca model w podglądzie.
3. Naciśnij **T**. Wybierz bramkę klawiszami **O/P** i przesuń ją między pięcioma torami przez **Q/A**. Enter zatwierdza układ, **Z** cofa ostatnią zmianę.
4. **G** zapisuje projekt na bramie i buduje grę w plikach sesji. Naciśnij spację, wpisz polecenie z dolnego paska, zwykle `VAPP RUN1`, i naciśnij **Y** na karcie. Do pobrania własnej kopii służy karta Pliki. Po ponownym uruchomieniu bramy otwórz numer projektu i naciśnij **G**, aby odtworzyć pakiet w nowej sesji.
5. Steruj przez **O/P**, Sinclair 1 lub Kempston. Przelatuj przez turkusowe bramki albo omijaj czerwone zapory. Liczy się środek pojazdu. Po trzech błędach kończy się próba. **M** lub fire powtarza trasę, spacja kończy grę.

### Własny kod Z80

`GAME CODE` umieszcza w pustym buforze ASM prostą grę na refleks. Wpisz `ASM`, potem `LIST`. Wiersz `110 LD BC,2000` przyspieszy ruch. Wpisz `END`, potem `GAME BUILD`. Uruchom wynik przez `VAPP CODE1` i **Y**. Naciśnij **M**, gdy turkusowy znacznik znajdzie się nad żółtym. Zielona ramka oznacza trafienie. Spacja kończy próbę.

`GAME BUILD` składa także własny program z bieżącego bufora ASM. Zapisuje kolejne pliki CODE z rozszerzeniami ASM i VAPP w sesji. Start pod $C000, wyjście przez RET. Zachowaj kopie przed zamknięciem bramy. Pakiet deklaruje trzy urządzenia lokalne. VGPU oblicza projekcję i oświetlenie, VMEM udostępnia 64 banki po 16 KiB i 64 KiB pamięci podręcznej na hoście, VGUI obsługuje formularze. Dane VGPU, VMEM i VGUI są prywatne dla uruchomienia gry. W SDK znajdziesz instrukcje, źródła RUN i procedurę FastLine.

## Jak powiązać własną grę z systemem

Pakiet .VAPP to pojedyncze archiwum ZIP. V-Bus sprawdza jego strukturę, pokazuje kartę aplikacji i po potwierdzeniu przesyła kod na ZX. Sama gra steruje zapisem, pobieraniem zasobów i momentem powrotu do powłoki. W czasie animacji nie działa żadne zadanie sieciowe w tle na Spectrum.

### Uruchomienie

1. Uruchom V-Bus. Wyślij plik .VAPP do sesji ZX w panelu Pliki. Możesz także włączyć Share i umieścić tam pakiet.
2. Uruchom ZX 128K z nowym obrazem OS V przez Spectranext (SPX) i sprawdź połączenie komendą `NET`. Przy wymianie wersji systemu zrestartuj ZX po zapisaniu pracy.
3. Wpisz `VAPP USER VARNA`. Profil zapamięta się na bramie. Nick ma od 1 do 12 znaków ASCII. Pierwszy jest literą lub cyfrą. Później dozwolone są także minus i podkreślenie. Domyślna nazwa to PLAYER.
4. Wpisz VAPP, aby zobaczyć listę. Komenda VAPP NAZWA otworzy kartę pliku NAZWA.VAPP. W bibliotece zobaczysz również wbudowane aplikacje włączone na bramie.
5. Q i A przesuwają wybór. P i N zmieniają stronę. ENTER otwiera kartę, I instrukcję, C okładkę, a H tabelę wyników. B cofa. Spacja zamyka bibliotekę. Na karcie Y uruchamia program.

**Uruchamiaj tylko zaufane pakiety.** Z80 wykonuje kod bez izolacji. Kontrola CRC wykrywa uszkodzenia podczas przesyłania. Nie potwierdza autorstwa ani bezpieczeństwa kodu. W grze przypisz klawisz wyjścia, na przykład X, do procedury porządkującej i RET. Zawieszony program może wymagać resetu.

### Przygotowanie paczki

Wystarczy Python 3.10 lub nowszy bez dodatkowych bibliotek. Pracuj w rozpakowanym katalogu SDK. Na Windowsie możesz używać py -3 zamiast python3. Skopiuj folder TEMPLATE pod nową nazwą lub edytuj go bezpośrednio. W VAPP.JSON wpisz tytuł, autora, wersję, własne trwałe ID i tylko potrzebne usługi.

Dla surowego pliku Z80 skompilowanego od adresu $C000 wykonaj poniższe polecenia. Rezultat trafi obok katalogu TEMPLATE.

    python3 pack.py TEMPLATE MOJA.VAPP --bin MOJA.BIN
    python3 pack.py MOJA.VAPP

Jeżeli dysponujesz już plikiem TAP z asemblera OS V, włóż go jako GAME.TAP do TEMPLATE i pomiń parametr --bin. Pakowacz nie nadpisuje istniejącego pliku. Zawartość skompilowanego programu musi być zgodna z wywołaniem pod $C000 i zakończeniem RET. Skrypt nie przerabia kodu gry. Dowolny wieloblokowy TAP z własnym loaderem wymaga przygotowania zgodnej wersji wejściowej.

| Nazwa w archiwum | Zawartość |
| --- | --- |
| VAPP.JSON | Wymagany opis do 4096 bajtów. Wzór w TEMPLATE. |
| GAME.TAP | Wymagana taśma z jednym blokiem CODE pod $C000 i standardowym wrapperem OS V. Od 1 do 16 384 bajtów kodu. |
| COVER.SCR | Opcjonalna okładka Spectrum. Dokładnie 6912 bajtów. |
| MANUAL.TXT | Opcjonalne sterowanie i instrukcja. ASCII do 8192 bajtów. |
| LEVELS, MUSIC, ASSETS | Opcjonalne katalogi zasobów. Jeden poziom katalogów i krótkie nazwy, np. LEVELS/01.BIN. |

Wewnątrz używaj wielkich liter ASCII. Zewnętrzna nazwa pliku ma do 24 znaków przed kropką. Limit to 2 MiB paczki, 64 pliki i 8 MiB po dekompresji. Każdy zasób może mieć do 2 MiB. Dozwolone metody ZIP to STORE i DEFLATE. Pakowacz pomija obce pliki źródłowe. Żaden skrypt z paczki nie jest wykonywany na komputerze.

### Integracja w asemblerze

Ładowarka używa trybu APP i automatycznie rozpoznaje zgodny blok CODE. Gra zaczyna pracę pod $C000 w banku 0 z ROM 1, IM 1 i wyłączonymi przerwaniami. Dla SDK użyj składni sjasmplus. Wstaw include po właściwym kodzie wejściowym. Poniższy fragment pokazuje odczyt pseudonimu i powrót.

```asm
    org $c000
    di
    call V_PRESENT
    ret nz
    call V_GET_USER
    ret c
    ld de,pilot
    ldir
    ret
pilot: ds 13,0
    include "vapp.inc"
```

Przed pierwszym wywołaniem sprawdź V_PRESENT. Flaga Z oznacza obecność interfejsu. W grze obsługującej również samodzielny start z taśmy przy NZ przejdź do własnego trybu offline. Przed wywołaniem API zapisz potrzebne rejestry, wykonaj DI, ustaw IM 1, ROM 1 oraz bank 0 i używaj poprawnego stosu. Nie wywołuj API z przerwania. Każde wywołanie jest synchroniczne. Najlepiej umieszczać je między etapami.

| Zakres | Umowa pamięci |
| --- | --- |
| $4000–$5AFF | Ekran podstawowy. Drugi ekran w banku 7. |
| $5B00–$5FFF | Chroniony obszar firmware’u, stosu startowego i powrotu. Bramka API pod $5D40. |
| $6000–$6015 | Nagłówek sesji. Zostaw go systemowi. |
| $6016–$7015 | V_DATA, wspólny bufor żądania i odpowiedzi. 4096 bajtów. |
| $7016–$7017 | Rezerwa CRC. Dwa bajty sumy trafiają bezpośrednio za używaną częścią bufora. |
| $7018–$BFFF | Obszar roboczy gry. Przydziel tu własny stos, jeśli potrzebujesz głębokich wywołań. |
| $C000–$FFFF | Kod startowy w banku 0. Bank 1 jest dostępny jako roboczy. |

Nie blokuj przełączania banków. Zachowaj strony SPX i banki użytkownika 3, 4, 6. Przed RET odtwórz stos, bank 0, ekran podstawowy, ROM 1, IM 1 i wykonaj DI. System przywraca banki 0 i 1 oraz $5000–$5FFF. Pozostałe zmiany nie są cofane. System korzysta z 8 stron po 4 KiB w interfejsie i pożycza 9 dodatkowych stron na czas APP. Pełne przekazanie 128 KiB w trybie FULL nie obsługuje tego kontraktu.

### Wywołania

Funkcje czytające same ustawiają zerową długość żądania. Dla zapisów i zasobów umieść dane w V_DATA, ustaw BC na ich długość, a następnie wywołaj procedurę. Po sukcesie CF jest wyzerowana, A wynosi zero, HL wskazuje V_DATA, a BC zawiera liczbę bajtów odpowiedzi. Po błędzie CF jest ustawiona. Traktuj pozostałe rejestry jako zmienne. Dane binarne nie mają końcowego zera. Liczby wielobajtowe są zapisane od najmłodszego bajtu.

| Procedura | Usługa | Dane |
| --- | --- | --- |
| V_GET_USER | profile | Odbiera pseudonim ASCII. |
| V_LOAD_SAVE | save | Odbiera ostatni zapis. Kod 3 oznacza brak zapisu. |
| V_SAVE_GAME | save | Wysyła 1–4096 bajtów stanu. Zachowaj format zgodny z własną grą. |
| V_DAILY | daily | Odbiera 4 bajty ziarna, 4 bajty najlepszego wyniku i od 0 do 4088 bajtów powtórki. |
| V_SAVE_SCORE | score oraz daily | Wysyła 4 bajty wyniku bez znaku i opcjonalnie do 4088 bajtów powtórki. Wyższy wynik wygrywa. |
| V_LOAD_LEVEL, V_LOAD_MUSIC, V_LOAD_ASSET | assets | Podaj 4 bajty pozycji w pliku i nazwę, np. MUSIC/INTRO.BIN. Pobiera do 4096 bajtów. Krótsza odpowiedź oznacza koniec. Powtórz z przesunięciem zwiększonym o liczbę odebranych bajtów. |
| V_GET_IDEA | idea | Odbiera do 140 znaków ASCII opcjonalnego wyzwania wygenerowanego wcześniej klawiszem T na karcie. T wysyła do wybranego modelu do 512 znaków instrukcji. V_GET_IDEA nie odpytuje modelu. |

Kody błędów w A wynoszą 1 dla wygasłej sesji, 2 dla wadliwej ramki lub długości, 3 dla braku danych, 4 dla usługi spoza manifestu, 5 dla błędu bazy, 255 dla błędu połączenia lub odpowiedzi. Po błędzie nie czytaj zawartości bufora. Daj graczowi możliwość ponowienia zapisu.

### Postęp, aktualizacje i duch

Zapisuj stan logiczny, np. numer etapu, współrzędne, ziarno i ekwipunek. Sprawdź długość i zakres danych przed wykorzystaniem. Brama przechowuje jeden zapis na kombinację ID, nicku i save_format w prywatnym pliku Games/vapp.sqlite3. Nową wersję dodaj pod nową nazwą, zachowując ID. Zwiększ save_format, jeśli zapis stał się niezgodny. Po zmianie wersji pliku zapis starego formatu nadal istnieje.

Wyniki należą do konkretnej zawartości paczki i daty UTC z chwili startu. Udostępniane są graczom tej samej bramy. Brama ufa wynikowi przesłanemu przez grę. Nie ma globalnego rankingu, publicznych kont ani ochrony przed fałszowaniem wyników. Pseudonim jest selektorem zapisu.

Gra sama odtwarza ducha. Symuluj przeciwnika według tych samych reguł i z tym samym ziarnem. Przy 50 klatkach na sekundę zapis jednego bajtu sterowania na klatkę wystarczy na około 81 sekund. Przy dłuższych rundach zapisuj zmiany kierunku i czas trwania. Trzymaj zapis bieżącego lotu poza V_DATA, zanim wywołasz inną funkcję.

### Urządzenia V-Bus dla programów Z80

Włącz Share w panelu i dodaj gotowy plik ORBIT.VAPP przez kartę Pliki. Na ZX wpisz VAPP ORBIT, naciśnij Y, potem Enter, aby zmienić kąt. Spacja zamyka przykład. Procedura wysyła parametr, czeka na wynik i kopiuje 2048 bajtów pod $4800. Po drodze nie zapisuje plików. Jest to test wymiany danych, bez wymogu ciągłego przesyłania klatek.

Aby zbudować przykład w katalogu SDK, potrzebujesz sjasmplus i Pythona 3. Uruchom kolejno poniższe polecenia. Na Windowsie możesz użyć py zamiast python3.

    sjasmplus --inc=. --raw=ORBIT.BIN ORBIT/MAIN.ASM
    python3 pack.py ORBIT TEST.VAPP --bin ORBIT.BIN
    python3 pack.py TEST.VAPP

W VAPP.JSON dodaj "bus" do tablicy services oraz tablicę devices z nazwami używanych urządzeń. Przykład znajduje się w ORBIT/VAPP.JSON. Obie deklaracje są wymagane razem. Wybierz 1–8 różnych nazw, łącznie do 42 znaków ze spacjami. Zwykłe programy VAPP/1 zachowują dotychczasowe API. Nowe urządzenia wymagają zaktualizowanej bramy.

Na karcie aplikacji klawisz U włącza lub wyłącza zgodę na wymianę danych z AI, LINK, CAM oraz zadeklarowanymi dodatkami SVC. Zgoda obejmuje jedno uruchomienie przez Y. Domyślnie urządzenia zewnętrzne pozostają zablokowane. Odpowiedź SYS LIST wylicza zadeklarowane i odblokowane nazwy oddzielone spacjami. Brak podłączonego źródła, modelu lub partnera może nadal uniemożliwić wykonanie operacji. Uruchamiaj zaufany kod. Nazwa pakietu ani CRC nie potwierdzają autorstwa.

Przykład WAVE pobiera 2048 współrzędnych od usługi i rysuje krzywą na ZX. W panelu Usługi dodaj sprawdzony moduł `../services/wave.py`. Wyślij `WAVE.VAPP` do sesji. Na ZX wpisz `VAPP WAVE`, potem U i Y. Kod `WAVE/MAIN.ASM` korzysta z `vdata.inc`. Ten plik dołącza również `vbus.inc` i `vapp.inc`. Szczegóły protokołu i rejestrów znajdziesz w ../docs/DATA-1.md. Po zmianie kodu zbuduj przykład z katalogu SDK.

    sjasmplus --inc=. --raw=wave.bin WAVE/MAIN.ASM
    python3 pack.py WAVE WAVE2.VAPP --bin wave.bin

### FLOW na dwóch ekranach

Prześlij do sesji `FLOW.VAPP`. Wymaga aktualnego `../services/wave.py` z metodą `LOOP`. Wpisz `VAPP FLOW`, następnie U i Y. Spacja wraca do systemu. Żeby zbudować przykład w katalogu SDK, wykonaj oba polecenia.

    sjasmplus --inc=. --inc=Flow --raw=flow.bin Flow/MAIN.ASM
    python3 pack.py Flow FLOW2.VAPP --bin flow.bin

Plik `Flow/FLOW.DAT` zawiera tablice dla Z80 i dwa paski z tekstem. Polecenie `python3 tables.py` w katalogu Flow odtwarza go z dołączonych glifów.

Domyślnie V-Bus przygotowuje 1024 rekordy po cztery bajty. Wywołania `VD_WAIT` i `VD_READ` sprawdzają kolejne strony. Po każdym udanym odczycie `VD_STAGE_PAGE` kopiuje rekordy do pamięci wskazanej w DE, sprawdzając pojemność w BC. Po sukcesie HL wskazuje kopię, a BC zawiera liczbę rekordów na tej stronie. Przy błędzie CF jest ustawione. FLOW na czas kopiowania włącza bank 7 i odkłada parametry pod adresami $E000–$EFFF za drugim ekranem. Przed każdym wywołaniem bramy przywraca bank 0. Po odebraniu danych kończy zlecenie i rysuje naprzemiennie w bankach 5 i 7. W FuseX na profilu 128K pełna pętla działa w tempie 50 kl./s.

### Porcje na żywo

Jeśli dane zmieniają się w trakcie animacji, skompiluj ten sam przykład z metodą `SURF`. Z80 prosi o następne 64 rekordy z wyprzedzeniem. Na granicy porcji czeka na synchroniczny transfer. Ta odmiana ma to samo ID i służy do porównania obu sposobów pracy.

    sjasmplus --inc=. --inc=Flow -DFLOW_STREAM --raw=stream.bin Flow/MAIN.ASM
    python3 pack.py Flow STREAM.VAPP --bin stream.bin

`vpipe.inc` dołącza `vdata.inc`. Po odebraniu jednego pełnego pakietu przez `VD_WAIT` wywołaj `VD_STAGE` z DE wskazującym bufor aplikacji i BC równym jego pojemności. CF oznacza błąd. Po sukcesie HL wskazuje kopię rekordów, a BC podaje ich liczbę. Wtedy możesz wysłać następne `VD_START`. Host pracuje równolegle z obliczeniami Z80. Zlecaj tylko dane potrzebne do dalszej pracy, korzystaj z terminu oczekiwania i wywołaj `VD_CANCEL` przy wyjściu. Po zmianie decyzji anuluj poprzednie zlecenie. Szczegóły są w ../docs/DATA-1.md.

Jeśli korzystasz tylko z prostych wywołań, na końcu źródła włącz vbus.inc. Zawiera też vapp.inc. Używaj w kodzie głównym przy DI, IM 1 i banku 0. Zawsze sprawdzaj CF i rozmiar odpowiedzi. Każda operacja to jedno synchroniczne połączenie z hostem. Zlecenia planuj poza krytyczną pętlą odświeżania.

~~~asm
        ld hl,cmd
        call VB_QUERY
        ret c
        ld a,b
        cp 1
        ret nz
        ld a,c
        or a
        ret nz
        ld de,sine
        ldir
        ret
cmd:    db "GPU SIN",0
sine:   ds 256
        include "vbus.inc"
~~~

**VB_QUERY** przyjmuje w HL adres napisu ASCII zakończonego zerem. **VB_SEND** wymaga dodatkowo w BC liczby bajtów binarnych bezpośrednio za zerem. Bufor źródłowy musi leżeć poza V_DATA. Możesz także przygotować dane w V_DATA i wywołać **VB_CALL** z całkowitym rozmiarem w BC.

Operacja VA1 numer 8 przenosi nagłówek o długości do 80 znaków, zero i dane. Całość do 4096 bajtów. Wielkie litery ASCII, pojedyncze odstępy. Po sukcesie HL wskazuje odpowiedź, BC zawiera jej długość, A=0. CF sygnalizuje błąd. A=1 oznacza wygasły bilet, 2 błędne żądanie, 3 brak danych lub urządzenia, 4 odmowę, 5 błąd wykonania, 6 zajętość. Dane odpowiedzi nie mają domyślnego terminatora. Następne wywołanie nadpisuje bufor.

| Nagłówek | Dane i wynik |
|---|---|
| SYS LIST | Nazwy urządzeń dopuszczonych na to uruchomienie. |
| CLOCK UTC | Czas UTC hosta w 20 bajtach tekstu ISO 8601. |
| DISK PUT DATA.BIN | W treści do 4000 bajtów. Do 32 nazw 8.3 na aplikację, profil i save_format w lokalnej bazie bramy. PUT pod istniejącą nazwą zastępuje dane. |
| DISK GET DATA.BIN | Zapisane bajty. DISK LIST zwraca nazwy i rozmiary w wierszach zakończonych LF. |
| GPU SIN | 256 próbek pełnego okresu od zera, amplituda 127, liczby ze znakiem. |
| GPU ROTATE 0 0 64 | Treść zawiera trójki XYZ, każda współrzędna w jednym bajcie ze znakiem. Obroty wokół X, Y, Z w tej kolejności. Pełny obrót ma 256 jednostek. Wynik w tym samym formacie, z ograniczeniem do zakresu bajtu. |
| GPU ORBIT 32 | Faza 0–255. Host liczy na CPU i zwraca 2048 bajtów pikseli w układzie jednej tercji ekranu ZX. Atrybuty ustala program. |
| AUDIO SFX 5206 | Cztery cyfry szesnastkowe określają wysokość, zmianę okresu, szum i zanik. Pierwsze dwa bajty podaj do R6 i R7 układu AY. Ustaw R1, R9 i R10 na zero. Podawaj kolejne pary do R0 i R8 co przerwanie 50 Hz. Zmienia to także mikser pozostałych kanałów. |
| CAM READ 0 | Pierwsze 4096 bajtów kadru SCR udostępnionego przez operatora w Studio. CAM READ 1 kończy ten sam kadr pozostałymi 2816 bajtami. Kamera nie włącza się z polecenia aplikacji. |
| AI ASK | W treści od 1 do 768 bajtów UTF-8. Wybrany model pracuje w tle. AI POLL zwraca 6 w trakcie, a potem jednorazowo do 512 znaków ASCII. Nie odpytuj częściej niż raz na sekundę. Do trzech zapytań w czasie uruchomienia. Zapytania mogą generować opłaty. |
| LINK SEND | W treści 1–1024 bajty. LINK RECV pobiera najstarszą wiadomość dla tego samego identyfikatora aplikacji i save_format. Kolejka odbiorcy mieści 16 wiadomości łącznie. Kod 6 oznacza przepełnienie. |
| SVC.ECHO RUN A.TXT | Własna wtyczka ECHO musi być zainstalowana i włączona. Przekaż dane po zerze. Obsługiwany wynik zawiera tekst, ekran lub jeden plik. Pierwsza odpowiedź ma do 4096 bajtów. SVC.ECHO READ 4096 zwraca kolejny fragment od podanego offsetu. Krótsza odpowiedź kończy odczyt. Kolejne RUN usuwa poprzedni wynik. |

### Protokół dla autora bramy

Wybór Y na karcie zwraca strumień V3 z 80-bajtowym nagłówkiem. Od bajtu 4 zaczyna się VA1 i 16 bajtów identyfikatora bieżącego uruchomienia. Dalsza komunikacja korzysta z TCP 23826, osobne połączenie dla każdej operacji. Żądanie składa się z VA1, identyfikatora, bajtu operacji 1–7 w kolejności tabeli, długości LE16, danych i CRC. Odpowiedź zawiera status, długość LE16, dane i CRC. Suma CRC-16/CCITT jest liczona od zera po całej ramce przed sumą i zapisywana starszym bajtem najpierw. Korzystaj z zaufanej sieci lokalnej. Identyfikator rozróżnia uruchomienia i nie zastępuje uwierzytelnienia.
