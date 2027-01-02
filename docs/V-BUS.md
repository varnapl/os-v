# OS V · Rozruch przez Spectranet

Start here / Zacznij tutaj → START-HERE.html (EN / PL)
## Usługi i gry w OS V 3.0

`VGUI` otwiera pulpit. Nawiguj strzałkami lub QAOP, zatwierdzaj M, 0 albo FIRE. W HOME klawisz D otwiera ustawienia. Wybierz SETUP → EXIT VGUI → YES lub naciśnij T, aby zamknąć pulpit. B na ekranie HOME pyta o potwierdzenie. Wpisz ponownie `VGUI`, aby wrócić. H przełącza stronę wideo tylko do podglądu. Po aplikacji pełnoekranowej ta strona może być pusta. M wraca do VGUI.

- **SETUP → SERVICES** otwiera karty. Zmień ustawienie startowe, włącz lub wyłącz usługę. C otwiera kartę zaznaczonej usługi. SAVE VIEW zapamiętuje przypięcia, wygląd i dźwięk.
- **SETUP → UPDATES → ADD** instaluje narzędzie z katalogu hosta. Wybierz MIRROR, KICKS albo WAVE. Porównaj identyfikator pliku, zatwierdź YES. Nowa wersja pojawia się w UPDATES po udostępnieniu przez hosta. ROLL BACK przywraca poprzednią kopię.
- **PLAY → GAMES** pokazuje tytuły lokalne. Wybierz **READY ONLY** lub naciśnij F, by ograniczyć widok do gotowych gier. Ponowne F przywraca pełny katalog. Naciśnij R po uruchomieniu silnika. Obrys oznacza niedostępny tytuł. Wybierz go, żeby sprawdzić, czego brakuje. Gry lokalne wymagają prywatnych projektów i nośników. ONLINE prowadzi do katalogu sieciowego.

- **SYSTEM → VAPP** wyświetla karty zainstalowanych pakietów. F szuka po nazwie pliku lub gry, N i V zmieniają kartę, I pokazuje zawartość. R odświeża listę z zachowaniem wyboru, jeśli pakiet jest nadal dostępny. Lista zależy od plików na hoście. Gra wymagająca lokalnych danych pojawi się po ich udostępnieniu. GAME LAB jest narzędziem.
- **EDIT COPY** pozwala zmienić tytuł, podpis autora, wiersze instrukcji i okładkę z pliku SCR w sesji. W COVER obejrzyj plik SCR (6912 bajtów) i użyj APPLY TO DRAFT. W instrukcji wybierz APPLY. Dopiero SAVE COPY i potwierdzenie zapisują zmiany. Przy powrocie przez BACK pytanie o porzucenie zmian domyślnie zaznacza NO. Spacja poza trybem pisania od razu opuszcza VGUI. RESTORE cofa zmiany. Brama zachowuje zmienione pola w lokalnej bazie, osobno dla nazwy i wersji pliku. Kod, uprawnienia, zapis gry i sam plik pozostają bez zmian.
- **NETWORK** zmienia konfigurację bramy przy kolejnym starcie. ZX IP to adres klienta dopuszczonego przez V-Bus. Komenda NET w powłoce pokazuje bieżące ustawienia interfejsu. Po utracie łączności pulpit przy nieudanym żądaniu pokaże V-BUS OFF. Spacja wraca do powłoki.

### Praca bez panelu WWW

Opcja `--text` uruchamia usługi VP2 bez panelu WWW i bez nasłuchu HTTP edytora Studio. Ustawienie Studio pozostaje zapisane na następny zwykły start.

W wydaniu przenośnym zainstaluj zależności zgodnie z START-HERE. W katalogu z main.py użyj Pythona z tego samego środowiska. Wybierz jeden tryb.

- FuseX i V-Bus na jednym komputerze — `python3 main.py --text --local`
- Przykład dla zaufanej sieci — `python3 main.py --text --lan 192.168.10.20 192.168.10.22 --zx-admin`. Podmień kolejno IP hosta i IP ZX. Bez `--zx-admin` zarządzanie przez LAN pozostaje tylko do odczytu. Uprawnienie wygasa z sesją. Na Windowsie użyj python.exe z venv.
- Dodaj parametr `--offer-trusted nazwa.py` tylko dla sprawdzonego pliku usługi. Kod po zatwierdzeniu działa na hoście. ZX wybiera identyfikator z katalogu, nie przesyła plików wykonywalnych. Zatrzymaj bramę przez Ctrl+C.

### Tekstowe zarządzanie przez VP2

**SSH w podstawowym V-Bus** korzysta z klienta OpenSSH na komputerze. Na tym komputerze najpierw sprawdź klucz hosta i skonfiguruj logowanie kluczem bez interaktywnego pytania o hasło. W panelu V-Bus wybierz **Usługi → SSH** i zezwól na jedno połączenie. W trybie tekstowym użyj np. `python3 main.py --text --local --ssh-once serwer.local demo 22`, podstawiając host, użytkownika i port. Na ZX wybierz **SSH**, wpisz zatwierdzony adres IPv4 i wybierz **CONNECT** w ciągu 60 sekund od zgody. Jeżeli zgoda jest już aktywna, V-Bus podpowie jej adres. W powłoce możesz użyć `SVC SSH` lub `SVC SSH 192.168.10.8` dla zatwierdzonego IP. Klucze zostają na komputerze z V-Bus. **CAPS SHIFT + SPACE** kończy sesję. Połączenie ZX z V-Bus wymaga zaufanej sieci lokalnej.

Wpisuj na Spectrum kolejno po jednej komendzie. `SVC BUS` pokazuje pomoc. `SVC LIST` podaje stany, `NEXT` przewija wynik. `SVC BUS CATALOG` podaje usługi do dodania i aktualizacji. `SVC BUS SHOW MAP` wyświetla opcje, a `SVC BUS SET MAP 2` wybiera Londyn na czas sesji VGUI.

`SVC BUS ADD KICKS`, `SVC BUS OFF KICKS`, `SVC BUS ON KICKS`, `SVC BUS UPDATE KICKS` oraz `SVC BUS ROLLBACK KICKS` najpierw pokazują podsumowanie. Potwierdź przez `SVC BUS OK 123456`, zastępując cyfry kodem z ekranu. Kod jest jednorazowy i ważny przez minutę. `SVC BUS CANCEL` rezygnuje ze zmiany. Pełne wydanie OS V i V-Bus wymieniaj razem.

Numer wydania w panelu V-Bus powinien zgadzać się z wynikiem `VER` na ZX. Przed aktualizacją zapisz pracę i pobierz potrzebne pliki z sesji. Zakończ poprzedni V-Bus przyciskiem zasilania w panelu. Samo zamknięcie karty pozostawia program uruchomiony. Uruchom nowy pakiet i ponownie załaduj OS V z tej bramy przez TNFS. Pliki `VERSION` i `CHANGELOG.md` znajdują się obok `main.py`. Oznaczenie OSV-SVC/2 określa wersję protokołu usług.

**Na Spectrum** potrzebujesz ZX Spectrum 128K, działającego przełączania banków i interfejsu Spectranet lub zgodnego Spectranextu. Firmware musi obsługiwać TNFS, rozszerzenia BASIC-u i przydział ośmiu stron RAM po 4 KiB. Samo gniazdo sieciowe nie wystarczy.

**Na komputerze** rozpakuj cały katalog. Na Macu otwórz `Start.command`, na Windowsie `Start.cmd`. W wersji przenośnej z własnym Pythonem 3.11+ uruchom w katalogu pakietu `python3 -IBu -X utf8 main.py`. Panel otworzy się w przeglądarce. Zostaw okno terminala otwarte.

## Pierwsze uruchomienie

1. Włącz ZX z interfejsem i podłącz go do zaufanej sieci komputera. Sprawdź IP interfejsu w konfiguracji lub na liście klientów DHCP routera.
2. W panelu wybierz **ZX Spectrum**, wskaż IP komputera i wpisz IP Spectrum. Kliknij **Uruchom bramę**. Do próby na tym samym komputerze wybierz **Emulator lokalny** z emulacją Spectranetu i firmware’em.
3. Zapisz pracę na ZX. Rozruch zastępuje zawartość RAM. Przejdź do BASIC-u obsługującego polecenia z procentem. Wykonaj trzy wiersze z panelu. W przykładzie komputer ma adres 192.168.1.5, a slot 2 jest wolny. Jeśli slot jest zajęty, użyj innego wolnego numeru w obu wierszach.

```basic
%mount 2,"tnfs://192.168.1.5/"
%fs 2
%load ""
```

4. Firmware pobiera z V-Bus krótki program `boot.zx`, który wczytuje `osv.bin` przez `%aload` i uruchamia go pod adresem 24576. V-Bus wstawia IP bramy do kopii obrazu w pamięci. System przenosi się do RAM-u interfejsu. Oba ROM-y ZX pozostają na miejscu.
5. Poczekaj na `CONNECTED`. Od wydania 2.0.0-dev.9 OS V sam sprawdza połączenie. Jeśli potwierdzenia nie ma lub używasz starszego OS V, wpisz `NET`. Odpowiedź `OS V BRIDGE OK` oznacza, że brama działa.

Na pustej linii naciśnij **Caps Shift + 9** lub wpisz `BUS`, aby otworzyć menu usług. Możesz też od razu wpisać jedno polecenie.

| Polecenie | Pierwsza próba |
| --- | --- |
| `VAPP RIFT` | Gra 3D z pakietu. Naciśnij U, potem Y. Na plakacie naciśnij i puść klawisz. Na ekranie SOS naciśnij M, aby zagrać, lub poczekaj 8 sekund na pokaz. |
| `GAME` | Edytor gry Vector Run. T zmienia trasę, G zapisuje pakiet VAPP. |
| `GAMES` | Gry z itch.io. Włącz WEB w panelu. Q/A wybiera tytuł, Enter otwiera szczegóły. |
| `POUET` | Produkcje demoscenowe. Z zawęża bieżącą listę do ZX Spectrum. |
| `TRACE DEMO` | Debugger Z80 z gotowym przykładem. S wykonuje krok, B cofa, G uruchamia program, V pokazuje ekran. |

`SVC LIST` pokazuje stan usług. Wpisz `SVC HELP RIFT`, aby sprawdzić sterowanie grą. Pliki sesji znajdziesz przez `DIR`. Jeśli włączono przykłady, `VIEW OSV.SCR` wyświetla obraz, a spacja zamyka podgląd.

## Pulpit kafelkowy VGUI

Uruchom ZX i V-Bus z tego samego wydania. Po połączeniu wpisz raz `VGUI`. Pulpit pokazuje czas i strefę komputera z bramą oraz język interfejsu ENG. **V-BUS** otwiera cały katalog. Pozostałe duże kafle grupują usługi. Pod nimi masz osiem skrótów. Turkus oznacza pliki i system, magenta gry i demoscenę, niebieski mapy i obserwacje, żółty narzędzia programistyczne, a zielony internet i komunikację.

### Najkrótsza droga

