# Zainstaluj OS V 3.0.5 i V-Bus na moim komputerze

To zadanie dla agenta z dostępem do komputera. Wykonaj instalację, skonfiguruj bramę, uruchom Spectrum i sprawdź połączenie. Odpowiadaj w moim języku. Na koniec zostaw działający zestaw oraz krótką instrukcję ponownego startu i dodawania usług. Jeśli później poproszę tylko o nową usługę, zacznij od punktu 6, bez ponownej instalacji.

**Cel pierwszego uruchomienia** to działające `NET`, wyświetlenie `OSV.SCR` i otwarcie `VGUI` na ZX. Sama karta z panelem oznacza dopiero pierwszy etap.

## 1. Dobierz wariant i zachowaj dotychczasową pracę

- Sprawdź system, architekturę procesora, zainstalowany V-Bus, emulator, rodzaj interfejsu (Spectranet czy Spectranext) i wersję Pythona. Domyślnie uruchom wszystko lokalnie na jednym komputerze. Jeżeli wskazałem fizyczny ZX lub oddzielny host, wybierz LAN. Nie zmieniaj konfiguracji aktywnej sesji bez zapisania jej plików.
- Pracuj z konta użytkownika, w nowym katalogu, np. `OS-V-3.0.5` w moim katalogu domowym. Zachowaj starsze wydanie. Jeśli ta wersja już działa, sprawdź jej stan i użyj jej. Nie uruchamiaj drugiej bramy. Nie wyłączaj zabezpieczeń systemu, nie zmieniaj routera i nie zapisuj firmware na fizycznym sprzęcie.
- Przy aktualizacji najpierw wyeksportuj potrzebne pliki z sesji i zrób prywatną kopię profilu bramy. Na macOS znajdziesz go w `~/Library/Application Support/OS V-Bus`, na Windows w `%LOCALAPPDATA%\OS V-Bus`, a na Linuksie w `$XDG_DATA_HOME/OS V-Bus` lub `~/.local/share/OS V-Bus`. Zachowaj ustawienia, projekty, własne moduły i Share. Nie wysyłaj ich do sieci. Jeśli zatrzymanie przerwie czyjąś pracę, uzgodnij moment z właścicielem.
- Gdy brakuje uprawnień, pliku ROM albo fizycznego dostępu do klawiatury ZX, wykonaj pozostałe kroki. Wskaż dokładnie, jakiej czynności potrzebujesz od właściciela. Nie deklaruj wyniku, którego nie widziałeś.

## 2. Pobierz jedną paczkę z projektu

