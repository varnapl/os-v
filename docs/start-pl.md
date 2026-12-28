# Pierwsze połączenie

[Wydania](https://github.com/varnapl/os-v/releases) · [Instrukcja](https://spectrumv.pl/pl/lab/) · [English](start.md)

1. Rozpakuj cały ZIP. Na Macu z Apple Silicon otwórz `Start.command`, na Windows x64 uruchom `Start.cmd`. W wersji przenośnej wejdź do katalogu OS V-Bus i wpisz `python3 -IBu -X utf8 main.py`. Potrzebujesz Pythona 3.11 lub nowszego.
2. Wybierz emulator lokalny albo adres komputera w sieci LAN i podaj IP Spectrum. Uruchom bramę. Udostępnij TCP 23826 i UDP 16384 tylko swojemu ZX w zaufanej sieci lokalnej. Połączenie lokalne jest nieszyfrowane.
3. Zapisz pracę na ZX. W BASIC-u wpisz trzy linie z panelu. Dla wolnego slotu 2 i przykładowego IP komputera 192.168.1.5 wyglądają tak.

```text
%mount 2,"tnfs://192.168.1.5/"
%fs 2
%load ""
```

Przy starcie z TNFS adres bramy ustawia się automatycznie. Jeśli masz Spectranext z obsługą HTTPS, możesz też [wystartować z naszej strony](https://spectrumv.pl/zx/#pl) bez działającej bramy.

Gdy zobaczysz `V-BUS / NOT CONNECTED`, możesz pracować lokalnie. Wpisz `HELP`, aby zobaczyć polecenia. Aby uruchomić usługi, pobierz [V-Bus](https://spectrumv.pl/pl/#download) i wykonaj kroki 1–2. Do panelu przepisz **IP Spectrum** z ekranu ZX. Jeśli adresu brakuje, sprawdź połączenie z siecią i DHCP. Na ZX przepisz z panelu `HOST` z **IP komputera**, zatwierdź Enterem i wpisz `NET`. Nie musisz ponownie ładować systemu.

4. Porównaj `VER` z numerem w panelu. Wpisz `NET` i sprawdź, czy widać `OS V BRIDGE OK`. Gdy widzisz `UNKNOWN REQUEST`, sprawdź, czy w tle działa starszy V-Bus. Przed zatrzymaniem starej bramy zapisz pliki sesji. Uruchom ZX z tej samej wersji co brama.
5. Wpisz `FUJINET` albo `LOBBY`. Klawisze Q/A wybierają grę. Enter otwiera pokoje, kolejny Enter wyświetla serwer. 6/7 zmienia platformę, B cofa, spacja kończy. [Katalog FujiNet](https://lobby.fujinet.online/) służy do przeglądania. Gra wymaga zgodnego klienta. STALE oznacza, że widzisz ostatnie dane sprzed utraty połączenia.

Na początek w panelu V-Bus wybierz **Usługi → Dodaj usługę** i wskaż [zeros.py](../services/zeros.py). Włącz przykłady, sprawdź w `DIR`, czy jest OSV.SCR, i wpisz `SVC ZEROS OSV.SCR`. Nowa usługa policzy zerowe bajty ekranu.

## Ziemia i Słońce

Wpisz `VAPP EARTH`, naciśnij U, aby odblokować SVC.EARTH, potem Y. Klawisze 1–4 otwierają trzęsienia ziemi, cyklony, wulkany i pomiary aktywności Słońca. O/P zmienia zdarzenie lub zakres czasu. R odświeża. Spacja kończy pracę. Share i WEB mogą pozostać wyłączone. [Zobacz film](https://spectrumv.pl/pl/#film-earth).

## Zorza i mapy

Otwórz BUS lub wpisz polecenie. Spacją wrócisz do terminala. Każda usługa ma własny przełącznik SVC/2. Pomoc wywołasz przez `SVC HELP AURORA`.

| Polecenie | Sterowanie |
| --- | --- |
| `AURORA` lub `AURORA SOUTH` | Enter lub Fire zmienia biegun. Klawisze 6/7 obracają glob, Q/A zmieniają skalę, C przywraca widok, U odświeża. |
| `MAP KRAKOW` | Przesuwaj mapę padem lub klawiszami 6–9. Enter przybliża, O oddala, C centruje, M zmienia kolory. |
| `TRAM` | T wybiera tramwaje (romby) lub autobusy (kwadraty) w Krakowie. Liczniki dotyczą widocznego obszaru. |
| `WEATHER` | Po `MAP LONDON` zobaczysz prognozę dla Londynu. 6/7 wybiera godzinę lokalną. `WEATHER KRAKOW` zmienia miasto. |

[NOAA OVATION](https://www.swpc.noaa.gov/products/aurora-30-minute-forecast) podaje czas pomiaru i prognozy w UTC. Gęstsze zielone punkty oznaczają silniejszą aktywność. PEAK to najwyższa wartość dla półkuli. Widoczność zależy też od ciemności i zachmurzenia. Panel co pięć minut sprawdza aktualizacje. Przy OLD DATA sprawdź połączenie i zegar hosta, potem naciśnij U.

Host pobiera mapy widocznego obszaru od [OpenStreetMap](https://www.openstreetmap.org/copyright), pozycje pojazdów z [ZTP Kraków](https://gtfs.ztp.krakow.pl/), a wyniki wyszukiwania miast i prognozę z [Open-Meteo](https://open-meteo.com/).

## RIFT · Last Breath

Po połączeniu wpisz `VAPP RIFT` i naciśnij Enter, a następnie U i Y. Na ekranie SOS wciśnij M, aby zagrać. Zobacz [instrukcję dla Fuse](https://spectrumv.pl/pl/lab/#rift).
