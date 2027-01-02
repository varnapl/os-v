# V-Bus DATA/1 dla autorów gier i programów

Gra może pobrać położenie stacji ISS, wybrać punkt na Ziemi albo narysować wykres. Wtyczka na komputerze z V-Bus pobiera dane i zamienia je na rekordy binarne. Z80 decyduje, co z nimi zrobić. W pełnym V-Bus od wersji 2.0.0-dev.8 obsługują to EARTH i ISS. Własną usługę można dopisać w jednym pliku Python.

## Pierwszy program w pięciu krokach

1. Pobierz [wave.py](../services/wave.py) i [WAVE.VAPP](../vapp/WAVE.VAPP). Ten przykład działa także bez internetu.
2. W panelu V-Bus wybierz **Usługi → Dodaj usługę**. Wskaż wave.py i sprawdź jego treść. Dla zaufanego modułu wybierz **Zainstaluj i włącz**. Python działa z uprawnieniami konta na komputerze.
3. Włącz Share, umieść WAVE.VAPP w udziale i uruchom bramę. Na ZX sprawdź połączenie poleceniem `NET`.
4. Wpisz `VAPP WAVE`. Na karcie aplikacji naciśnij **U**, żeby dać jej dostęp do WAVE. Naciśnij **Y**, żeby wystartować.
5. Na ekranie pojawi się zielona krzywa. ZX wysłał jeden bajt o wartości 75, odebrał 2040 par współrzędnych, następnie 8 ostatnich i narysował 2048 punktów. **Spacja** wraca do systemu. Czerwona ramka sygnalizuje błąd. Sprawdź `SVC`, włączenie WAVE, wersję bramy oraz zgodę na karcie.

[Źródło Z80](../vapp/WAVE/MAIN.ASM) można zmienić. Spróbuj podmienić liczbę 75 przy etykiecie `request` na 32. Z katalogu głównego SDK zbuduj nową paczkę. Do kompilacji potrzebujesz sjasmplus i Pythona 3.10 lub nowszego.

    sjasmplus --inc=vapp --raw=WAVE.BIN vapp/WAVE/MAIN.ASM
    python3 vapp/pack.py vapp/WAVE TEST.VAPP --bin WAVE.BIN
    python3 vapp/pack.py TEST.VAPP

## Jak wystawić własne dane

Skopiuj wave.py. Nadaj unikalne ID w `SERVICE`. W słowniku `VBUS_API` zadeklaruj metodę i układ rekordów. Zmień `run(name, data)` tak, aby sprawdzała argumenty i zwracała jeden plik binarny zawierający same rekordy. V-Bus podzieli go na strony. Nazwa pliku wybiera metodę w module. Na ZX nie trzeba otwierać katalogu ani pliku.

Każda metoda ma stałą długość wejścia `input`, rozmiar rekordu `row`, maksymalną liczbę rekordów `limit`, czteroznakowy identyfikator formatu `schema`, nazwę `file`, pochodzenie `origin` i krótki opis ASCII. W opisie formatu ustal kolejność pól, jednostki, znak, skalę i wartości oznaczające brak danych. Przy zmianie układu nadaj nowy identyfikator. Dane są w kolejności little-endian. Dla źródła sieciowego określ dozwolone adresy, czas oczekiwania i limit odpowiedzi. Nie umieszczaj kluczy w aplikacji ani w przesyłanych rekordach.

W [VAPP.JSON](../vapp/WAVE/VAPP.JSON) ustaw `"services":["bus"]`. W `devices` wymień tylko potrzebne usługi, np. `["SVC.EARTH"]`. Po zmianie wtyczki trzeba ponownie uruchomić VAPP i udzielić zgody. Program przejmujący cały komputer w trybie FULL oddaje bramkę i nie może z niej korzystać.

## Przykład z pomiarami

Poniższe komunikaty wysyła Twój kod przez `VB_QUERY` lub `VB_SEND` z [vbus.inc](../vapp/vbus.inc). W terminalu wystarczy uruchomić aplikację.

| Komunikat | Co robi program |
| --- | --- |
| `SVC.EARTH INFO` | Sprawdza metody i ich formaty. |
| `SVC.EARTH START QUAKES` | Zleca pobranie danych. Przyjęcie zadania daje pustą odpowiedź. |
| `SVC.EARTH POLL` | Przy kodzie 6 czeka chwilę i ponawia POLL. Po sukcesie ma pierwszą stronę. |
| `SVC.EARTH PAGE 1` | Pobiera drugą stronę, jeśli poprzednia nie była ostatnia. Trzęsienia mieszczą się na jednej. Do testu wielu stron użyj SOLAR. |
| `SVC.EARTH CANCEL` | Zwalnia wynik. Rozpoczęte zadanie na hoście może jeszcze dobiec końca. |

Jedna aplikacja ma jedno bieżące zlecenie. Każde wywołanie bramki nadpisuje `V_DATA`. Przetwórz stronę przed kolejnym wywołaniem. Nie wywołuj sieci z przerwania. Ustaw limit czekania i pozwól przerwać operację.

Na początku strony jest 16 bajtów. W bajtach 0–2 sprawdź `VD1`, w bajcie 3 flagę ostatniej strony, w bajtach 4–7 format. Kolejne cztery słowa określają długość rekordu, łączną liczbę rekordów, indeks pierwszego i liczbę rekordów na tej stronie. Porównaj je z rozmiarem odpowiedzi w BC. Od bajtu 16 zaczynają się dane.

Przykładowo `EQ01` to 20 bajtów na wstrząs. W pierwszych czterech jest czas UTC w sekundach od epoki Unix. Dalej są trzy 32-bitowe liczby ze znakiem, kolejno szerokość i długość w milionowych częściach stopnia oraz głębokość w metrach. Następne dwa bajty zawierają magnitudę pomnożoną przez 100, a ostatnie dwa są zarezerwowane. Zamiast ładować całą mapę, możesz przeliczyć współrzędne na pozycję znacznika w grze.

[Specyfikacja, wszystkie formaty i kody błędów](DATA-1.md) · [Dekoder referencyjny](../vbus_data.py) · [Tworzenie usług](V-BUS-AGENT.md)

## Animacja w OS V 3.0.5

Nowszy [moduł WAVE](../services/wave.py) ma też dwie metody dla aplikacji [FLOW](../vapp/Flow/MAIN.ASM). `LOOP` zwraca 1024 rekordy po cztery bajty. `SURF` przyjmuje bajt od 0 do 15 i zwraca wybrany fragment po 64 rekordy. Złożenie wszystkich 16 fragmentów daje ten sam ruch. Użyj [vdata.inc](../vapp/vdata.inc) do odbierania stron albo [vpipe.inc](../vapp/vpipe.inc) do pracy z partiami. [Pełny opis procedur po angielsku](DATA-1.md#optional-z80-reader).
