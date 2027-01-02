# V-Bus · instrukcja dla agenta tworzącego usługę OS V

Przygotuj dla użytkownika **jeden samodzielny plik Python**. Po instalacji w lokalnym panelu V-Bus ten sam moduł działa z terminala ZX i z zakładki Pliki. System na Spectrum, klient sieciowy i kod bramy pozostają bez zmian. Ten format służy do obróbki pojedynczego pliku. Profile modeli dodaje się osobno w zakładce **Agenci AI**.

## Co dostarczyć

1. Ustal oczekiwany format wejścia, wynik i obciążenie. Zaproponuj krótkie ID, np. `KICKS`. Sprawdź w `SVC`, czy ID jest wolne. Tożsamość usługi określa ID, a nie nazwa pliku. Przy aktualizacji zachowaj ID.
2. Przygotuj plik `kicks.py` lub inny odpowiednio nazwany moduł w UTF-8, maksymalnie 64 KiB. Użyj składni Pythona 3.11 i biblioteki standardowej dostępnej w pakiecie. Nie wymagaj instalacji zależności. Nie dołączaj kluczy, ścieżek prywatnych ani danych użytkownika.
3. Uruchom test poprawnego wejścia, pustego pliku i błędnego formatu. Jeżeli zwracasz dane binarne, sprawdź ich długość i odczyt. Zwróć użytkownikowi plik, komendę ZX, spodziewany wynik i ograniczenia. Rozróżnij test funkcji, test bramy, emulację i fizyczny sprzęt.
4. Instalacja odbywa się w **Usługi → Dodaj usługę**. Nie nadpisuj katalogu aplikacji, nie wrzucaj kodu do Share i nie zapisuj go przez interfejs sieciowy ZX. Pozostaw decyzję o uruchomieniu kodu właścicielowi komputera.

## Najmniejszy użyteczny przykład

Plik `zeros.py` liczy bajty o wartości zero. Możesz użyć go jako wzorca.

```python
SERVICE = dict(id="ZEROS", title="COUNT ZERO BYTES",
               extensions=["BIN", "SCR"], kind="TOOL")


def run(name, data):
    if not data:
        raise ValueError("EMPTY INPUT")
    if name.endswith(".SCR") and len(data) != 6912:
        raise ValueError("BAD SCR SIZE")
    line = f"ZEROS {data.count(0)} / {len(data)} BYTES"
    return {"type": "text"}, line.encode("ascii")
```

Test funkcji uruchom w katalogu z zaufanym plikiem `zeros.py`, np. poleceniem `python3 test_zeros.py` lub `py -3 test_zeros.py`.

```python
from zeros import run

assert run("DEMO.BIN", bytes([0, 1, 0])) == ({"type": "text"}, b"ZEROS 2 / 3 BYTES")
for name, data in [("X.BIN", b""), ("X.SCR", bytes(12))]:
    try:
        run(name, data)
    except ValueError:
        pass
    else:
        raise AssertionError(name)
```

## Umowa z bramą

- Umieść na poziomie modułu jedną deklarację `SERVICE = {...}` lub `SERVICE = dict(...)`. Podaj stałe literały. Panel odczytuje opis przed uruchomieniem kodu.
- `id` pasuje do `[A-Z][A-Z0-9_]{0,11}`. Nazwy wbudowanych usług oraz `ON`, `HOSTS`, `LOCAL`, `MAC`, `HOST`, `SVC` i `SERVICES` są zarezerwowane.
- `title` zawiera od 1 do 35 drukowalnych znaków ASCII. `extensions` to lista do 64 rozszerzeń, każde od 1 do 5 wielkich liter ASCII lub cyfr, bez kropki. Pusta lista oznacza dowolny obsługiwany format. Wybierz najwęższy sensowny zakres.
- `kind` przyjmuje `TOOL`, `BUILD`, `CONVERT`, `DEBUG`, `PACK` lub `UNPACK`. Domyślnie `TOOL`.
- Wymagana jest zwykła funkcja `def run(name, data)` z dwoma argumentami pozycyjnymi bez dekoratora. `name` to wielka nazwa bez katalogu, np. `ORBIT.SCR`. `data` to bajty wejściowe do 2 MiB. Wywołanie `SVC ID` bez nazwy pliku przekazuje niepuste źródło z edytora jako `EDITOR.ASM`, jeżeli narzędzie akceptuje ASM.
- Zwróć parę `(meta, body)`. Metadane to słownik, dane to obiekt `bytes`. Pakowaniem OSV-SVC/1 i przesłaniem odpowiedzi przez VP2 zajmuje się V-Bus.
- Błąd danych zgłaszaj jako `ValueError("SHORT ASCII ERROR")` z drukowalnym tekstem ASCII do 80 znaków. Nie wypisuj nic na standardowe wyjście.

