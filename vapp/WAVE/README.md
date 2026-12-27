# WAVE · A two-page DATA/1 example

Install [wave.py](../../services/wave.py) in V-Bus and put [WAVE.VAPP](../WAVE.VAPP) in Share. Run VAPP WAVE, press U, then Y. Space returns to OS V. A red border means the request failed. Check the service, grant and bridge version.

The amplitude byte after the command in MAIN.ASM sets the vertical radius (0–75). The service computes a curve. The Z80 validates the two headers, checks coordinates and draws the pixels in Spectrum screen order. The first page carries 2040 points and the second carries the remaining eight. The program does not save to disk.

From the SDK root, with sjasmplus and Python 3.10+ installed, run

    sjasmplus --inc=vapp --raw=WAVE.BIN vapp/WAVE/MAIN.ASM
    python3 vapp/pack.py vapp/WAVE TEST.VAPP --bin WAVE.BIN
    python3 vapp/pack.py TEST.VAPP

[Data contract](../../docs/DATA-1.md) · [Instrukcja po polsku](../../docs/DATA-1-pl.md)
