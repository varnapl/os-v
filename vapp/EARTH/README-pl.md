# EARTH 1.0.0 · Obserwatorium dla OS V

Na ekranie ZX Spectrum 128K możesz obejrzeć zarejestrowane trzęsienia ziemi, ślady cyklonów, raporty wulkaniczne i promieniowanie rentgenowskie Słońca. Dane pobiera usługa EARTH przez V-Bus. Rysowanie i animacja działają na Z80. Do połączenia z internetem wystarczy host z dostępem HTTPS. Źródła działają bez kluczy API.

## Pierwsze uruchomienie

1. Uruchom V-Bus z wydania OS V 2.0.0-dev.7 lub nowszego na komputerze z dostępem do internetu. EARTH jest już w paczce. Możesz zostawić Share i WEB wyłączone.
2. Na ZX wpisz **NET**, a następnie **VAPP EARTH**. Na karcie sprawdź nazwę **SVC.EARTH** i naciśnij **U**, potem **Y**.
3. Pomoc znajdziesz pod **SVC HELP EARTH**. Jeśli instalowałeś własną usługę EARTH, pozostaje ona w Twoim profilu. Użyj czystego profilu, by wypróbować wbudowaną wersję. Pliki użytkownika o tej samej nazwie w Share lub sesji mają pierwszeństwo.

| Klawisz | Działanie |
| --- | --- |
| 1 | Trzęsienia ziemi od M2,5. Do 12 najsilniejszych z doby, z głębokością i pozycją |
| 2 | Trasy burz i cyklonów z ostatnich 60 dni. Do 12 zdarzeń, również zakończonych |
| 3 | Do 12 otwartych raportów o wulkanach. OPEN oznacza status raportu w katalogu |
| 4 | Pomiary GOES z 24 godzin. O i P zmieniają zakres między 24, 6 i 1 godziną |
| O / P | Poprzedni lub kolejny widok w pobranym zestawie. Lista zawija się na końcu |
| R | Pobranie bieżącej kategorii ponownie, od pierwszej strony |
| Spacja | Powrót do OS V |

## Jak czytać obraz

Na mapach północ jest u góry. Środek to zaznaczona lokalizacja albo ostatnia pozycja burzy. Krzyżyki wskazują wybrane pozostałe zdarzenia. Pulsowanie ułatwia znalezienie punktu. Przy powiększeniu trasy burzy mały globus pokazuje położenie miejsca na Ziemi, jeśli jest na niego miejsce. Prędkość znacznika służy wyłącznie do prezentacji. **PEAK WIND** podaje największą dostępną wartość dla danej trasy w węzłach. **N/A** oznacza brak pomiaru w tych jednostkach.

Na wykresie GOES czas biegnie w prawo. Kończy się na ostatnim dostępnym pomiarze. Każda kolumna zachowuje maksimum z przedziału. Skala pionowa jest logarytmiczna i zależy od zakresu danych. Dolną oraz górną granicę w W/m² podaje pole **Y / LOG**. Gdy brakuje kolejnych pomiarów, wykres może mieć przerwy.

Wszystkie daty dotyczą obserwacji w UTC. Raporty mogą być opóźnione, a kontury lądów są uproszczone. To wizualizacja edukacyjna. Nie używaj jej do ostrzegania o zagrożeniach.

## W razie problemu

- **ALLOW EARTH** — wróć spacją, uruchom aplikację ponownie i sprawdź uprawnienie do SVC.EARTH na karcie.
- **NO DATA** — spróbuj innej kategorii klawiszami 1–4. Sprawdź dostęp hosta do internetu, włączenie wtyczki oraz połączenie z V-Bus. Naciśnij R. Pusty zbiór, uszkodzona odpowiedź i niedostępna usługa wyświetlają ten sam komunikat. Obraz pod czerwonym paskiem może pochodzić z poprzedniego widoku.
- Zmiana kategorii wymaga pobrania nowych danych. Na czas odpowiedzi animacja jest zatrzymana. Przeglądanie przez O/P korzysta ze zbioru w pamięci bramy.

## Jak to działa

Host pobiera JSON, wykonuje rzut ortograficzny i upraszcza kontury. Wysyła 4096 bajtów na stronę. Z80 rysuje odcinki V-Wire, punkty i tekst na drugim ekranie 128K. Po zamianie ekranów obsługuje animowany znacznik w przerwaniach 50 Hz. Zmienia jego pozycję co cztery ramki. Podczas samej animacji nie pobiera klatek z sieci.

- VAPP korzysta z komendy SVC.EARTH RUN VIEW.BIN i jednego bajtu 0–3. Następne strony pobiera przez SVC.EARTH READ z przesunięciem równym 4096 pomnożonym przez indeks od zera.
- EV1 ma nagłówek 16 bajtów. Po sygnaturze EV1 występują bajty kategorii, indeksu, liczby stron, liczby pozycji i rezerwy. Kolejne dwa słowa little endian określają liczbę odcinków i punktów. Cztery ostatnie bajty nagłówka są zarezerwowane.
- Od pozycji 16, 176 i 336 znajdują się pasy tekstowe OS V. Od 1416 jest maksymalnie 144 par XY znacznika. Od 1704 są czwórki XYXY linii i pary XY punktów.
- Testy obejmują symulację kodu Z80 z kontencją pamięci, wymianę TCP z testową bramą V-Bus i odtworzenie z pobranych danych. Interfejs sprzętowy Spectranet wymaga jeszcze próby na fizycznym komputerze.

Źródła w repozytorium SDK są w katalogu vapp/EARTH, a wtyczka w services/earth.py. Ze źródeł głównych pakiet buduje skrypt build.py z opcją --bundle i docelowym katalogiem.

## Dane

- [USGS Earthquake Hazards Program](https://earthquake.usgs.gov/earthquakes/feed/v1.0/geojson.php) · M2.5+ Past Day
- [NASA EONET v3](https://eonet.gsfc.nasa.gov/docs/v3) · severeStorms i volcanoes
- [NOAA SWPC](https://www.swpc.noaa.gov/products/goes-x-ray-flux) · GOES XRS 0,1–0,8 nm
- [Natural Earth](https://www.naturalearthdata.com/about/terms-of-use/) · uproszczone linie brzegowe z domeny publicznej

Abraham i Varna · OS V
