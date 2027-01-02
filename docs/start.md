# First connection · OS V 3.0.5

[Download](https://github.com/varnapl/os-v/releases/latest) · [AI installation guide](instal_osv_script.md) · [VGUI walkthrough](https://spectrumv.pl/vgui/#film) · [Polski](start-pl.md)

1. Extract the entire release ZIP. Open `Start.command` on Apple Silicon or `Start.cmd` on Windows x64. With the portable build, run `python3 -IBu -X utf8 main.py` in the extracted OS V-Bus folder using Python 3.11 or later. Check `--version` and `--smoke-test` first if upgrading. Back up your profile and session files.
2. On one computer, choose **Emulator lokalny**. For hardware choose **ZX Spectrum** and enter the host and Spectrum IPv4 addresses separately. Enable TNFS boot and starter files. Start the bridge and leave it running. Only allow the Spectrum on a trusted LAN. The connection is unencrypted. TNFS uses UDP 16384. LAN V-Bus uses TCP 23826.
3. **Emulator** · Use [FuseX with Spectranext](https://github.com/speccytools/fusex/releases/tag/1.10.2-fusex-0.1) in Spectrum 128K mode. Enable Spectranext (called Spectranet in some builds), leave `Spectranet disable` unchecked and reset. In the Spectranext menu select **48 BASIC**. Keep the 128K machine selected.
4. **Hardware** · Check for Spectranext (SPX) firmware and a valid ZX IPv4 address. A classic Spectranet may load files over TNFS and still stop at `CHECK SPX INTERFACE`. [Interface setup and diagnosis](instal_osv_script.md).
5. Save your ZX work. Use a free slot in BASIC with network extensions. This example assumes slot 2 and a local emulator. On LAN replace `127.0.0.1` with the computer’s address from the panel.

```text
%mount 2,"tnfs://127.0.0.1/"
%fs 2
%load ""
```

The TNFS loader sets the host automatically. On Spectranext with HTTPS support you can also [boot from our website](https://spectrumv.pl/zx/) before starting V-Bus.

## Check the connection

If you see `V-BUS / NOT CONNECTED`, you can work locally. Type `HELP` for commands. For network services, download [V-Bus](https://spectrumv.pl/#download) and follow steps 1–2. Enter the **ZX IP** from the Spectrum screen in the panel. If the IP is missing, check the network and DHCP. On the ZX, type the panel’s `HOST` command with the **computer’s IP**, press Enter and type `NET`. You can connect without restarting OS V.

1. Type `VER` and compare the version with the panel. Type `NET` and look for `OS V BRIDGE OK`. If you see `UNKNOWN REQUEST`, check whether an older V-Bus is still running. Save your session files before stopping the old host and reboot from the matching package.
2. Type `VGUI`. Move with QAOP or joystick, open with M or Fire and go back with B. Try the [TIMING workshop](../vgui/).
3. Type `FUJINET` or `LOBBY`. Select a game with Q/A, press Enter to list rooms and Enter again for server details. Use 6/7 to change platform, B to go back and Space to exit. The [FujiNet directory](https://lobby.fujinet.online/) is read-only. Playing needs a compatible game client. STALE marks the last successful response after a refresh failed.

To try a service, install [zeros.py](../services/zeros.py) in the V-Bus services panel. With the example files enabled, check `DIR` for OSV.SCR. Type `SVC ZEROS OSV.SCR` to count its empty bytes.

## Earth and Sun

Type `VAPP EARTH`, press U to allow SVC.EARTH and Y to launch. Use 1–4 for earthquakes, storms, volcanoes and solar X-rays. O/P browses events or changes the time range. R refreshes. Space exits. This works with Share and WEB off. [Watch the film](https://spectrumv.pl/#film-earth).

## Polar lights and maps

Open BUS or type a command. Press Space between panels. Each module has its own SVC/2 switch. Type `SVC HELP AURORA` for help.

| Command | What to try |
| --- | --- |
| `AURORA` or `AURORA SOUTH` | Enter/Fire changes pole. Turn with 6/7, zoom with Q/A, reset the view with C and update with U. |
| `MAP KRAKOW` | Pan with the pad or 6–9, Enter zooms in, O zooms out, C centres the map and M changes colour mode. |
| `TRAM` | Live Kraków transit. T filters trams (diamonds) and buses (squares). Counts cover the current view. |
| `WEATHER` | After `MAP LONDON`, try `WEATHER`. Select a local hour with 6/7. Use `WEATHER KRAKOW` to change city. |

[NOAA OVATION](https://www.swpc.noaa.gov/products/aurora-30-minute-forecast) provides a forecast. OBSERVED and FORECAST use UTC. Denser green dots indicate higher activity. PEAK is the highest value in the hemisphere. Local visibility also depends on darkness and clouds. The panel checks every five minutes. OLD DATA means an earlier forecast is displayed. Check the network and host clock, then press U.

The host requests map tiles for the current view from [OpenStreetMap contributors](https://www.openstreetmap.org/copyright), vehicle positions from [ZTP Kraków](https://gtfs.ztp.krakow.pl/), and city search and forecast data from [Open-Meteo](https://open-meteo.com/).

## RIFT · Last Breath

See [RIFT in Fuse](../vapp/RIFT/) for the boot commands, controls and service requirements.
