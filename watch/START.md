# OS V · WATCH

## Pierwsza minuta

1. W panelu V-Bus zaznacz pliki startowe i Share. Uruchom bramę i OS V. Wpisz NET i DIR.
2. Wpisz TRACE WATCH V.ASM. Zobacz, które adresy zabierają najwięcej czasu. Wyjdź spacją.
3. W panelu w Plikach dodaj LOOP.ASM i LOOP2.ASM z tego katalogu. Zwróć uwagę, czy panel dopisał numer do nazw. Użyj dokładnej nazwy.
4. Wpisz TRACE WATCH LOOP.ASM i naciśnij O. Klawiszem S zapisz wariant jako nowy plik w DIR. Porównaj przez TRACE WATCH FAST_1.ASM i TRACE WATCH LOOP2.ASM. Za każdym razem wyjdź spacją.
5. LAB BUILD LOOP2.ASM składa program i zapisuje BIN, TAP i symbole w TXT. LAB HISTORY pokazuje listę kompilacji. LAB RESTORE 1 przywraca źródło do nowego pliku w DIR. Pobierz wyniki z bramy przed wyłączeniem sesji.

## Za co płaci Z80

Pętla zapisuje zero 256 razy w obszarze $9001–$9100. DJNZ zaczyna z B równym 0. Po pierwszym zmniejszeniu B ma wartość 255.

| Wariant | Bank 0 | Bank 1 |
|---|---:|---:|
| LOOP.ASM | 9494 T | 13004 T |
| Wynik O, zapisany klawiszem S | 7702 T | 10356 T |
| LOOP2.ASM | 6682 T | 9054 T |

W pierwszej wersji w każdym obrocie wykonujemy LD A,0 oraz OR A. Optymalizator zastępuje obie instrukcje przez XOR A. To oszczędza 7 taktów na obrót w banku 0. W LOOP2.ASM wystarcza jedno zerowanie przed pętlą, bo INC HL, LD (HL),A i DJNZ pozostawiają akumulator bez zmian.

Pomiar pochodzi z symulatora UK 128K, od taktu 14361, z początkiem procedury pod $C000 i budżetem 70908 T na ramkę. Wyniki porównano na czterech stanach wejściowych. Dla efektu synchronizowanego z rastrem sprawdź zachowanie także w miejscu użycia.

## Kolejne próby

- Aby śledzić zmiany na żywo, edytuj plik bezpośrednio w katalogu Share wskazanym w panelu. Nowe przesłanie tej samej nazwy przez formularz tworzy osobny plik.
- LAB DEVICES wyświetla urządzenia. Plik ORBIT.VAPP i źródła są obok, w VAPP SDK. Dodaj plik do Share. Wpisz VAPP ORBIT, potem naciśnij Y. Enter zmienia kąt, spacja kończy.
- V-Link i udostępnianie kadru CAM opisuje V-BUS.md w katalogu wyżej.
