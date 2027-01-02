# Build TIMING on your Spectrum

[Watch the VGUI chapters](https://spectrumv.pl/vgui/#film) · [Film po polsku](https://spectrumv.pl/pl/vgui/#film) · [Download the workshop ZIP](https://spectrumv.pl/vgui/VGUI-KIT.zip)

Start OS V with V-Bus 3.0.5. In Files, upload to the **ZX session**. Use a fresh session for each exercise so the filenames are free. Save your results on the host before closing the session.

## Turn a binary into an app

1. Upload [TIMING.BIN](TIMING.BIN) to the session. You can also use [TIMING.TAP](TIMING.TAP).
2. On the ZX, type `VGUI` and open **System → VAPP → + App Maker**.
3. Choose your file. Check the title, author and cover. Select **Create VAPP → Open** and confirm with Y.
4. Press M to stop the bar at yellow. Space exits. In Files, download the new package. Compare it with the [example VAPP](TIMING.VAPP).

## Assemble the source

Upload [START.ZIP](START.ZIP). Enable ZIP and Z80 on the gateway. Enter each line on the Spectrum.

```text
SVC ZIP START.ZIP
DIR
VIEW TIMING.SCR
SVC Z80 TIMING.ASM
```

Return from the picture before entering the last command. Look for the new tape in `DIR`. [Read the source](TIMING.ASM).

## Fetch a tape from a service

Inspect [pickup.py](pickup.py). It accepts a single game name and verifies the downloaded tape against a pinned SHA-256 digest. If you trust the module, install it in V-Bus Services and upload [GAME.TXT](GAME.TXT) to the session. Run `SVC PICKUP GAME.TXT` and then `DIR`. Use the resulting tape in App Maker.