- **FIRE** na skrócie uruchamia aplikację, a w przypadku polecenia tekstowego pokazuje wynik w oknie. Z aplikacji wróć jej klawiszem wyjścia, na przykład spacją z Commandera. Pulpit pamięta wybór. Wczytanie gry TAP zastępuje pamięć ZX i może wymagać resetu.
- **C** na usłudze otwiera opcje. Na przykład wybierz WORLD, zaznacz MAP, naciśnij C, ustaw miasto i użyj OPEN. Bez klawiatury wybierz OPTIONS na pasku katalogu, a potem kafel usługi. RUN MODE przywraca bezpośrednie uruchamianie. Jeśli plik lub dostęp jest wymagany, sprawdź REQUIREMENTS. Do importu plików służy FM.
- **F** z pulpitu otwiera wyszukiwanie po nazwie. **D** otwiera SETUP. Znajdziesz tam również FIND i RECENT. **PIN** na karcie daje pierwsze miejsce na pulpicie. Usunięcie lub zastąpienie przypięcia wymaga potwierdzenia.
- Nowy profil uruchamia GREEN CRT z włączonym dźwiękiem. **SETUP → DISPLAY** przełącza kolorowy pulpit i GREEN CRT z zielenią BRIGHT 0, białymi nieaktywnymi polami i czerwonymi ostrzeżeniami. **SOUND** steruje odgłosami VGUI. **SAVE VIEW** zapisuje przypięcia, motyw i dźwięk na komputerze z bramą. Wyszukiwania, ostatnie aplikacje i parametry usług pozostają w sesji.
- **SETUP → EXIT VGUI → YES** zamyka pulpit i oddaje sterowanie powłoce OS V. **T** działa od razu. **BACK** w HOME pyta o potwierdzenie. Wpisz `VGUI` i naciśnij Enter, żeby ponownie otworzyć pulpit. **H** pokazuje drugą stronę pamięci ekranu. W podglądzie nie da się pisać. **M** przywraca ten sam widok.
- Kafel wyłączonej usługi jest biały na czarnym tle (BRIGHT 0) i ma **OFF** w prawym górnym rogu. Otwórz go i wybierz **ENABLE → YES**. Jeśli widzisz tylko włączone usługi, przywróć pełny katalog. W razie wymaganego restartu zastosuj zmianę na komputerze z V-Bus.
- **SSH** na ekranie HOME służy do połączenia zdalnego. Kłódka bez OFF oznacza oczekiwanie na jednorazową zgodę na komputerze z V-Bus.

### Pisanie na klawiaturze ZX

Na ekranie z literami naciśnij **K**. Teraz QAOP, H, M, zero i spacja wstawiają znaki. **Enter** zatwierdza pole. **CAPS SHIFT + SPACJA** przywraca klawiaturę ekranową bez usuwania tekstu. Użyj **CAPS SHIFT + 0**, żeby skasować znak, **CAPS SHIFT + 5 lub 8**, żeby przesunąć kursor, lub **CAPS SHIFT + litera**, żeby wpisać małą literę. Przed aktualizacją obu części systemu używaj klawiatury ekranowej.

### Wpisywanie adresu IP

**SSH** otwiera pole adresu serwera. **SETUP → NETWORK → LAN → ZX IP** otwiera taki sam panel dla adresu Spectrum. W ustawieniach LAN podpowiadane są trzy pierwsze części adresu komputera. To podpowiedź, każdą część można zmienić.

- **Klawiatura** — naciśnij K, wpisz cyfry 0–9 i rozdziel je kropką lub klawiszem P. D usuwa znak, C czyści całe pole, Enter zatwierdza. K przywraca sterowanie padem. Na przykład K, C, 192P168P10P22, Enter wpisuje 192.168.10.22.
- **Pad** — wybieraj cyfry i kropkę, zatwierdzaj FIRE. DEL usuwa znak, ERASE PART usuwa końcową część adresu, UNDO cofa ostatnią zmianę. RESET przywraca wartość początkową.
- **B** anuluje wpisywanie. **USE IP** zmienia propozycję ustawień LAN. Zapis wymaga oddzielnego potwierdzenia. **CONNECT** w SSH sprawdza jednorazową zgodę dla podanego adresu. Poprawienie błędnego IP nie zużywa tej zgody.

### Poruszanie się

Strzałki, QAOP lub Sinclair 1 wybierają element. M, 0, Enter lub FIRE zatwierdzają. **B** lub **BACK** cofa. **I** pokazuje pomoc. Na karcie usługi otwiera jej instrukcję. **N** i **V** przewijają katalog stronami, **R** odświeża. **J** lub JOY włącza kursor 8×8. Krótki ruch przesuwa go o jedno pole. Przytrzymaj kierunek przez 160 ms, żeby przesuwać kursor co 40 ms. Ustaw go na polu kontrolki i naciśnij FIRE. **J** lub GRID przywraca skoki między kaflami.

Wybierz suwak przy prawej krawędzi i naciśnij FIRE. Góra i dół przewijają o wiersz, lewo i prawo o stronę. Ponowny FIRE zatwierdza, **B** odtwarza poprzednie ustawienie. Na karcie usługi poziomy suwak zmienia wariant. Pytania o zapis zaczynają od **NO**. **FX OFF** wyłącza efekty VGUI, a **SOUND OFF** wycisza dźwięk systemu.

### Zarządzanie z ZX

W trybie lokalnym zarządzanie jest dostępne od startu. Dla LAN w panelu bramy na komputerze wybierz **Zezwól na zarządzanie** na czas sesji. Bez zgody możesz sprawdzić ustawienia. SSH i Discord nadal wymagają osobnego zezwolenia.

- **SETUP → SERVICES** otwiera karty konfiguracji. Włączanie i wyłączanie zwykłych modułów, narzędzi plikowych oraz usług użytkownika działa w bieżącej sesji i jest zapisywane. Jeżeli pojawi się informacja o restarcie, uruchom bramę ponownie.
- **NETWORK** zmienia tryb lokalny lub LAN, adres interfejsu komputera, dozwolony adres ZX oraz start TNFS. W LAN wybierz adres hosta z listy lokalnych interfejsów, a adres ZX ustaw po jednym oktecie. Sprawdź wartości w REVIEW + SAVE. Zmiany dotyczą konfiguracji bramy i wchodzą w życie przy jej następnym starcie. Adres samego Spectranetu ustawia się osobno.
- **GATEWAY** ustawia opcje startowe bramy, w tym WWW, YouTube, Share, projekty, studio i przykłady. Zapisane wartości oczekujące na restart można porównać z bieżącymi.
- **UPDATES** pokazuje wersję i zmiany. Aby zainstalować lub zmienić własną usługę, na komputerze wybierz **Usługi → Dodaj usługę**, sprawdź plik Python i tylko dla zaufanego kodu użyj **Zaufaj i przekaż na ZX**. Na ZX wybierz **UPDATES → REFRESH**, otwórz kartę, porównaj skrót i potwierdź INSTALL lub UPDATE. ROLL BACK przywraca poprzednią kopię, jeśli jest dostępna. Aktualizacja całego OS V i bramy wymaga instalacji nowej paczki na komputerze.
- **ASM** otwiera edytor z klawiaturą ekranową. OPEN wczytuje źródło, ADD dodaje wiersz, BUILD asembluje pod adresem $C000 i wyświetla bajty bez uruchamiania. SAVE AS tworzy plik w sesji. Przed zatrzymaniem bramy zachowaj potrzebne pliki na dysku w Commanderze.

Opis API i przykład własnego panelu znajdziesz w [TILE-API.md](TILE-API.md).

## Mapa, komunikacja i pogoda

Po połączeniu wpisz `MAP KRAKOW`. Przesuń mapę i przybliż centrum. Wróć spacją, wpisz `TRAM`, a potem `WEATHER`. Wszystkie trzy usługi znajdziesz również w `BUS`. W panelu hosta można je włączyć albo wyłączyć pojedynczo w sekcji Moduły SVC/2. Po zmianie uruchom bramę ponownie. Nie wymagają modułu WEB ani kluczy API.

| Polecenie | Co zobaczysz | Jak sterować |
|---|---|---|
| `MAP LONDON` | Ulice, wodę, nazwy okolic, szerokość kadru i współrzędne środka | Pad lub 6/7 w lewo i w prawo, 9/8 lub Q/A w górę i w dół. Enter lub Fire przybliża, O oddala. C wraca do centrum, M przełącza kolor i mono. |
| `TRAM KRAKOW` | Pozycje pojazdów w Krakowie. Różowy romb oznacza tramwaj, żółty kwadrat autobus. Liczniki dotyczą widocznego fragmentu. | Jak na mapie. T przełącza wszystkie pojazdy, tramwaje i autobusy. U prosi o aktualizację. |
| `WEATHER` | Warunki teraz, wykres temperatury i prawdopodobieństwo opadów. Wyróżniony wiersz podaje prognozę na wybraną godzinę i opad w mm. | 6/7 lub pad wybiera godzinę. C lub Fire wraca do bieżącej godziny. U odświeża. |

`MAP` i `WEATHER` bez argumentów korzystają z ostatniej wybranej miejscowości. Pierwszą jest Kraków. V-Bus wybiera pierwszy wynik wyszukiwarki i pokazuje kraj. Przesunięcie kadru nie zmienia miasta prognozy. `TRAM` korzysta wyłącznie z ZTP Kraków i zachowuje poprzedni wybór miasta dla pozostałych usług. Spacja zamyka ekran. Polecenie `SVC HELP TRAM` pokazuje skróty, podobnie działa pomoc dla pozostałych modułów.

**Aktualność danych.** V-Bus pyta ZTP co 30 sekund, kiedy panel jest aktywny. Zegar UTC oznacza czas najstarszej odebranej paczki. Pozycje starsze niż dwie minuty pomija przy rysowaniu. `MISSING FEED` oznacza niepełne dane. T to tramwaje, A i M to dwa źródła autobusowe. `NONE HERE` oznacza brak widocznych pojazdów dla wybranego filtra. Spróbuj oddalić mapę. Pogoda używa czasu lokalnego miasta i odświeża się co 15 minut. Ręczne odświeżanie ograniczono do jednego na 10 sekund dla ZTP i jednego na minutę dla pogody.

**Bez sieci.** Przy utracie połączenia `OLD MAP` i `OLD FORECAST` oznaczają wcześniejsze dane. U ponawia próbę, B zamyka panel. V-Bus pobiera tylko kafle widoczne na ekranie. Trzyma je przez co najmniej 7 dni w folderze `MapCache` w danych bramy, poza udziałem Share. Zmienna hosta `OSV_MAP_BASE` przyjmuje bazowy adres HTTPS alternatywnego źródła Shortbread ze ścieżkami `/{z}/{x}/{y}.mvt` i tą samą atrybucją. Wejście w panel wysyła żądania do dostawców danych. Nazwa miejscowości trafia do wyszukiwarki, współrzędne do prognozy, a numery kafli do dostawcy map.