| Wynik | Metadane | Dane |
|---|---|---|
| Tekst | `{"type":"text"}` | 1–8192 bajtów UTF-8. Na ZX najlepiej stosować krótkie wiersze ASCII do 49 znaków. Kolejną stronę wyniku wyświetla polecenie `NEXT`. |
| Obraz ZX | `{"type":"screen"}` | Dokładnie 6912 bajtów SCR. Najpierw 6144 bajty bitmapy w układzie ULA, następnie 768 atrybutów. |
| Pliki | `{"type":"files","entries":[{"name":"OUT.BIN","size":3}]}` | Dla przykładu `b"ABC"`. Przy kilku plikach sklej dane w kolejności wpisów. |

Wynik plikowy ma od 1 do 256 wpisów, każdy do 2 MiB. Limit całej sesji wynosi 16 MiB i 256 plików. Użyj prostych nazw bez ścieżek i obsługiwanego rozszerzenia, np. BIN, TXT, TAP, SCR, ASM lub SYM. Po wykonaniu odczytaj faktyczne nazwy przez `DIR`. Kolizja nazw może dodać sufiks.

## Uruchamianie i zaufanie

Każde zadanie działa w osobnym procesie w tymczasowym katalogu. Przy instalacji brama sprawdza import i sygnaturę funkcji w ciągu 5 s. Każde wywołanie ma limit 12 s. Nowy proces nie zachowuje zmiennych z poprzedniego wywołania. Nie wykonuj operacji przy imporcie. Kod ma działać na przekazanych bajtach. Nie otwieraj plików wskazanych w danych, nie wykonuj poleceń powłoki ani nie pobieraj zależności.

**Proces działa z uprawnieniami konta użytkownika.** Kontrola formatu i osobny proces nie gwarantują bezpieczeństwa kodu. Przed instalacją użytkownik powinien sprawdzić źródło. Nie zakładaj dostępu do sieci, kont AI, prywatnego katalogu ani powłoki.

## Test z OS V

1. W panelu wybierz **Usługi → Dodaj usługę**, wskaż plik, sprawdź ID i kod, następnie wybierz **Zainstaluj i włącz**. Brama może już obsługiwać Spectrum. Jeżeli jest wyłączona, uruchom ją w zakładce **Połączenie**.
2. W terminalu OS V wpisz `SVC`. Jeśli zobaczysz `NEXT / MORE`, wpisz `NEXT`. Upewnij się, że nowe ID jest widoczne. W `DIR` znajdź wejście. Plik w samym Share pobierzesz do sesji przez `LAB GET NAZWA.BIN`, gdy udostępnianie jest włączone.
3. Dla wzorca `ZEROS` wpisz `SVC ZEROS DEMO.BIN`. Dla pliku z trzema bajtami 00 01 00 wynikiem jest `ZEROS 2 / 3 BYTES`. W panelu możesz też w zakładce **Pliki** wybrać usługę przy pliku sesji i nacisnąć **Wykonaj**.
4. Pełny przykład pobierzesz przyciskiem **Przykład KICKS**. Z plikiem `LUNA.MOD` widocznym w DIR wykonaj `SVC MOD LUNA.MOD`, następnie `SVC KICKS LUNA_SYNC.BIN`. Oczekuj 34 akcentów na 1536 ramek. Dodatkowe uderzenia wypadają w ramkach 354, 738 i 1122.
5. Przy aktualizacji wskaż nowy moduł z tym samym ID. Panel zachowa jedną poprzednią wersję. Wybierz **Cofnij wersję**, żeby wrócić do niej. **Wyłącz** zostawia moduł na później. **Usuń** kasuje obie wersje po potwierdzeniu. Panel obsługuje do 12 własnych usług.

## Dane dla aplikacji VAPP

Jeśli program Z80 potrzebuje danych z usługi, sprawdź DATA-1.md i pobierz SDK Z80 z panelu. WAVE pokazuje stronicowanie. W FLOW zobacz, jak pobrać cały cykl przed animacją i skopiować każdą stronę przez `VD_STAGE_PAGE` do banku 7. Dla danych zmiennych wariant `FLOW_STREAM` przygotowuje następną porcję w trakcie rysowania obecnej. Uwzględnij czas synchronicznego odbioru na granicy porcji. Metodę opisz statycznie w `VBUS_API` z dokładnym rozmiarem argumentu i rekordu. Wymagaj jawnej zgody na `SVC.ID`. Dziel dane według kosztu pracy ZX. Do `VD_STAGE` wybierz porcję do 4080 bajtów w jednej odpowiedzi. Oddziel koszty obliczeń, przesyłania i rysowania w pomiarach. Sprawdź odmowę dostępu, zmianę wersji, anulowanie, błędną długość oraz powrót do OS V.