[Strona wydań](https://spectrumv.pl/pl/#download) · [Sumy SHA-256](https://spectrumv.pl/downloads/v3.0.5/SHA256SUMS) · [Pierwszy start](https://spectrumv.pl/downloads/v3.0.5/tools/START-HERE.html)

- [OS-V-Bus-3.0.5-macOS-arm64.zip](https://spectrumv.pl/downloads/v3.0.5/OS-V-Bus-3.0.5-macOS-arm64.zip)
  SHA-256 `b999e3b93ac1221c599a8ef9fce5c0c89f897a55ff2251fb4f15c0587daa35ab`
- [OS-V-Bus-3.0.5-Windows-x64.zip](https://spectrumv.pl/downloads/v3.0.5/OS-V-Bus-3.0.5-Windows-x64.zip)
  SHA-256 `e226d790f0024a783c7179a6c3cbde96bf46dc7bb9d95bcf3897180434af0ec2`
- [OS-V-Bus-3.0.5-portable.zip](https://spectrumv.pl/downloads/v3.0.5/OS-V-Bus-3.0.5-portable.zip)
  SHA-256 `79a344d912fbac9ca90865bf65156f884674bc6105cad93c825fa4e3e836c1c6`

Wybierz Windows x64 na Windows 10/11 x64, macOS arm64 na Macu Apple Silicon. Na Linuksie, Macu Intel lub innym hoście z działającym Pythonem 3.11+ wybierz portable. Wersja przenośna wymaga zgodnych zależności dla funkcji dodatkowych. Zachowaj jedną wersję OS V i bramy. Jeżeli szukasz nowszego wydania, pobierz aktualny [prompt projektu](https://spectrumv.pl/pl/instal_osv_script.md) i sprawdź zgodność z ofertą strony.

1. Pobierz ZIP i manifest przez HTTPS. W PowerShell użyj `Invoke-WebRequest -Uri $url -OutFile $zip`, na macOS lub Linuksie `curl -fL --retry 2 -o "$zip" "$url"`. Zmienne ustaw na pełny URL z listy i nową lokalną ścieżkę. Zachowaj nazwę pliku.
2. Przed rozpakowaniem porównaj SHA-256 pobranego pliku z wpisem o dokładnie tej nazwie w manifeście i z sumą powyżej. Użyj `Get-FileHash -Algorithm SHA256 -LiteralPath $zip`, `shasum -a 256 "$zip"` albo `sha256sum "$zip"`. Różnica, brak wpisu lub strona HTML zamiast ZIP oznacza przerwanie instalacji tego pakietu.
3. Wyodrębnij całość do pustego katalogu. Użyj `Expand-Archive -LiteralPath $zip -DestinationPath $dest`, `ditto -x -k "$zip" "$dest"` na Macu albo `unzip "$zip" -d "$dest"`. Nie mieszaj plików ze starszej instalacji. W folderze `OS V-Bus` znajdziesz program. W wydaniach z dołączonym Pythonem zachowaj razem launcher, `app` i `runtime`. Otwórz `app/START-HERE.html` lub w portable `START-HERE.html`.

## 3. Uruchom test, a potem panel

W katalogu `OS V-Bus` wybierz jeden blok. Wykonuj polecenia osobno. Po `--version` oczekuj `OS V + V-Bus 3.0.5`, po `--smoke-test` komunikatu `PASS OS V-Bus`. Jeśli test nie przejdzie, odczytaj błąd i usuń przyczynę przed startem. Ostatnie polecenie trzyma proces na pierwszym planie. Uruchom je w osobnym terminalu, który zostanie otwarty dla użytkownika.

**macOS Apple Silicon**

```sh
./Start.command --version
./Start.command --smoke-test
./Start.command
```

**Windows x64 · PowerShell**

```powershell
.\Start.cmd --version
.\Start.cmd --smoke-test
.\Start.cmd
```

**Portable · Linux / macOS**

```sh
python3 -m venv .venv
.venv/bin/python -IBu -X utf8 main.py --version
.venv/bin/python -IBu -X utf8 main.py --smoke-test
.venv/bin/python -IBu -X utf8 main.py
```

**Portable · Windows PowerShell**

```powershell
py -3.12 -m venv .venv
.\.venv\Scripts\python.exe -IBu -X utf8 main.py --version
.\.venv\Scripts\python.exe -IBu -X utf8 main.py --smoke-test
.\.venv\Scripts\python.exe -IBu -X utf8 main.py
```

Portable korzysta z osobnego środowiska. Wybierz dostępny Python 3.11 lub nowszy, najlepiej 3.12. Jeśli `python3` jest starszy, wskaż właściwy interpreter. Na Windowsie podstaw zainstalowaną wersję w `py -3.12`. Jeśli brakuje Pythona, użyj [python.org](https://www.python.org/downloads/) lub menedżera pakietów systemu. Nie instaluj zależności globalnie.

- Otwórz adres wypisany przez proces, domyślnie [lokalny panel](http://127.0.0.1:23828/). Zamknięcie karty pozostawia proces uruchomiony. Jeśli port panelu zajmuje inny program, użyj `--port 23829` tylko dla panelu. To nie zmienia portów ZX.
- **Połączenie → Emulator lokalny** ustawia bramę i klienta na `127.0.0.1`. Jeżeli jeszcze nie znasz adresu sprzętowego ZX, najpierw wykonaj kroki 1–3 z 4B. Dla sprzętu wybierz **ZX Spectrum**, prywatny IPv4 komputera z bramą oraz oddzielny IPv4 ZX z konfiguracji interfejsu lub DHCP. Na sprzęcie `127.0.0.1` wskazuje sam ZX. Ruch ZX jest jawny. Użyj zaufanej sieci. Ewentualny dostęp do UDP 16384 (rozruch TNFS) i TCP 23826 (V-Bus) ogranicz do IP tego ZX. Panel zostaje na komputerze.
- **Usługi** → włącz rozruch TNFS, zestaw startowy, INFO, ZIP i Z80. Do pracy z plikami włącz Folder Share, do zapisu kodu Projekty i pamięć. Pozostaw AI wyłączone przy pierwszym teście. **Połączenie → Uruchom bramę**. Sprawdź, czy panel pokazał trzy wiersze startowe. Jeśli nie możesz klikać w panelu, podaj użytkownikowi te nazwy i kolejność.
- Bez dostępu do przeglądarki do ostatniego polecenia startowego możesz zamiast panelu dopisać `--text --local` lub `--text --lan IP_HOSTA IP_ZX`. Podstaw rzeczywiste adresy. Ten tryb nie otwiera HTTP i korzysta z zapisanych ustawień. W LAN pozostaw zarządzanie z ZX wyłączone, chyba że właściciel wyraźnie chce je włączyć na tę sesję. Nie uruchamiaj obu trybów jednocześnie.

## 4. Uruchom ZX Spectrum 128K z interfejsem sieciowym

**Na jednym komputerze przejdź przez 4A i 4C. Na prawdziwym ZX wykonaj 4B i 4C.** OS V 3.0.5 sprawdza obecność [interfejsu Spectranext (SPX)](https://docs.spectranext.net/api/detect). Klasyczny Spectranet potrafi pobrać pliki przez TNFS, ale sam ten test nie potwierdza zgodności z OS V. W zwykłym Fuse 1.10.2 z firmware R1002.1 po pobraniu systemu pojawia się `CHECK SPX INTERFACE`. Dla tej wersji OS V wybierz FuseX.

### 4A. FuseX na komputerze

1. Zachowaj pracę i kopię profilu. Jeśli mam działający FuseX z obsługą SPX, użyj go. W przeciwnym razie pobierz [FuseX 1.10.2-fusex-0.1 z wbudowanym Spectranext 2.1](https://github.com/speccytools/fusex/releases/tag/1.10.2-fusex-0.1). W sekcji **Assets** wybierz jeden plik. Porównaj jego SHA-256 z polem `digest` odpowiedniego pliku w [metadanych wydania](https://api.github.com/repos/speccytools/fusex/releases/tags/1.10.2-fusex-0.1). Emulator instaluje się oddzielnie od V-Bus.
   - **macOS** — otwórz DMG, skopiuj `FuseX.app` do Aplikacji i uruchom. Jeśli macOS zatrzyma aplikację, sprawdź źródło i podpis. Nie wyłączaj ochrony systemu.
   - **Windows x64** — rozpakuj cały ZIP Windows x64 do nowego folderu i uruchom `fuse.exe` z tego folderu. Zostaw obok katalog `roms`. Plik wykonywalny ma taką nazwę również w FuseX.
   - **Linux x86_64** — w katalogu pobierania wykonaj `flatpak install --user --bundle ./FuseX-1.10.2-fusex-0.1.flatpak`, potem `flatpak run org.speccytools.FuseX`. Przy braku środowiska sprawdź dostępność `org.gnome.Platform//50`. Na innej architekturze poszukaj zgodnego wydania FuseX.
2. Wybierz brytyjski **Sinclair ZX Spectrum 128K (Toastrack)**. W macOS otwórz **FuseX → Preferences… (⌘,) → Machine → Spectrum 128K**. W interfejsie z menu **Machine → Select…** użyj tej pozycji (F9). Sprawdź obie strony ROM `128-0.rom` i `128-1.rom` po 16 KiB. Zachowaj ROM-y dostarczone z emulatorem lub użyj odpowiednich własnych kopii.
3. Na Macu w **Preferences → Peripherals → Mass storage/ROM Interfaces** wybierz **Spectranext**. W wersjach z **Options → Peripherals → General…** zaznacz **Spectranet**. W obu przypadkach **Spectranet disable ma być odznaczone**. Ta opcja blokuje automatyczne włączanie ROM-u przy starcie. Zatwierdź i wybierz **Machine → Reset**.
4. Szukaj nagłówka `Alioth Spectranet (Spectranext)` i menu `Spectranext`. Jeśli widzisz je od razu, firmware już działa. Nie wgrywaj `installer.tap`, nie zeruj konfiguracji i nie włączaj debuggera. Gdy brakuje nagłówka, sprawdź wybór interfejsu, ewentualny konflikt z inną przystawką ROM i obecność `spectranet.rom` w oryginalnym pakiecie FuseX. Przetestuj czysty profil bez starej migawki.
5. W menu **Spectranext** wybierz **48 BASIC** i naciśnij Enter. Model komputera pozostaw **128K**. Jeśli firmware otworzył już BASIC z obsługą `%`, zostań w nim. Przy lokalnej emulacji `IP: 255.255.255.255` lub `ZX IP UNASSIGNED` nie wyklucza połączenia. Najpierw wykonaj 4C z adresem `127.0.0.1`. Nie przepisuj adresu routera ani nie zmieniaj DHCP na komputerze.

### 4B. Fizyczny Spectrum 128K

1. Sprawdź model interfejsu i wersję firmware na ekranie startowym. Sprawdź przełączanie banków 128K, obsługę SPX, rozszerzenia BASIC-u i TNFS. System potrzebuje ośmiu wolnych stron RAM interfejsu po 4 KiB. Jeśli masz tylko klasyczny Spectranet, możesz sprawdzić TNFS w 4C. Zgłoś ograniczenie zgodności z SPX i dokończ lokalny test w FuseX. Nie zmieniaj firmware sprzętu.
2. Połącz ZX z tą samą zaufaną siecią co komputer. Przy pierwszym starcie Spectranext właściciel wybiera [Wi-Fi na ZX](https://docs.spectranext.net/tutorials/connecting-wifi) i sam wpisuje hasło. Przy połączeniu przewodowym sprawdź kabel i link. Odczytaj IPv4 z ekranu startowego lub dzierżaw DHCP routera. W klasycznym menu ustawienia sprawdzisz przez [`%ifconfig` lub NMI → Configure network settings](https://docs.spectranext.net/classic/guide). Wyjdź bez zapisu, jeśli tylko odczytujesz dane.
3. Brak adresu, `0.0.0.0` lub `255.255.255.255` na sprzęcie wymaga sprawdzenia połączenia i DHCP. Przed zmianą ustawień zapisz poprzednie wartości i uprzedź o możliwym rozłączeniu. Przy ręcznej konfiguracji użyj wolnego IPv4 przeznaczonego dla ZX oraz maski, bramy domyślnej i DNS tej sieci. Po ponownym połączeniu sprawdź adres jeszcze raz.
4. W panelu **Połączenie → ZX Spectrum** wskaż IPv4 komputera dla V-Bus i oddzielny adres ZX jako dozwolonego klienta. Uruchom bramę. W poleceniu `%mount` użyj adresu komputera. Na ZX wybierz BASIC z rozszerzeniami `%` w trybie USR 0, z zachowanym bankowaniem.

### 4C. Załaduj OS V przez TNFS

W panelu sprawdź, czy brama i rozruch TNFS działają. Zachowaj slot 0 i Autoboot. Wybierz wolny slot. Poniższe trzy wiersze dotyczą **slotu 2 i emulatora na tym samym komputerze**. W LAN użyj adresu komputera z panelu. Jeśli wybierzesz inny slot, zmień numer w obu pierwszych wierszach.

```text
%mount 2,"tnfs://127.0.0.1/"
%fs 2
%load ""
```

- Wpisuj w BASIC-u po jednym wierszu, małymi literami, z prostymi cudzysłowami. Zatwierdzaj Enterem. Przy mapowaniu ZX użyj **Symbol Shift** z odpowiednim klawiszem. `5` daje `%`, `N` przecinek, `P` cudzysłów, `Z` dwukropek, `V` ukośnik, `M` kropkę. W testowanym FuseX na Macu Symbol Shift to Control.
- Po `%mount` i `%fs` oczekuj `0 OK`. Po błędzie zatrzymaj się na tym wierszu. Jeśli chcesz sprawdzić zawartość przed `%load`, wpisz `%cat`. Na dysku startowym powinny być `boot.zx` i `osv.bin`. Polecenie `%load ""` uruchamia program startowy, który pobiera system do RAM. Po starcie przejdź do punktu 5.

## 5. Sprawdź połączenie od strony Spectrum

```text
VER
NET
SVC
DIR
SVC INFO OSV.SCR
VIEW OSV.SCR
```

- `VER` ma wskazywać 3.0.5. `NET` ma zwrócić `OS V BRIDGE OK`. `MODEL OFF` jest poprawne bez AI. `SVC` pokazuje usługi, `NEXT` kolejną stronę, `DIR` pliki sesji. Oczekuj `OSV.SCR` i `V.ASM`. INFO ma pokazać `6912 BYTES`. Po VIEW wróć spacją, a potem wpisz `VGUI`.
- Pokaż poruszanie się przez QAOP lub joystick, M / Fire do otwarcia, B do cofania, D do ustawień. Na ekranie głównym `T` i `YES` zamykają pulpit. `VGUI` otwiera go ponownie. W **SYSTEM → VAPP** sprawdź bibliotekę, w **PLAY → GAMES → F** wyświetl gry gotowe na tym komputerze.

### Jeśli start zatrzymał się po drodze

- **BASIC odrzuca znak `%`** — wróć do 4A lub 4B. Sprawdź nagłówek firmware, tryb BASIC, mapowanie Symbol Shift i `Spectranet disable`.
- **Brak `0 OK` po `%mount`** — sprawdź wolny slot, adres komputera, działanie TNFS i UDP 16384. Nie odmontowuj cudzego dysku. Jeśli `%fs` działa, a `%cat` pokazuje inne pliki, sprawdź numer slotu i proces, który obsługuje port.
- **Czerwony ekran po `%load`** — zapisz dosłowny komunikat. `NEED 128K + PAGING` oznacza problem z modelem lub przełączaniem banków. Przy `CHECK SPX INTERFACE` sprawdź emulację Spectranext z 4A. Przy `CHECK SPX RAM AND ROM` sprawdź firmware, obie strony ROM 128K i dostępne strony RAM interfejsu. Nie wgrywaj firmware w ciemno.
- **`VER` pokazuje starszy system** — sprawdź, z którego folderu wystartowała brama na UDP 16384 i TCP 23826. Przed przełączeniem wersji zabezpiecz sesję zgodnie z pkt 1. Po uruchomieniu właściwego pakietu ponownie wykonaj 4C.
- **System działa, ale `NET` milczy** — sprawdź TCP 23826 i dozwolony adres klienta. Lokalnie wpisz `HOST 127.0.0.1`, w LAN `HOST` ze spacją i IPv4 komputera. Ponów `NET`. Jeśli `DIR` jest pusty, sprawdź zestaw startowy i sesję.

## 6. Gdy poproszę o nową usługę V-Bus

Zachowaj tę sekcję na później. Pierwsza instalacja nie wymaga uruchamiania dodatkowego kodu. Jeśli podam zadanie, ustal dane wejściowe i oczekiwany wynik, napisz oraz przetestuj mały moduł. Przeczytaj [umowę V-Bus dla usług](https://spectrumv.pl/downloads/v3.0.5/tools/V-BUS-AGENT.md) i [SVC/2](https://spectrumv.pl/downloads/v3.0.5/tools/SVC2.md). Pełny [SDK dla aplikacji Z80](https://spectrumv.pl/downloads/v3.0.5/tools/VAPP-SDK-1.zip) jest potrzebny dopiero przy pracy z VAPP i danymi programu.

- Sprawdź wolne ID w `SVC`, `NEXT` i w panelu. Użyj `[A-Z][A-Z0-9_]{0,11}`. Przygotuj pojedynczy moduł Python 3.11 w UTF-8 do 64 KiB, z biblioteką standardową, stałą deklaracją `SERVICE` i funkcją `run(name, data)`. Żadnych działań przy imporcie, sekretów, prywatnych ścieżek czy uruchamiania poleceń z treści pliku.
- Przykład liczy bajty o wartości zero. Zapisz jako `zeros.py`. Funkcja dostaje nazwę i bajty, oddaje metadane i bajty. Wynikiem może być tekst UTF-8 do 8192 bajtów, ekran SCR długości 6912 bajtów albo pliki z listą nazw i rozmiarów.

```python
SERVICE = dict(id="ZEROS", title="COUNT ZERO BYTES",
               extensions=["BIN", "SCR"], kind="TOOL")


def run(name, data):
    if not data:
        raise ValueError("EMPTY INPUT")
    if name.upper().endswith(".SCR") and len(data) != 6912:
        raise ValueError("BAD SCR SIZE")
    result = f"ZEROS {data.count(0)} / {len(data)} BYTES"
    return {"type": "text"}, result.encode("ascii")
```

1. Przetestuj `run("DEMO.BIN", bytes([0,1,0]))`. Wynik ma brzmieć `ZEROS 2 / 3 BYTES`. Sprawdź też odmowę pustego wejścia i błędnego rozmiaru SCR. Do testu bramy zapisz trzy bajty 00 01 00 jako `DEMO.BIN`, bez nagłówka i bez zamiany na tekst.
2. Pokaż źródło właścicielowi. Moduł działa z uprawnieniami jego konta. Po akceptacji wybierz w lokalnym panelu **Usługi → Dodaj usługę → zeros.py → Zainstaluj i włącz**. Nie kopiuj modułu do Share. W **Pliki → Tylko do sesji ZX** dodaj `DEMO.BIN`. Jeśli plik jest już w Share, użyj `LAB GET DEMO.BIN`.
3. Sprawdź `DIR` i faktyczną nazwę. Wykonaj `SVC ZEROS DEMO.BIN`. Porównaj odpowiedź z testem funkcji. Przy aktualizacji zachowaj ID i sprawdź ponownie wynik. Panel obsługuje wyłączenie, włączenie i cofnięcie jednej wersji. Nie usuwaj istniejących usług automatycznie.
4. W trybie tekstowym po zatwierdzeniu źródła na hoście dopisz do startu `--offer-trusted /ścieżka/zeros.py`. Użyj na ZX `SVC BUS CATALOG` i `SVC BUS ADD ZEROS`. Potwierdź jednorazowym kodem z ekranu przez `SVC BUS OK KOD` albo przerwij przez `SVC BUS CANCEL`. W LAN zarządzanie wymaga świadomego włączenia `--zx-admin` na hoście.

## 7. Dodatki i przekazanie zestawu

- Do pełnego warsztatu włącz Studio. W portable użyj tego samego środowiska. Dla gier wymagających SkoolKit doinstaluj `Pillow SkoolKit==10.2` i sprawdź `skoolkit.csimulator`. Dla WEB i YouTube w portable doinstaluj `playwright==1.60.0 Pillow`. Użyj `python -m pip install` z interpreterem środowiska. W panelu wybierz **Usługi → Przygotuj odtwarzacz**. Pobieranie dodatków wymaga internetu. Własne obrazy gier i ROM-y użytkownika dodawaj przez odpowiednie opcje panelu.
- SSH wymaga OpenSSH na hoście, sprawdzonego klucza serwera i zgody na konkretne połączenie. AI skonfiguruj dopiero po wyborze dostawcy. Pozwól właścicielowi podać dane bezpośrednio w panelu. Nigdy nie proś o wklejenie kluczy do rozmowy ani nie pokazuj ich w raporcie.
- Zostaw krótką lokalną instrukcję startu, link do panelu, właściwe polecenia BASIC, lokalizację plików i sposób powrotu do poprzedniego wydania. Wyjaśnij różnicę między tymczasową sesją a Share i biblioteką. Przed zatrzymaniem wyeksportuj wyniki. `Ctrl+C` w terminalu zatrzymuje proces. Aby wrócić do poprzedniej wersji, uruchom zachowany pakiet z pasującą kopią profilu i załaduj system z tej bramy.
- Podaj krótki raport. Oddziel test pakietu, działanie bramy, uruchomienie na emulatorze i próby fizycznego ZX. Dla każdego podaj wynik lub konkretną przeszkodę. [Instrukcja OS V](https://spectrumv.pl/pl/lab/) · [Film i pliki do ćwiczeń VGUI](https://spectrumv.pl/pl/vgui/#film).

## Dodatek. Klasyczny Spectranet w zwykłym Fuse

**Pomiń przy instalacji OS V.** Ta procedura służy do osobnego testu TNFS w klasycznym Fuse. Wykonuj ją tylko w pustym, tymczasowym profilu zwykłego Fuse. Nigdy na sprzęcie, w FuseX ani na skonfigurowanym profilu. Instalator klasycznego firmware nie dodaje obsługi SPX.

1. Wybierz model 128K, potem **Options → Peripherals → General…**. Na czas instalacji zaznacz **Spectranet** i **Spectranet disable**. Po resecie z menu 128K wybierz **48 BASIC**. Poczekaj na napis Sinclair.
2. Pobierz pełny `installer.tap` z [wydania R1002.1](https://github.com/spectrumero/spectranet/releases/tag/R1002.1). Sprawdzony plik ma 32 819 bajtów i SHA-256 `05d90bbde45fdb4ef2bfd6a523c729510a874a2f406e38e309fc6b9241e59839`. Włóż taśmę przez **Media → Tape → Open…** bez autostartu. Wpisz kolejno `CLEAR 26999`, `LOAD "" CODE` i dopiero po wczytaniu bloku `Bytes: data` oraz `0 OK` wykonaj `RANDOMIZE USR 27000`. W razie potrzeby uruchom odtwarzanie taśmy po LOAD.
3. Po `Restoring page B` i `0 OK` odznacz tylko **Spectranet disable**, pozostaw **Spectranet** włączony i wybierz **Machine → Reset**. Poczekaj na `Alioth Spectranet`, potem **Machine → NMI → A (Configure network settings)**. Zaczekaj na koniec przewijania. Jeśli nazwa hosta jest nieczytelna, zacznij od **H** i wpisz `fuse`.
4. Dla próby wyłącznie na tym komputerze w Fuse 1.10.2 ustaw **A → N** (DHCP wyłączone), **B → 127.0.0.1**, **C → 255.0.0.0**. Pozostałe pola zostaw bez zmian. Zapisz przez **I**, następnie **E**. W tym nowym profilu wykonaj w BASIC-u `%cfgnew` i osobno `%cfgcommit`. Po resecie sprawdź adres `127.000.000.001`, zapisz nową migawkę `.szx` i wczytaj ją ponownie.
5. Sprawdź `%mount` i `%fs` z 4C, potem `%cat`. Zakończ próbę na liście plików. Zapisz wynik jako test TNFS. Do uruchomienia OS V wróć do 4A. [Procedura projektu Fuse dla klasycznego Spectranetu](https://sourceforge.net/p/fuse-emulator/wiki/Spectranet%20Emulation/).