**Źródła.** Mapy © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright), ODbL. [Zasady korzystania z kafli](https://operations.osmfoundation.org/policies/vector/) i [zgłaszanie poprawek](https://www.openstreetmap.org/fixthemap). Pozycje pochodzą z [ZTP w Krakowie](https://gtfs.ztp.krakow.pl/). Prognozy dostarcza [Open-Meteo](https://open-meteo.com/), a nazwy miejscowości [GeoNames przez Open-Meteo](https://open-meteo.com/en/docs/geocoding-api). Dane tych trzech źródeł przedstawiono w uproszczonej formie na ekranie ZX, na zasadach [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). [Bezpłatne API Open-Meteo](https://open-meteo.com/en/terms) służy do użytku niekomercyjnego.

## Discord na klawiaturze Spectrum

Przy otwieraniu Discorda na trzy sekundy pojawia się logo. W tym czasie V-Bus pobiera historię kanału. Z80 wygasza napis po skosie, zmieniając kolory pól 8×8. `FX OFF` pomija oczekiwanie i animację. **CAPS + SPACE** pozwala wyjść już podczas pokazu logo.

Spróbuj najpierw `DISCORD DEMO`. Ten pokój działa lokalnie przez V-Bus, także bez internetu. Naciśnij **T**, napisz kilka słów, sprawdź tekst klawiszem **Enter** i zatwierdź przez **Y**. Po **F** i **Enter** plik `HELLO.SCR` trafi do plików sesji. Wróć przez **CAPS + SPACE**, wpisz `FM` i otwórz plik w Commanderze.

### Prawdziwy kanał

1. W [Discord Developer Portal](https://discord.com/developers/applications) przygotuj bota i włącz **Message Content Intent**. Zaproś go na serwer. Daj mu **View Channel** i **Read Message History** na wybranym kanale. Do pisania potrzebuje **Send Messages**, a do załączników także **Attach Files**. Wątki wymagają osobnego **Send Messages in Threads**. Używaj tokenu bota. [Uprawnienia Discorda](https://docs.discord.com/developers/topics/permissions) i [dostęp do treści wiadomości](https://docs.discord.com/developers/events/gateway) opisują szczegóły.
2. W ustawieniach Discorda włącz tryb deweloperski. Kliknij prawym przyciskiem kanał tekstowy na serwerze i skopiuj jego ID.
3. Uruchom bramę. W **Usługi → Discord** wklej na komputerze token bota oraz od 1 do 8 ID kanałów rozdzielonych przecinkiem. Wybierz, czy zezwalasz na pisanie i wysyłanie plików. Domyślnie dostępny jest odczyt. Wybierz **Zezwól raz** tylko przy zaufanym połączeniu ZX z V-Bus.
4. W ciągu minuty wpisz `DISCORD` lub `SVC DISCORD` na Spectrum. Pierwszy kanał otworzy się automatycznie. `BUS` proponuje pokój testowy, kiedy brama nie ma zgody. Pomoc znajdziesz pod `SVC HELP DISCORD`.

| Klawisz | Działanie |
| --- | --- |
| Q / A, L, R | Przewiń, wróć do najnowszych, odśwież |
| C | Wybierz kanał z listy dozwolonych. Q/A przesuwa zaznaczenie, Enter otwiera, B wraca |
| T | Wpisz do 192 znaków ASCII. CAPS z literą daje wielką literę, CAPS+0 kasuje znak, CAPS+4 porzuca tekst |
| Enter, Y lub N | Enter pokazuje podgląd. Y publikuje jako bot na widocznym kanale. N wraca do edycji |
| F, Enter | Zapisz wybrany załącznik w pamięci sesji. Przed zamknięciem bramy zachowaj go przez FM |
| U, Enter, Y | Wybierz plik sesji, obejrzyj nazwę i potwierdź publikację. Wymaga zgody na wysyłanie plików |
| CAPS + SPACE | Zakończ czat i wróć do OS V |

V-Bus sprawdza ostatnie 25 wiadomości przez HTTPS zwykle co 3 sekundy w widoku rozmowy i podczas pisania. Na ZX widać czas UTC i tekst uproszczony do ASCII. Wzmianka o bocie dostaje pasek, a nowa wiadomość krótki sygnał AY przy włączonych FX i SOUND. Załączniki obejmują SCR (6912 bajtów), ASM i TXT do 16 KiB oraz TAP i ZIP do 2 MiB. Obowiązują krótkie nazwy Commandera. Plik o tej samej nazwie i innej zawartości pozostaje bez zmian. Pobrany program trzeba uruchomić samodzielnie.

Brama przechowuje token bota w pamięci, poza obrazem ZX i plikiem ustawień. Łącze ZX z V-Bus jest jawne. Korzystaj z emulatora lokalnie albo z wydzielonej sieci. Sesję można przerwać w panelu. Zgoda wygasa po 10 minutach bez klawisza lub po około 25 sekundach bez kontaktu z ZX. Następne połączenie wymaga nowej zgody.

**NO GRANT** oznacza brak aktualnej zgody. **MISSING PERMISSIONS** wymaga sprawdzenia praw bota na konkretnym kanale. **RATE LIMIT** oznacza przerwę zgodną z limitem Discorda. Jeśli po wysłaniu wystąpi błąd sieci, sprawdź historię przed ponowieniem. V-Bus nie powtarza wysyłki automatycznie.

## FujiNet, demoscena i stacja kosmiczna

Wpisz `BUS` i wybierz **FUJINET**, **POUET** lub **ISS TRACKER**. Możesz też wpisać komendę bezpośrednio. Wystarczy dostęp do internetu na hoście. Panele działają bez przeglądarki i kluczy API. Spacja wraca do terminala. Na padzie kierunki odpowiadają 6–9, Fire działa jak Enter.

**Zorza polarna** · Wpisz `AURORA` albo `AURORA SOUTH`. Enter lub Fire zmienia biegun. 6/7 obraca glob, Q/A zmienia skalę, C przywraca widok początkowy bieżącej półkuli. Gęstsze zielone punkty oznaczają silniejszą aktywność. PEAK to maksimum modelu na półkuli. Widoczność w danym miejscu zależy też od ciemności i zachmurzenia.

[NOAA SWPC](https://www.swpc.noaa.gov/products/aurora-30-minute-forecast) podaje osobno czas obserwacji i prognozy w UTC. V-Bus co pięć minut sprawdza aktualizacje w otwartym panelu. OLD DATA ostrzega o nieaktualnych danych lub utracie połączenia. Sprawdź zegar i sieć hosta. U ponawia pobranie. Możesz wyłączyć moduł AURORA w ustawieniach SVC/2.

**FujiNet** · `FUJINET` lub `LOBBY` otwiera [katalog gier](https://lobby.fujinet.online/) dla Spectrum. Klawisze 6 i 7 zmieniają platformę. Wybierz grę klawiszami Q/A, potem naciśnij Enter, żeby zobaczyć pokoje. Kolejny Enter wyświetla serwer i liczbę graczy. B cofa o krok. Dane odświeżają się co 30 sekund, U prosi o wcześniejsze odświeżenie. V-Bus przechowuje odpowiedź przez co najmniej 10 sekund. STALE oznacza ostatni znany stan po błędzie połączenia. Katalog służy do przeglądania. Do gry potrzebujesz zgodnego klienta.

**Pouët** · `POUET` lub `SCENE` otwiera nowości. Wpisz `POUET NEON`, `POUET TOP` lub `POUET PARTY FOREVER 2025`. Dane pochodzą z [API Pouët](https://api.pouet.net/).

* Q/A wybiera produkcję, 6/7 zmienia stronę, Z zawęża bieżącą listę do ZX Spectrum. Klawisze 1–4 pokazują kolejno nowości, ranking ogólny, ranking miesiąca i losową produkcję.
* Enter otwiera szczegóły. G prowadzi do pierwszej grupy, T do wyników party, C do komentarzy. V powiększa miniaturę, M przełącza kolor i cieniowane mono. B cofa o krok. W otwiera oryginał, jeśli włączysz usługę WEB.
* Jeśli widać D GET ZX, naciśnij D i sprawdź nazwę oraz serwer. Y pobiera plik do sesji, Enter pokazuje go w Commanderze. Uruchomienie wymaga osobnej decyzji. Obsługiwane są bezpośrednie pliki ZX z files.zxdemo.org i archiwum scene.org do 2 MB. Rozpakowanie wymaga włączonej usługi ZIP.

**ISS** · `ISS` pokazuje globus, `ISS MAP` otwiera mapę. Enter przełącza widok. Na globusie 6/7 obraca, Q/A zmienia nachylenie, F przełącza między śledzeniem i automatycznym obrotem. Krzyżyk wskazuje stację. Linia ciągła obejmuje poprzednie 44 minuty, przerywana prognozę na kolejne 45 minut od próbki.

V-Bus co minutę pobiera pozycje z [Where the ISS at?](https://wheretheiss.at/w/developer) i interpoluje lot pomiędzy próbkami. Godziny są w UTC. ESTIMATE oznacza pozycję obliczoną. Po 90 sekundach bez danych pozycja i czas zatrzymują się z napisem STALE. U ponawia nieudaną próbę z uwzględnieniem przerwy między zapytaniami. Zarysy lądów pochodzą z [Natural Earth](https://www.naturalearthdata.com/downloads/110m-physical-vectors/110m-coastline/).

## Zacznij od HELP

W terminalu ZX wpisz `HELP` i naciśnij Enter. Wybierz dział cyfrą od 1 do 6, potem naciśnij cyfrę obok narzędzia. Prawa kolumna pokazuje komendę, którą możesz następnym razem wpisać wprost. Działają też Q/A i Enter oraz pad. B cofa o poziom. Spacja zamyka pomoc. Menu działa również bez połączenia z bramą.

* **Warsztat ZX** otworzysz przez `HELP` → `4` → `1` albo komendą `TRACE STUDIO`. Brama V-Bus musi działać. W warsztacie 3 otwiera debugger, 5 edytor sprite’ów, K przywraca menu, a spacja terminal.
* **Studio na komputerze** służy do wymiany grafiki i danych z ZX. Na Spectrum wybierz `HELP` → `4` → `2` albo wpisz `LAB STUDIO`. Pokazany adres otwórz na komputerze z V-Bus. Jeśli widzisz STUDIO OFF, zapisz pracę, zatrzymaj bramę w panelu, zaznacz **Usługi → Pełne Studio** i uruchom bramę ponownie.
* **YouTube** otworzysz przez `HELP` → `3` → `2`. Aby szukać innego tematu, wpisz w terminalu na przykład `WEB YT BIRDS`.

### Krótkie i pełne polecenia

Na głównym ekranie OS V możesz używać obu zapisów. W menu `HELP` skrót jest w nawiasie, a pełna nazwa po prawej. Parametry dopisujesz tak samo, np. `VECTOR ION 36 ZOOM HIDE` i `LAB VECTOR ION 36 ZOOM HIDE` zbudują ten sam model.

| Skrót | Pełne polecenie | Co otwiera lub robi |
|---|---|---|
| `FM` | `LAB FM` | Dwupanelowy menedżer plików |
| `SHELF` | `LAB SHELF` | Lista plików w udostępnionym folderze Share |
| `VECTOR` | `LAB VECTOR` | Budowanie modelu 3D. Dostępne opcje pokaże `VECTOR HELP` |
| `MUSIC` | `LAB MUSIC` | Pliki muzyczne w bieżącej sesji |
| `STUDIO` | `TRACE STUDIO` | Warsztat na ZX. Wpisz `STUDIO DEMO`, aby wypróbować przykłady |
| `LIVE` | `TRACE LIVE` | Podgląd obrazu i wiadomości z komputera |
| `YT` | `WEB YT` | Wyszukiwanie w YouTube, np. `YT BIRDS` |
| `GAMES` | `WEB LIB` | Katalog gier online |
| `NEWS` | `LAB NEWS` | Kanały wiadomości skonfigurowane na hoście |

Przedrostek rozróżnia narzędzia o tej samej nazwie. `STUDIO` zawsze otwiera warsztat ZX. `LAB STUDIO` pokazuje stan i adres panelu na komputerze. `STUDIO HELP` przypomina te komendy także bez połączenia. Gry z własnego folderu znajdziesz przez `SHELF GAMES`.

### Okna w terminalu

Gdy polecenie wymaga działania na komputerze, OS V wyświetla krótką wskazówkę. Niebieskie **INFO** podpowiada kolejny krok, żółte **WARN** ostrzega o przeszkodzie, czerwone **ERROR** oznacza błąd. **Enter**, **spacja** lub **Fire** zamykają okno i przywracają terminal. Okno samo nie zmienia ustawień ani nie ponawia polecenia.

Jeśli po `LAB SHELF` widzisz **SHARED FOLDER IS OFF**, zapisz pracę. W panelu V-Bus na komputerze zatrzymaj bramę, zaznacz **Usługi → Folder Share** i uruchom bramę. W sekcji **Pliki** otwórz folder Share, umieść w nim plik i na ZX ponów `LAB SHELF`. Starszy klient pokaże wskazówki jako tekst.

## Przy kolejnym włączeniu

Aby startować automatycznie, zarezerwuj obu urządzeniom stałe adresy w DHCP. Po zapisaniu pracy wróć po resecie do BASIC-u, wywołaj `%fsconfig` i zanotuj bieżące ustawienia slotu 0. Wybierz dla niego adres TNFS pokazany w Pomocy, włącz Autoboot i zapisz konfigurację. Jeżeli potrzebujesz dotychczasowego slotu 0, zostań przy rozruchu ręcznym.

Najpierw włącz bramę na komputerze. Po resecie Spectrum pobiera system od nowa. Interfejs zapamiętuje ustawienia montowania. Niczego nie wgrywasz do jego firmware’u. W razie braku serwera przerwij próbę montowania przez BREAK. Aby przywrócić poprzedni start, wyłącz Autoboot i odtwórz ustawienia slotu 0.

## Co dokładnie działa w sieci

- Panel sterowania jest lokalny pod adresem `http://127.0.0.1:23828/`. Zamknięcie karty pozostawia program uruchomiony. Użyj przycisku zasilania w panelu, by zakończyć pracę.
- **UDP 16384** obsługuje start TNFS. Tylko dwa pliki, tylko odczyt. Przy własnym serwerze TNFS wyłącz opcję w Usługach. Jeżeli OS V już działa, wystarczą `HOST` z adresem bramy i `NET`.
- **TCP 23826** obsługuje V-Bus. Lokalny launcher FuseX może przydzielić osobny port w pliku sesji XFS `/osv.cfg`. Połączenia LAN zachowują TCP 23826. Ruch ZX jest jawny i filtrowany po adresie IP. Pracuj w zaufanej sieci lokalnej. Ogranicz zaporę do IP Spectrum. Nie wystawiaj portów w internecie.
- Przy braku ruchu TNFS sprawdź adresy i zaporę UDP. Po otrzymaniu całego obrazu poczekaj na intro. Gdy system działa, lecz `NET` zawodzi, sprawdź TCP i ewentualną izolację klientów Wi-Fi.

## BUS · drugi ekran OS V

Po połączeniu wpisz `BUS` lub naciśnij **Caps Shift + 9** na pustej linii terminala. OS V wyświetli panel na drugim ekranie ZX 128K. **H** pokazuje poprzedni ekran bez kontaktu z bramą. Kolejne **H** przywraca panel w tym samym miejscu. **Spacja** i **Caps Shift + Space** zamykają panel również w podglądzie.

- **1 Home** otwiera listę skrótów. Po wprowadzeniu kodu w ASM pojawią się także debugger i pomiar czasu wykonania.
- **2 Tools** pokazuje usługi włączone na bramie, w tym własne dodatki. Wybierz narzędzie, a zobaczysz pasujące pliki sesji i zgodny kod z edytora. **B** cofa do listy.
- **3 Files** łączy pliki sesji z katalogiem Share. Przy pliku **Host** wybierz Enter, żeby przygotować `LAB GET`. Po wykonaniu polecenia otwórz BUS ponownie. Przy pliku **Session** naciśnij **T**, żeby dobrać usługę do rozszerzenia. Enter na pliku sesji proponuje podgląd lub otwarcie pakietu VAPP.
- **4 AI** proponuje zmianę profilu lub przygotowuje `AGENT ` dla aktywnego profilu. Dopisz pytanie w terminalu. Sama nawigacja nie wysyła zapytania do modelu.
- **M Mine** otwiera Twoje skróty. Zaznacz pozycję w Home, Tools albo Files i naciśnij **F**, żeby ją przypiąć. Drugie **F** odpina skrót. W Mine możesz też usunąć wpis przez **X**. Jeśli widzisz MISSING, dodaj brakujący plik pod tą samą nazwą i wciśnij **R**. Sprawdź kartę aplikacji przed uruchomieniem.
- **5 Link** pokazuje do 28 ostatnich odpowiedzi VP2, najnowszą po prawej. **Q/A** wybiera słupek. **Enter** przełącza rozmiar odpowiedzi i czas przetwarzania żądania na hoście. Pomiar czasu pomija transport i rysowanie na ZX. TX oznacza bajty wysłane przez ZX, RX odebrane. Liczniki dotyczą sesji bramy i pomijają sam panel BUS oraz kolejne klatki strumienia. Pasek Session pokazuje zajętość limitu plików na hoście wynoszącego 16 MiB. Statystyki obejmują tylko rozmiary i czasy.

**P/N** zmienia zakładkę, **Q/A** przesuwa zaznaczenie, **R** odświeża widok. Na joysticku Sinclair używaj kierunków i Fire. W trybie Sinclair możesz też użyć 6/7, 8/9 i 0. Wybrana komenda wraca do terminala jako tekst. Możesz ją poprawić, uruchomić Enterem lub skasować. `SOUND OFF` wycisza AY, `FX OFF` daje natychmiastową zmianę ekranów.

Na bramie każdy profil `VAPP USER` ma własne 12 miejsc na skróty i 12 ostatnich pozycji. Historia obejmuje uruchomione aplikacje VAPP i otwarte karty produkcji Pouët. Przechowuje nazwy i identyfikatory. Przypięcie pliku nie zapisuje jego kopii. Edytor ASM ma wspólny szkic na bramie. Gdy włączysz usługę projektów, po restarcie wrócisz do tego szkicu przez Mine. Przed zmianą komputera wyeksportuj kod.

**Tylko do sesji ZX** w panelu Pliki pozwala wysłać wybrany plik bez wystawiania katalogu Share. Gdy Share jest wyłączony, aktywna brama domyślnie zaznacza tę opcję. Wpisz `DIR`, a potem `FM`. W BUS → Files możesz też wybrać TAP lub ZIP, by ustawić na nim kursor w Commanderze. Pliki sesji znikają po zatrzymaniu bramy. Kopię zachowasz na dysku Commandera przez C i Y.

**Pierwsza próba** przy włączonych przykładach i usłudze Z80. W BUS wybierz **2 → Z80 → V.ASM**. Sprawdź propozycję `SVC Z80 V.ASM` i zatwierdź Enterem. W **3 Files** znajdziesz wyniki kompilacji. **5 Link** pokaże, ile pracy zajęła ona bramie.

## WIN · lokalna sesja x86 na Macu lub Linuksie

Moduł do prób z Windows 95 i 98 wymaga trybu lokalnego V-Busa na 127.0.0.1 oraz programu `qemu-system-i386` na hoście. W wersji przenośnej potrzebny jest również Pillow. Obraz systemu pozostaje na Twoim komputerze. Pakiet zawiera własny program diagnostyczny x86.

1. Uruchom zwykły V-Bus i wpisz na Spectrum `WIN DEMO`. Spacja powinna zmienić wzór na ekranie VGA. Wpisz `WIN STOP` po wyjściu z testu przez Caps + Space.
2. Do pracy z własnym systemem zakończ poprzedni V-Bus. Na Macu otwórz `Win9x.command` i wybierz obraz całego dysku RAW (.img lub .raw) z zainstalowanym systemem. Na Linuksie ustaw zmienną środowiskową `OSV_WIN9X_DISK` na pełną ścieżkę do obrazu przed startem V-Busa. Włącz tryb lokalny i wpisz `WIN START` na ZX.
3. **Caps + Space** zamyka widok. `WIN` wraca do tej samej sesji. **T** przełącza na pisanie, wtedy pierwsze Caps + Space oddaje sterowanie panelowi. **E** wysyła Escape, **W** otwiera Start. **M** otwiera prosty panel i wraca do pulpitu. W panelu naciśnij **H**, aby wyświetlić wszystkie skróty. Ponowne **H** przywraca prosty widok.
4. **1** dopasowuje obraz, **2** pokazuje wycinek 1:1, **3** powiększa go dwukrotnie. **4** przełącza kolory ZX i mono. **6 / 7 / 8 / 9** przesuwają wskaźnik w lewo, prawo, dół i górę. **0 / 5** to lewy i prawy przycisk. Przed podłączeniem COM1 pozycja kursora systemowego może odbiegać od wskaźnika ZX.
5. Przy włączonej usłudze FILES naciśnij **S**, aby zapisać obraz bez kursora i pasków. Na ZX wpisz np. `VIEW PC001.SCR`. Możesz też wybrać nazwę przez `WIN SCR FOTO.SCR`.

**Prosty panel.** Polecenie `WIN MENU` lub klawisz **M** otwiera panel z bieżącymi opcjami. Przed połączeniem masz dostęp do menu Start i przełączania okien. Po połączeniu z V-Busem wybierasz program przez **N** (Notatnik), **P** (Paint) lub **C** (Kalkulator). **F** wyświetla przyciski i menu aktywnego okna, **T** przekazuje klawiaturę aplikacji, a **S** zapisuje ekran, gdy usługa FILES jest aktywna. W trybie `WIN DEMO` dostępne są funkcje testowe.

**Usługi przez COM1.** Po uruchomieniu systemu otwórz w nim `A:\VBUS95.EXE` z dołączonej wirtualnej dyskietki i naciśnij **B** na ZX. Po połączeniu **N**, **P** i **C** uruchamiają Notatnik, Paint i Kalkulator. W trybie dopasowania panel może odczytywać tytuły okien.

**Wybór przycisków i menu.** Po połączeniu przez COM1 naciśnij **F** lub wpisz w OS V `WIN ACTIONS`. Spectrum pokaże w swojej czcionce dostępne przyciski i nagłówki menu aktywnego okna. Wybierz pozycję klawiszami **A/Z** lub krzyżakiem, zatwierdź przez **Enter** lub **FIRE**. **O/P** zmienia stronę, **R** odświeża listę, **F** wraca do pulpitu. Jeśli zmieniło się okno lub położenie przycisku, odśwież listę i wybierz ponownie. Elementy rysowane przez sam program mogą się tu nie pojawić.

**Skróty na pulpicie.** **J** zmienia okno, **U** wysyła Tab, **R** otwiera okno Uruchom. **Y** kopiuje, a **V** wkleja w Windows. W trybie pisania litery trafiają do programu. Naciśnij Caps + Space, żeby znów używać skrótów.

**Ekran ZX w Paint.** Przy działającym COM1 wróć do OS V i wpisz `WIN PUT OSV.SCR`, podając nazwę pliku z sesji ZX. Poczekaj na `ZX SCREEN READY`. Otwórz Paint przez **P** i po pojawieniu się płótna naciśnij **V**. Obraz zachowuje 256 × 192 piksele i jasność BRIGHT. Migające pola pozostają w pierwszej fazie FLASH. Plik SCR musi mieć dokładnie 6912 bajtów. W razie przerwania prześlij go ponownie od początku.

**Tekst.** `WIN PUT V.ASM` wysyła tekst z sesji ZX do schowka gościa. `WIN GET TEST.TXT` przenosi tekst z tego schowka do nowego pliku w sesji ZX. Obowiązuje limit 1024 bajtów ASCII. Schowek Maca pozostaje osobny.

**Sieć i zapis.** `WIN NET BUS` i `WIN NET OFF` włączają i wyłączają kanał usług przez COM1. Maszyna x86 działa bez karty sieciowej. Ustawienia obrazu i połączenia dotyczą widoku OS V. Panel sterowania Windows pozostaje bez zmian. Skopiuj potrzebne dane przed wydaniem `WIN STOP` lub zamknięciem V-Busa. Obie czynności usuwają tymczasowe zmiany na dysku x86. Pliki sesji ZX również trzeba zapisać na hoście przed zakończeniem sesji V-Bus.

## Pierwsze narzędzia

- `SVC` pokazuje usługi, `SVC Z80 V.ASM` kompiluje przykład. `TRACE BUG` uruchamia debugger na przykładowym błędzie.
- Włącz **Folder Share** w Usługach. `LAB SHELF` pokazuje pliki, `LAB GET NAZWA.SCR` pobiera kopię do sesji. W Studio możesz przygotować własny obraz SCR.
- `SVC ZIP PLIK.ZIP` rozpakowuje archiwum. `SVC AY PLIK.PSG` przetwarza strumienie PSG lub AYR 50 Hz do AYR i podstawowych ramek AYMax bez efektów samplowanych.
- AI jest opcjonalne. Możesz skonfigurować własne API lub lokalny Codex CLI zalogowany przez ChatGPT. Przed włączeniem przeczytaj AGENT.md. Użycie dostawcy może zużywać limit lub generować opłaty. Klucz API jest przechowywany w pamięci procesu bramy.
- Przed zatrzymaniem pobierz potrzebne wyniki z sesji i zapisz projekt. Ustawienia, katalog Share oraz zapisane projekty zostają na komputerze.

[Podręcznik Spectranetu](https://docs.spectranext.net/classic/guide) · [Autoboot Spectranextu](https://docs.spectranext.net/tutorials/configuration)

## Katalog gier i Commander

Włącz WEB w panelu V-Bus, potem wpisz na ZX `WEB LIB`. Klawisze 1, 2 i 3 wybierają bezpłatne gry, nowości lub narzędzia z itch.io. Q i A wybierają pozycję. Enter pokazuje szczegóły, kolejny Enter wyświetla publiczne pliki. Wybierz plik i potwierdź pobranie klawiszem Y. B anuluje. Niektóre strony wymagają wizyty u wydawcy. Pobranie zapisuje plik w sesji bez uruchamiania. W plikach TAP brama sprawdza długość i sumę kontrolną każdego bloku.

Wpisz `LAB FM`, aby otworzyć Commandera również bez internetu. Z katalogu przejdziesz do niego klawiszem D. Po lewej masz pliki bieżącej sesji, po prawej trwały katalog Games/Library w folderze danych V-Bus (32 MiB, do 256 plików). D zmienia panel. V pokazuje podgląd, C i Y kopiują do drugiego panelu bez nadpisywania. Pliki, które chcesz zachować, skopiuj z sesji przed wyłączeniem bramy. W przełącza prawy panel na udostępniony folder, z którego możesz tylko czytać. U odświeża widok. Spacja wraca do systemu.

### Z archiwum do gry

1. Włącz usługę ZIP w V-Bus. Pobierz ZIP przez `GAMES` albo zaznacz archiwum w `FM`. Host rozpakowuje obsługiwane pliki w pamięci. Zobaczysz je bezpośrednio pod nazwą ZIP.
2. Klawiszem A przejdź do pierwszego pliku. Q/A przesuwa kursor, B zwija listę. V pokazuje podgląd, a I dodaje wybrany plik do sesji.
3. Na pliku TAP naciśnij **Enter**. Działa również na pliku w sesji, bibliotece i udostępnionym folderze. V-Bus sprawdzi bloki taśmy i przygotuje obraz RAM. Możesz ruszyć prosto z archiwum bez zapisywania osobnej kopii.
4. Sprawdź nazwę i tryb 48K lub 128K. **Y** rozpoczyna grę, **B** wraca do listy. Zapisz pracę przed startem. Gra przejmuje RAM komputera. Aby wrócić, zresetuj Spectrum i uruchom OS V jak zwykle. Przy włączonej bramie pliki sesji pozostają na hoście.

**Gdy taśma nie startuje**. Uruchom aktualne wersje OS V i V-Bus. Do symulacji ładowania host używa lokalnego ROM-u. Na Macu wyszukuje go m.in. w FuseX. Możesz włożyć własne pliki `48.rom`, `128-0.rom` i `128-1.rom` po 16 KiB do katalogu `ROMs` obok `Games` w danych V-Bus albo wskazać katalog zmienną `OSV_ROM_DIR`. ROM-y nie wchodzą w skład pakietu. Taśmy wymagające kolejnych odczytów w trakcie gry lub niestandardowego ładowania mogą być nieobsługiwane. V pokazuje dane HEX i wynik kontroli bloków.

Z włączonymi przykładami zaznacz `LOGO.ASM`, naciśnij Z, a następnie spację. Z działa tylko przy pustym szkicu. Wpisz kolejno `ASM`, `LIST`, `BUILD`, `TRACE RESET`. Klawisz S wykonuje instrukcję, B cofa, F ponawia, G uruchamia program w symulatorze Z80. L pokazuje historię. Naciśnij D, potem V, by zobaczyć wynik na ekranie.

## WEB na Spectrum

Na nowym stanowisku WEB i YouTube są włączone domyślnie. Po aktualizacji sprawdź oba przełączniki w panelu **Usługi → Stanowisko**. Uruchom bramę z tego pakietu i załaduj z niej OS V.

1. Sprawdź połączenie przez `NET`. Wpisz `WEB` dla strony startowej albo `WEB spectrumv.pl` dla strony publicznej.
2. Joystick Sinclair lub 6, 7, 8, 9 przesuwa kursor o jedno pole. Fire, 0 lub Enter klika. J i K wybierają sąsiedni link. N i P przewijają. B cofa.
3. V włącza kolory ZX w skali 1:1. Przeglądarka układa stronę na szerokości 256 pikseli, więc każdy piksel strony odpowiada jednemu pikselowi ZX. Ponowne V przywraca poprzedni widok mono. Każde pole 8×8 ma własne INK i PAPER oraz wspólny BRIGHT. D i U przewijają w dół i w górę o jeden wiersz razem z kolorami. Na brzegu okna joystick przewija również w bok, jeśli strona jest szersza od ekranu. N i P przesuwają widok o 15 wierszy.
   Z włącza podgląd 50% w mono (640 zamiast 320 pikseli). Ponowne Z przywraca poprzedni widok, także kolor. W powiększa tekst w mono przy szerokości 256 pikseli. C przełącza dwa tryby mono. TXT chroni drobne litery, PIC daje więcej półtonów z kropek. F odświeża stronę i dobiera tło od nowa. H otwiera pomoc.
4. Spacja przywraca terminal. `WEB .` wznawia sesję. `WEB OFF` kończy ją. Po trzech minutach bez komunikacji V-Bus zamyka tę sesję automatycznie.

Publiczne strony otwiera Chrome, Edge lub Chromium w oddzielnej sesji na komputerze. ZX odbiera obraz 256 × 192 i wysyła sterowanie. WEB poza odtwarzaczem odświeża stronę po akcji. Logowanie, wysyłanie formularzy i pobieranie plików są wyłączone.

Korzystaj z publicznych stron HTTPS i zaufanej sieci lokalnej. Połączenie ZX z bramą jest jawne. Adresów z hasłami, tokenami ani danymi prywatnymi nie wpisuj. Po zmianie adresu strona może się wczytywać przez kilka sekund. W razie kłopotów użyj B lub wróć spacją do terminala i wpisz `WEB OFF`.

## YouTube na ZX

1. Na komputerze w **Usługi → WEB i YouTube** wybierz **Przygotuj odtwarzacz**. Na pierwszą instalację zostaw około 500 MB. V-Bus pobierze Chromium i uBlock Origin Lite. Po sprawdzeniu wersji i aktywnych reguł uBlocka otworzy mobilny YouTube w tymczasowym profilu. Odrzuca opcjonalne ciasteczka.
2. Wpisz na ZX np. **WEB YT ZX Spectrum 128K** albo **WEB YT**. Możesz też wpisać **WEB** i link do publicznego filmu na youtube.com lub youtu.be. Zachowaj wielkość liter identyfikatora.
3. Na liście góra i dół zmieniają pozycję, lewo i prawo przewijają pięć wyników. Enter lub Fire uruchamia film i przełącza pauzę. Podczas filmu lewo i prawo zmieniają czas o 10 s. B wraca do listy, H wyświetla pomoc.
4. Spacja przywraca terminal. Po zaniku zapytań ZX odtwarzacz pauzuje po około dwóch sekundach. **WEB .** wraca do sesji, **WEB OFF** ją kasuje.

**ZXPlayerUltra** wymaga ponownego rozruchu OS V z uaktualnionej bramy. Otwórz film i wybierz tryb w trakcie odtwarzania. Dla rozmów i materiałów z 25 klatkami na sekundę zacznij od **5**.

| Klawisz | Obszar | Kiedy wybrać |
| --- | --- | --- |
| 4 · FAST | 128 × 72 | Domyślny, do 50 kl./s, zawsze wyciszony |
| 5 · FINE | 192 × 108 | Do 25 kl./s, **M** włącza lub wyłącza dźwięk na komputerze z V-Bus |
| V · INK | 176 × 96 | Kolor do 25 kl./s. **V** przywraca poprzedni tryb mono, **M** steruje dźwiękiem na komputerze |
| 1, 2, 3 | 128 × 72, 176 × 96, 256 × 144 | Tryby klasyczne, **F** przełącza ich rozmiary |

**U** przełącza FAST i FINE. Każdy nowy film zaczyna się w ciszy. FAST wycisza dźwięk tymczasowo. Po powrocie do FINE odtwarzacz pamięta wybór dla tego filmu.

W INK komputer porównuje 56 par INK i PAPER z uwzględnieniem wspólnego BRIGHT. Układa piksele w stały raster, by uzyskać pośrednie odcienie. Dwa kolory na pole 8 × 8 sprawdzają się w animacji. Przy twarzach i drobnych detalach warto porównać efekt z FINE.

W trybach mono komputer wzmacnia krawędzie i stabilizuje cienie. ZX odbiera cały kadr na ukrytym ekranie i przełącza bank przy przerwaniu. Liczba obok **MAX** oznacza górny limit trybu. Film 25 kl./s zachowa najwyżej 25 różnych klatek na sekundę. Gdy brakuje miejsca na zachowanie ekranu terminala w pamięci interfejsu, OS V korzysta z trybu **1**. Jeśli widzisz jedynie klasyczne tryby, sprawdź wersję bramy i ponownie uruchom ZX z jej obrazu sieciowego.

Komputer odtwarza materiał, a Spectrum pokazuje najnowszy dostępny kadr. Częstotliwość odświeżania zależy od sieci i czasu przesyłania ekranów. Dźwięk pozostaje na komputerze i domyślnie jest wyciszony. Niektóre filmy wymagają konta, potwierdzenia wieku lub dodatkowej weryfikacji. Wybierz wtedy inny film. Filtr nie gwarantuje usunięcia wszystkich reklam.

Wersje macOS ARM i Windows x64 mają biblioteki w pakiecie. Dla wariantu z własnym Pythonem użyj środowiska wirtualnego z Pythonem 3.11+ i wykonaj w nim **python -m pip install playwright==1.60.0 Pillow** przed startem panelu. Jeśli komputer nie ma Chrome ani Edge, przygotowanie odtwarzacza instaluje Chromium również do zwykłego WEB.


## Agenci AI

Przy zatrzymanej bramie otwórz **Agenci AI**. HOST to domyślne połączenie. Wybierz [logowanie do ChatGPT w oficjalnym kliencie](https://developers.openai.com/codex/auth/) z planem obsługującym Codex albo własny serwer zgodny z Chat Completions. Klucz API i abonament ChatGPT są rozliczane oddzielnie. Przycisk **Sprawdź logowanie** tylko odczytuje stan lokalnego klienta.

### ChatGPT z własnego abonamentu

Na komputerze z V-Bus zainstaluj [Codex CLI](https://learn.chatgpt.com/docs/codex/cli). W terminalu komputera wpisz `codex login`. Zaloguj się przez ChatGPT kontem z dostępem do Codex. [Obowiązują limity planu](https://help.openai.com/en/articles/11369540-using-codex-with-your-chatgpt-plan). W tym trybie nie potrzebujesz klucza API.

- Aby korzystać tylko z abonamentu, jako HOST wybierz **Abonament ChatGPT przez Codex CLI**.
- Aby zachować własny model, np. Qwen jako HOST, pozostaw jego konfigurację i kliknij **+ GPT**. Powstanie profil z gotową instrukcją i własną historią rozmowy. Kliknij **Sprawdź logowanie**, uruchom bramę, połącz ZX i wpisz `AGENT MODEL GPT`. Powrót do modelu domyślnego umożliwia `AGENT MODEL HOST`.

Sprawdzenie logowania potwierdza stan klienta. Pierwszą odpowiedź sprawdzisz przez `CHAT`. Zakończ rozmowę poleceniem `END`. W terminalu wypróbuj `AGENT ZNAJDZ BLAD W TRACE BUG`. Używa przykładu wbudowanego w OS V. Pytanie, kod i kontekst projektu mogą trafić do dostawcy. Nie wpisuj haseł ani danych prywatnych.

### Gotowe instrukcje

1. **GPT** pomaga obsługiwać warsztat OS V przez ChatGPT. **Z80** sprawdza koszty procedur, **DEBUG** analizuje ślad wykonania, **AY** pomaga z dźwiękiem, a **SCENA** z budżetem animacji. Każdy profil można edytować. Przyciskiem **+ Własny** utworzysz pusty profil. Nazwa zaczyna się literą i ma najwyżej 12 liter A–Z i cyfr. Napisz do 800 znaków instrukcji.
2. Możesz używać tego samego połączenia, co HOST, wskazać ChatGPT lub wybrać inny identyfikator modelu na skonfigurowanym serwerze API. Wszystkie profile API korzystają z jednego adresu i klucza. Dla usługi zdalnej z kluczem wymagany jest HTTPS.
3. Wybierz profil startowy. Ustawienia zapiszą się lokalnie przy udanym starcie bramy w zakładce **Połączenie**. Profile są jawne w settings.json. Żadne hasła ani klucze nie należą do ich opisu. Klucz API wpisuj tylko w polu klucza na czas sesji.
4. Na ZX wpisz `AGENT MODEL`, następnie np. `AGENT MODEL Z80`. Polecenie `CHAT` otwiera rozmowę, `END` ją zamyka. Wpisz `AGENT MODEL HOST`, aby wrócić do domyślnego połączenia.
5. Przy aktywnym Z80 użyj `AGENT DUET AY SPRAWDZ KOD` do dwóch analiz tylko do odczytu. Obaj dostawcy mogą otrzymać fragmenty wspólnego projektu. Każdy profil ma osobną historię CHAT w bieżącej sesji. Zatrzymanie bramy ją usuwa. Profile dzielą pliki, szkic i narzędzia warsztatu. Instrukcja profilu nie dodaje nowych uprawnień.

## Amiga MOD na jednym AY

W **Studio → Muzyka** wybierz własny plik MOD. Możesz też przeciągnąć plik w formacie `MOD.nazwa` na przycisk. Konwersja działa lokalnie przy zatrzymanej bramie. Odsłuch w przeglądarce przybliża brzmienie do 45 s. Wygenerowany TAP zawiera player dla ZX Spectrum 128K, niezależny od bramy. SPACE zatrzymuje odtwarzanie.

Aby pracować z ZX, przed startem bramy włącz **Folder Share**, **Pełne Studio** i usługę **MOD**. W starszej zapisanej konfiguracji zaznacz MOD ręcznie. Dodaj własny `UTWOR.MOD` w zakładce **Pliki**, kiedy brama działa. Jeżeli plik jest już w Share, wybierz **Do DIR**. Na ZX wpisz

    DIR
    SVC MOD UTWOR.MOD
    LAB SYNC UTWOR_SYNC.BIN KICK
    LAB SYNC

Wyniki konwersji wykonanej z ZX pozostają w sesji. Pobierz je z panelu przed zatrzymaniem bramy. W razie kolizji nazw sprawdź faktyczną nazwę w `DIR`.

| Plik | Znaczenie |
|---|---|
| `_AY.TAP` | BASIC i odtwarzacz, do sześciu banków na dane. Przy dłuższym strumieniu powstają osobne taśmy `_01.TAP`, `_02.TAP` itd. |
| `_AY.AYR` | 14 bajtów na ramkę, rejestry R0–R13 przy 50 Hz. FF w R13 pomija zmianę obwiedni. |
| `_SYNC.BIN` | Jeden bajt na ramkę. Maski szesnastkowe 80, 40, 20, 10 oznaczają odpowiednio start stopy, werbla, talerza i nuty w źródle. Dolne cztery bity podają największą głośność na wyjściu AY. |
| `_AY.TXT` | Czas, liczba taśm, ramki redukowane z czterech do trzech głosów oraz pominięte typy efektów. |

`LAB SYNC nazwa.BIN KICK` wpisuje do Studio poziom 15 na klatkach uderzeń i 0 poza nimi. Zastępuje poprzednią tabelę Studio. Możesz też wybrać SNARE, HAT, NOTE, ALL albo LEVEL. Kolejne okno wczytasz np. przez `LAB SYNC UTWOR_SYNC.BIN SNARE 8192`. Pozycje w analizie liczone są od początku danego okna. `AGENT READ CHECK SYNC` udostępnia agentowi narzędzie do sprawdzania poziomów i akcentów.

Pierwsza wersja obsługuje czterokanałowy [MOD ProTrackera](https://pollak.thebe.de/b/the-mod-format/) z 31 miejscami na próbki. Limit wynosi 2 MiB i 65 536 ramek. Nie wczytuje XM, S3M, IT ani ośmiokanałowych MOD. Odtwarza jeden przebieg i uwzględnia m.in. tempo, skoki, przerwania i pętle wzorców, głośność, arpeggio, portamento oraz vibrato. Część efektów jest przybliżona. Rozpoznanie rodzaju próbki i jej wysokości jest heurystyczne. Brzmienie powstaje z trzech generatorów tonu i jednego wspólnego szumu. Oryginalne próbki PCM pozostają w pliku źródłowym.

## Dodaj własną usługę podczas pracy ZX

W **Usługi** pobierz **Instrukcję dla agenta** lub przykład **KICKS**. Wybierz **Dodaj usługę** i wskaż jeden plik Python do 64 KiB. Zajrzyj do kodu. Zaufany moduł zatwierdź przez **Zainstaluj i włącz**. Uruchomi się na komputerze z uprawnieniami Twojego konta. W działającym OS V wpisz `SVC`. Po konwersji `SVC MOD LUNA.MOD` wpisz `SVC KICKS LUNA_SYNC.BIN`, żeby zobaczyć numery ramek z uderzeniami stopy.

Panel pamięta własne usługi poza katalogiem aplikacji i Share. Możesz je wyłączać, aktualizować i cofać ostatnią aktualizację bez rozłączania ZX. Wskazówki dla autora oraz test funkcji znajdziesz w `V-BUS-AGENT.md`.

## Kiedy V-Bus pracuje z wyprzedzeniem

W Commanderze ustaw kursor o wiersz przed archiwum ZIP w plikach sesji. V-Bus może już sprawdzać jego zawartość. Kolejny krok wykorzysta wynik tylko wtedy, gdy zgadzają się nazwa, plik i uprawnienia. Po zmianie kierunku brama bierze pod uwagę drugiego sąsiada. Mechanizm pomija folder Share i dysk lokalny. Uruchomienie programu nadal wymaga potwierdzenia.

Gdy program regularnie zmienia kąt w `GPU ORBIT` albo `GPU ROTATE`, brama oblicza jeden następny widok. Przy obrotach bryły potrzeba co najmniej 32 wierzchołków. Zmiana modelu lub kąta powoduje użycie bieżących parametrów. Przy nieregularnym ruchu brama czeka na ponowne ustalenie kroku.

Pod wykresem ruchu pojawią się liczniki po pierwszym wykorzystaniu przygotowanej odpowiedzi. „Gotowe” oznacza, że wynik czekał już na ZX. „W trakcie przy odbiorze” oznacza, że ZX poprosił o dane przed ukończeniem zadania. Liczniki dotyczą GPU i ZIP w bieżącej sesji. FLOW używa osobnych, jawnych zleceń aplikacji.

## Z80 i dane z usługi

W panelu **Usługi → Własne usługi** wybierz **SDK Z80 · RUN, WAVE i FLOW**. Rozpakuj archiwum. Po sprawdzeniu kodu dodaj moduł `Wave/wave.py` w tym samym panelu. Wyślij gotowy `WAVE.VAPP` przez Pliki do sesji ZX. Wpisz `VAPP WAVE`, udziel dostępu klawiszem U, następnie uruchom przez Y. Brama wylicza współrzędne krzywej. Z80 pobiera je w dwóch porcjach i sam stawia 2048 punktów na ekranie. Spacja wraca do systemu.

Pakiet zawiera źródło programu i `vdata.inc` do obsługi DATA/1. Program kontroluje czas oczekiwania, liczbę rekordów oraz ich format. Kod z przykładu można dostosować do innego źródła danych. Gdy zmieniasz moduł, otwórz kartę ponownie i udziel nowej zgody.

### FLOW na dwóch ekranach

1. Użyj `Wave/wave.py` z aktualnego SDK. Jeśli masz wcześniejsze WAVE, zaktualizuj je w panelu. FLOW 1.1 wymaga metody `LOOP`. Starsze programy nadal mają dostęp do `SURF` i `PATH`.
2. Prześlij `FLOW.VAPP` do sesji z karty Pliki. W OS V wpisz `VAPP FLOW`, wciśnij U i Y. Spacja kończy animację.
3. Przed startem V-Bus dostarcza 4096 bajtów parametrów na 1024 klatki. Z80 przechowuje je w banku 7 za ekranem, oblicza i rysuje 540 punktów na klatkę. Ekrany w bankach 5 i 7 zamieniają się rolami przy każdym odświeżeniu. W FuseX na profilu 128K daje to 50 kl./s przez całą pętlę. Podczas animacji program nie korzysta z sieci.
4. Czerwona ramka sygnalizuje błąd. Wróć spacją, sprawdź `NET`, wersję modułu WAVE oraz zgodę U na karcie FLOW.

## Game Lab na Spectrum

1. Wpisz `GAME` lub `SVC GAME`. `GAME 1`, `GAME 2` i `GAME 3` otwierają osobne projekty w profilu `VAPP USER`. Działają z lokalną bramą również bez internetu.
2. Klawiszami **Q/A** wybierz pole, **O/P** zmień wartość. Możesz zmienić model, prędkość, cel, szerokość bramki, kolor i liczbę okrążeń. **R** obraca model w podglądzie.
3. Naciśnij **T**. Wybierz bramkę klawiszami **O/P** i przesuń ją między pięcioma torami przez **Q/A**. Enter zatwierdza układ, **Z** cofa ostatnią zmianę.
4. **G** zapisuje projekt na bramie i buduje grę w plikach sesji. Naciśnij spację, wpisz polecenie z dolnego paska, zwykle `VAPP RUN1`, i naciśnij **Y** na karcie. Do pobrania własnej kopii służy karta Pliki. Po ponownym uruchomieniu bramy otwórz numer projektu i naciśnij **G**, aby odtworzyć pakiet w nowej sesji.
5. Steruj przez **O/P**, Sinclair 1 lub Kempston. Przelatuj przez turkusowe bramki albo omijaj czerwone zapory. Liczy się środek pojazdu. Po trzech błędach kończy się próba. **M** lub fire powtarza trasę, spacja kończy grę.

Vector Run 1.1 wymaga bramy w wersji 2.0.0-dev.19 lub nowszej. W SDK
znajdziesz `VG_BATCH`, które oblicza do 32 ujęć modelu w jednym wywołaniu.
Polecenie `VGUI FORM G 0 23` tworzy formularz i od razu zwraca pierwszy
i ostatni wiersz ekranu. Podczas wyścigu ZX sam steruje grą i rysuje
na zmianę w bankach 5 i 7.

### Własny kod Z80

`GAME CODE` umieszcza w pustym buforze ASM prostą grę na refleks. Wpisz `ASM`, potem `LIST`. Wiersz `110 LD BC,2000` przyspieszy ruch. Wpisz `END`, potem `GAME BUILD`. Uruchom wynik przez `VAPP CODE1` i **Y**. Naciśnij **M**, gdy turkusowy znacznik znajdzie się nad żółtym. Zielona ramka oznacza trafienie. Spacja kończy próbę.

`GAME BUILD` składa także własny program z bieżącego bufora ASM. Zapisuje kolejne pliki CODE z rozszerzeniami ASM i VAPP w sesji. Start pod $C000, wyjście przez RET. Zachowaj kopie przed zamknięciem bramy. Pakiet deklaruje trzy urządzenia lokalne. VGPU oblicza projekcję i oświetlenie, VMEM udostępnia 64 banki po 16 KiB i 64 KiB pamięci podręcznej na hoście, VGUI obsługuje formularze. Dane VGPU, VMEM i VGUI są prywatne dla uruchomienia gry. W SDK znajdziesz instrukcje, źródła RUN i procedurę FastLine.

## App Maker w VGUI

1. Wpisz **VGUI** i naciśnij Enter. Skrót **GUI** również działa. Wybierz **SYSTEM → VAPP → + APP MAKER**. Do pierwszej próby wybierz **TRY EXAMPLE**. Gra Timing nie zmienia bufora ASM.
2. Przy własnym kodzie wybierz **CURRENT ASM** albo dodaj plik do sesji ZX w panelu Pliki na bramie. Z otwartego edytora z kodem przejdziesz bezpośrednio przez **+ VAPP**. Włącz usługi FILES i VAPP, a dla źródeł także ASM.
3. Zmień nazwę pliku, tytuł, autora i wersję. W **COVER** zobaczysz automatyczną okładkę lub wybierzesz własny SCR o rozmiarze 6912 bajtów. W **MANUAL** dodaj wskazówki i zatwierdź przez APPLY. **Z80 ONLY** nie prosi o usługi. Drugi wariant deklaruje VGPU, VMEM i VGUI dla programów, które korzystają z tych urządzeń.
4. **CREATE VAPP → YES** tworzy nowy plik sesji. Na karcie wybierz **OPEN** i naciśnij **Y** tylko dla zaufanego programu. W Timing spróbuj nacisnąć M nad złotym polem. Spacja kończy grę. Pobierz pakiet z panelu Pliki przed zatrzymaniem bramy.

Kod Z80 musi startować pod adresem $C000 i mieścić się w 16 KiB. Przy wyjściu odtwórz stos, bank 0, ekran podstawowy, ROM 1 i IM 1. Wykonaj DI i RET. Obsługiwane są BIN bez nagłówka, źródło zgodne z asemblerem OS V, TAP w formacie aplikacji OS V i para bloków nagłówek CODE oraz dane pod $C000. Kreator sprawdza strukturę pakietu. Autor programu odpowiada za poprawne wyjście.

W katalogu z app_maker.py możesz zbudować pakiet również z wiersza poleceń komputera. Użyj Pythona z paczki albo środowiska portable z zainstalowanymi zależnościami.

    python3 -IB app_maker.py HELLO.BIN --title "Hello" --author "Varna"
    python3 -IB app_maker.py HELLO.ASM -o HELLO2.VAPP --cover START.SCR --manual HELP.TXT --version 1.1.0

Plik instrukcji powinien mieć do 8192 bajtów ASCII. Opcja --graphics deklaruje trzy lokalne urządzenia graficzne. Kreator nie nadpisuje istniejących plików. Przy zaawansowanych pakietach z własną listą usług i zasobów skorzystaj z pack.py w VAPP SDK.

## Twoje aplikacje VAPP

Wpisz `VAPP`, aby zobaczyć bibliotekę. W standardowym pakiecie przy włączonych usługach znajdziesz **EARTH**, **RIFT** i **RUN** na obsługiwanych komputerach. Do tych aplikacji wystarczy domyślny profil gracza, a folder Share może pozostać wyłączony.

* `VAPP RIFT` otwiera kartę gry. Brama renderuje obraz lokalnie i może działać bez internetu.
* `VAPP EARTH` otwiera obserwatorium. Komputer potrzebuje dostępu do internetu, aby pobrać dane.
* W obu przypadkach **U** udziela dostępu do usługi na jedno uruchomienie. Potwierdź start klawiszem **Y**. Spacja wraca do OS V.
* `VAPP RUN` otwiera dołączony Vector Run. Polecenie `GAME` uruchamia edytor tras.

Własny pakiet dodaj w zakładce **Pliki** przy włączonym **Share**. Otwórz ponownie `VAPP`. Q/A wybiera pozycję, Enter pokazuje kartę, I otwiera instrukcję, C okładkę, a H wyniki, jeśli gra je udostępnia. B cofa, spacja kończy przeglądanie. `VAPP NAZWA` prowadzi prosto do karty NAZWA.VAPP. Aby zmienić profil, wpisz np. `VAPP USER ACE`. Uruchamiaj tylko zaufane pakiety. Zapisz otwartą pracę, ponieważ program może nadpisać RAM komputera.

Jeśli po aktualizacji widzisz starszą aplikację, sprawdź kolumnę **SOURCE** w `VAPP`. Plik o tej samej nazwie z **SHARE** lub **SESSION** ma pierwszeństwo przed **SYSTEM**. Sprawdź też w zakładce **Usługi**, czy wcześniej dodana usługa o tym samym identyfikatorze zajmuje miejsce wbudowanej.

Program pracuje w trybie APP, a powrót do OS V wymaga RET. Kod sam wywołuje funkcje zapisu i odczytu. Dane gry pozostają w pliku Games/vapp.sqlite3 w prywatnym katalogu V-Bus poza Share. Zmiana pseudonimu wybiera inny zapis. Wyniki i duchy dotyczą tej samej wersji pakietu i dnia UTC na tej samej bramie. Pseudonim służy wyłącznie do wyboru profilu. Przy aktualizacji dodaj nowy plik i wybierz nową wersję z biblioteki. Stare zapisy pozostają dostępne przy zgodnym ID i numerze formatu zapisu.

Na karcie aplikacji z opcją T można poprosić skonfigurowany model o dodatkowe wyzwanie. Dopiero naciśnięcie T wysyła do niego początek instrukcji aplikacji, maksymalnie 512 znaków. Do zwykłej gry wystarczy połączenie z V-Bus. Specyfikację pakietu, plik vapp.inc i narzędzie do pakowania zawiera SDK VAPP.


## Zmierz pierwszy program na Spectrum

1. Włącz w panelu pliki startowe i uruchom bramę. Po połączeniu wpisz `DIR` i odszukaj `V.ASM`.
2. Wpisz TRACE WATCH V.ASM. W BUS możesz też wybrać kartę 3, wskazać plik ASM i nacisnąć W. Zatwierdź gotowy wiersz klawiszem Enter.
3. Porównaj liczbę taktów, procent ramki i cztery adresy o największym łącznym czasie. Pomiary wykonuje symulator Z80 na hoście dla brytyjskiego Spectrum 128K, od taktu 14361, z kodem pod $C000 kolejno w bankach 0 i 1. Na wynik wpływają także adresy danych. Pomiar jednej fazy obrazu nie wyznacza najgorszego czasu.
4. Włącz Share, zapisz tam własny plik np. LOOP.ASM i wpisz TRACE WATCH LOOP.ASM. Zmień plik na komputerze i zapisz. Ekran ZX odświeży się automatycznie. Jeśli plik ma błąd, zobaczysz opis i ostatnie poprawne wyniki. Nazwa z Share ma pierwszeństwo przed kopią w DIR. Po otwarciu widok trzyma się tego samego źródła.
5. O porównuje dostępne optymalizacje na czterech zestawach danych. Gdy pojawi się szybsza wersja, S zapisuje kopię FAST_n.ASM w DIR. Sprawdź flagi i synchronizację. Cztery próby nie gwarantują równoważności. B buduje bieżące źródło. Spacja wraca do terminala.

LAB BUILD V.ASM tworzy w DIR pliki BIN, TAP i TXT z symbolami. Kolejne kompilacje dostają nowe numery. Bez nazwy LAB BUILD i TRACE WATCH korzystają z edytora. W LAB HISTORY znajdziesz ostatnie 12 kompilacji bieżącej sesji. LAB RESTORE 1 tworzy kopię źródła pod nową nazwą. Przed zatrzymaniem bramy pobierz potrzebne pliki z panelu. Źródła ASCII do 16 KiB, kod jednego banku. Symulator czeka na RET do 12 000 instrukcji. Pętle bez końca i operacje wejścia lub wyjścia mogą uniemożliwić pomiar. Możesz nadal zbudować poprawnie złożony program.

## Dwa Spectrum przez V-Link

Na każdej stacji uruchom osobną bramę. W panelu startowym rozwiń V-Link, wybierz stacje A i B i wprowadź ten sam losowy kod wygenerowany w panelu. Przenieś go bezpiecznie przed uruchomieniem. Brama trzyma go w pamięci na czas sesji. Na dwóch komputerach połącz lokalne porty przez jeden tunel SSH. Na A wykonaj poniższą komendę z własnym kontem i nazwą B. Usługa SSH na B musi zezwalać na przekierowania.

    ssh -N -L 127.0.0.1:23831:127.0.0.1:23831 -R 127.0.0.1:23830:127.0.0.1:23830 user@host-B

Zostaw tunel otwarty. Każdy ZX łączy się ze swoją bramą. LAB PING sprawdza połączenie bram. TRACE LINK otwiera wspólną planszę. Użyj 6, 7, 9 i 8 do ruchu, 0 do rysowania, T do rozmowy i spacji do powrotu. Wyślij edytor przez LAB PUSH ASM. Po stronie B sprawdź LAB IN i otwórz TRACE WATCH A.ASM. Gdy chcesz otrzymać kolejną wersję o tej samej nazwie, zwolnij wpis przez LAB TAKE A.ASM i zachowaj dotychczasową kopię. Współpracuj tylko z zaufanym partnerem.

## Urządzenia dla programów VAPP

LAB DEVICES pokazuje skróty. W programach można korzystać z zegara, obliczeń geometrii, parametrów dźwięku AY i małego dysku danych. Dostęp do AI, V-Link, pojedynczego kadru CAM oraz wtyczek wymaga U na karcie aplikacji przed Y. U udziela zgody na wszystkie zadeklarowane urządzenia zewnętrzne na jedno uruchomienie. Program może wtedy przesyłać dane, a wybrany model może naliczyć opłatę za maksymalnie trzy pytania. Zawsze uruchamiaj wyłącznie zaufany kod. Identyfikator pakietu nie jest podpisem autora.

W Studio wybierz obraz albo zrób zdjęcie. Sprawdź podgląd i kliknij „Udostępnij kadr CAM”. Do bramy trafia pojedynczy ekran SCR. „Wycofaj” zatrzymuje udostępnianie kolejnych odczytów. Aplikacja może dokończyć rozpoczęty odczyt. Brama nie zapisuje kadru na dysku.

W osobnym VAPP SDK znajdziesz vbus.inc i przykład ORBIT.VAPP. Włącz Share, dodaj ten plik przez panel i uruchom VAPP ORBIT. Naciśnij Y. Enter zmienia kąt, spacja kończy. Aplikacja przesyła tylko parametr kąta, a host oblicza i zwraca piksele.

## V-Stage / Meridian

1. Włącz bramę i uruchom OS V jak zwykle. W V-Stage kliknij **Dodaj do sesji ZX**. Plik zostaje w sesji. Możesz zostawić Share wyłączone.
2. Na ZX wpisz **VAPP STAGE**, potem Y. Gdy zobaczysz status ZX ONLINE, dotknij Fala, Puls lub Biegun. Spacja wraca do OS V. W małym oknie panelu widzisz symulację ruchu. Dwa podglądy V-Ghost powstają z kodu maszynowego.
3. Kliknij **Nagraj**. Z80 zeruje fazę obrotu i dźwięku. Zmieniaj ustawienia, zatrzymaj nagrywanie i pobierz TAP. Wczytaj go przez Tape Loader zwykłego 128K. Mikrokomputer odtwarza oryginalną miniaturę AY i obraz z dwóch banków lokalnie, w pętli. Limit wynosi 400 zmian lub 120 sekund. Zamknięcie panelu lub rozpoczęcie nowego nagrania usuwa poprzednie ujęcie z pamięci. Przy dwóch połączonych stacjach przycisk **Przekaż V-Link** wysyła plik do skrzynki partnera. Na drugiej stacji użyj LAB IN i LAB TAKE z nazwą pokazaną na ekranie.
4. **V-Scope** pokazuje czas w taktach dla czterech pierwszych klatek renderera, od czystej pamięci. Wykres rozdziela AY, czyszczenie wraz z atrybutami oraz rysowanie. Kreska oznacza 70 908 taktów. Obliczenia dotyczą kodu Meridian. V-Ghost wykonuje go w prywatnej kopii pamięci 128K wraz z symulacją opóźnień ULA. Wariant B zmienia gęstość. Przyjęty limit 110 000 T zostawia zapas na obsługę programu. Mierzona szybkość transmisji klatek w panelu pochodzi osobno z numerów potwierdzonych przez ZX. Licznik spóźnień to bajt, zawija się po 255. Przerwania zablokowane podczas operacji firmware mogą umknąć licznikowi. **Zapytaj Abrahama** przekazuje wybranemu modelowi jedynie wyniki pomiaru.
5. **V-Motion** działa po wybraniu lokalnego adresu bramy i otwarciu pilota na 15 minut. Używaj zaufanego Wi-Fi. Kto ma tymczasowy adres z kodu QR, może zmieniać tylko prędkość i kąt. Ruch palca działa po HTTP. Czujniki wymagają bezpiecznego kontekstu i pozwolenia telefonu. Opcjonalny plik motion.pem obok settings.json zawiera łańcuch certyfikatów i klucz TLS dla tego IP, zaufany przez telefon. Nie udostępniaj go. Zamknij pilot po użyciu.
6. **V-Voice** w zakładce Agenci AI działa po włączeniu odczytu. Zostaw otwartą kartę. Odczyt obejmuje nowe odpowiedzi modelu w CHAT oraz komentarze V-Scope. Używa polskiego głosu lokalnego przeglądarki lub programu Piper. Dla Piper umieść w prywatnym katalogu obok settings.json plik voice.json ze ścieżkami bezwzględnymi w polach piper (program piper albo piper.exe) i model (plik .onnx). Nie umieszczaj ustawień w Share.

### Transmisja Meridian

VAPP deklaruje GPU. Polecenie GPU STAGE wydaje jednorazowy identyfikator ważny przez 15 s. Drugi strumień TCP na tym samym porcie obsługuje wyłącznie małe komunikaty. VS2 korzysta z 7 bajtów raportu oraz 13 bajtów odpowiedzi. Starszy VS1 pozostaje zgodny w trybie solo. W czasie pracy sceny gniazdo ZX jest zajęte. Parametry ostatniego potwierdzonego kadru pozostają w programie po rozłączeniu. Aby ponownie podłączyć sterowanie, wróć spacją i uruchom VAPP STAGE ponownie. Podobnie jak reszta protokołu ZX to łącze do sieci zaufanej.

## V-Duet · dwa Spectrum

Ustaw dwa ekrany obok siebie. Każdy ZX Spectrum 128K z interfejsem Spectranet pracuje z osobną bramą V-Bus. Zacznij od dwóch egzemplarzy tej samej wersji. Na każdej stacji możesz też użyć lokalnego emulatora. Kolor, głośność i położenie sfery oblicza Z80. Wirtualna scena ma 512 × 192 piksele.

1. W **Połączenie → V-Link** wybierz A dla lewego komputera i B dla prawego. Wygeneruj wspólny kod i wprowadź go na drugiej stacji. Przy dwóch hostach zestaw tunel z instrukcji obok kodu. Uruchom obie bramy. Polecenie `LAB PING` na ZX pozwala sprawdzić łącze.
2. Na każdej stacji przejdź do **V-Stage**, wybierz **Dodaj do sesji ZX** i **Włącz duet**. Na każdym Spectrum wpisz `VAPP STAGE` i potwierdź Y. Jeżeli w sesji został stary STAGE.VAPP, zapisz go pod inną nazwą i wczytaj bieżące wydanie.
3. Zaczekaj na napis **Dwa ZX online**. Wybierz **Fala** na stacji A. Sfera przekracza środek panoramy, a dźwięk przesuwa się między dwoma układami AY. Podgląd w panelu jest symulacją. Bez drugiej maszyny wybierz **Podejrzyj panoramę**.
4. Przejdź do trybu solo na obu stacjach, żeby znów sterować nimi osobno lub nagrać TAP. Spacja na ZX wychodzi z animacji do OS V.

Stacja B pobiera parametry oraz fazę od A przez uwierzytelniony V-Link. Porty połączeń między bramami pozostają lokalne. Opóźnienie RTT dotyczy bram. To synchronizacja programowa, więc ekrany mogą rozminąć się o klatkę lub więcej. Krótkie przerwy maskuje lokalne odliczanie. Po dłuższej utracie partnera brama przywraca lokalny obraz. W razie zerwania połączenia ZX z jego własną bramą wyjdź spacją i uruchom aplikację ponownie. V-Scope mierzy podstawowy renderer solo. Narzut duetu nie wchodzi do tego wyniku.

## V-Sense · ruch i dźwięk

W zakładce **V-Stage** wybierz **Kamera** albo **Mikrofon**. W duecie zrób to na stacji A. Porusz dłonią na spokojnym tle. Poziome położenie ruchu zmienia szybkość obrotu, pionowe zmienia nachylenie. Mikrofon reaguje na bieżący poziom i jego średnią. Gdy głośnik stoi blisko mikrofonu, na czas próby wybierz Cisza w Reakcja na AY.

Rozpoznawanie ruchu opiera się na różnicach kolejnych klatek. Obraz i dźwięk zostają w przeglądarce. **Wyłącz** zwalnia urządzenie. Zmiana karty również zatrzymuje odczyt. W pilocie telefonu kamera i mikrofon wymagają zaufanego HTTPS oraz zgody użytkownika. Przy zwykłym HTTP pozostaje sterowanie palcem.

## V-Doctor · sprawdź własną procedurę

W **Studio** pod polem Asembler Z80 użyj **Sprawdź kod**. Przycisk **Zbadaj szkic ZX** analizuje aktualną zawartość edytora OS V. Na samym Spectrum wpisz `LAB DOCTOR` lub `LAB DOCTOR 25 12000`. Druga postać przyjmuje 25 albo 50 kl./s oraz rezerwę taktów na każde przerwanie. Przy 25 kl./s odejmujemy ją dwukrotnie.

Przykład do wklejenia w Studio

    PUSH HL
    LD A,0
    OR A
    LD ($5800),A
    POP HL
    RET

Raport pokazuje głębokość stosu od $BFFE, liczbę zmienianych adresów ekranu, koszt ULA i najdroższe instrukcje. Porównuje wykonanie od $C000 w bankach 0 i 1 dla kilku faz startu. Szybszy wariant można pobrać oddzielnie. Porównanie obejmuje końcowe rejestry z flagami i RAM poza kodem w czterech próbach. Zawsze zweryfikuj własne dane i zależności czasowe.

Badamy wywoływalny fragment kończący się RET, bez przerwań. Raport zatrzyma się przy operacji portowej, zapisie do kodu lub adresu powrotnego, wyjściu poza badany fragment, nieprawidłowym stosie albo limicie kroków. Wskaże m.in. popularny przypadek blokady banków przy OUT (C),A do $7FFD. To pomiar wybranych ścieżek wykonania. Nie uruchamia kodu na podłączonym ZX ani nie modyfikuje źródła.

Przy podłączonym modelu możesz też wpisać `AGENT DOCTOR 25 12000` albo poprosić naturalnym językiem o sprawdzenie stosu i czasu wykonania szkicu. Agent ma do dyspozycji narzędzie DOCTOR i bada kopię kodu. Wybór narzędzia zależy od modelu. Bezpośrednie `LAB DOCTOR` działa lokalnie i nie wymaga modelu. Polecenie `AGENT DUET` ma inne zastosowanie, służy do konsultacji dwóch modeli.

## V-Wire · wektory w OS V

Na ZX wpisz `LAB VECTOR`, potem `VAPP WIRE` i Y. Jeśli nazwa była zajęta, użyj nazwy z komunikatu. P wstrzymuje, I daje krok w pauzie, O odwraca kierunek, spacja kończy. `LAB VECTOR HELP` pokazuje warianty. Polecenie `LAB WIRE` zachowuje swoją funkcję sieciową.

W panelu **V-Stage → V-Wire** wczytaj OBJ lub wybierz OS V, kostkę, Deltę albo Jon. Zmień obroty i promień. **Zbuduj i zmierz** porównuje po cztery wymagające klatki dla każdego trybu widoczności w symulacji Z80 z opóźnieniami ULA. Auto dobiera 50 lub 25 kl./s. Zapas uwzględnij przy dodawaniu własnego kodu. Na ZX renderer oblicza położenia wierzchołków i rysuje naprzemiennie na ekranach 5 i 7. Spóźnioną klatkę pokaże dopiero po kolejnym przerwaniu.

Wypróbuj `LAB VECTOR ION 36 ZOOM HIDE`. ZOOM rozpoczyna płynne powiększanie od zera i powrót do zera. HIDE zasłania krawędzie za ścianami. Oba parametry są opcjonalne i niezależne. Na ZX naciśnij Z, aby włączyć albo zatrzymać automatyczną zmianę wielkości. Przytrzymaj A lub S, aby ręcznie zmniejszyć lub powiększyć bryłę. H przełącza widoczność, gdy model zawiera ściany. Własne nieprzezroczyste ściany zapisz w OBJ wierszami f. Odcinki l same nie zasłaniają innych linii. Limit widoczności to 128 trójkątów i dostępna pamięć na maski. W razie braku miejsca wyłącz ukrywanie albo uprość model.

Wpisz w osobnych wierszach `v -1 -1 0`, `v 1 -1 0`, `v 0 1 0` i `f 1 2 3`. To pierwszy obracający się trójkąt. Model w szkicu edytora zbudujesz przez `LAB VECTOR DRAFT`. Plik WIRE.TXT w DIR przetworzysz przez `LAB VECTOR WIRE.TXT`. Agent ma narzędzie VECTOR do pomiaru kopii modelu. Pliki dodasz do sesji z panelu lub poleceniem LAB VECTOR.

SDK Z80 zawiera źródło wybranego modelu do sjasmplus, procedurę linii wire.inc, plik VAPP i TAP. Taśma działa również bez V-Bus na Spectrum 128K w trybie 128. Więcej szczegółów zawiera README.md w SDK.
