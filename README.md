# OS V 3.0.5 for the ZX Spectrum 128K

Open a ZIP on the Spectrum, assemble a program and turn it into a launchable app. OS V runs on the Z80. V-Bus runs on your computer and supplies files, network services and extra processing when an app asks for it.

**[Download OS V and V-Bus](https://github.com/varnapl/os-v/releases/latest)** · [Quick start](docs/start.md) · [Po polsku](docs/start-pl.md) · [Changes](CHANGELOG.md) · [SDK license](LICENSING.md)

[![VGUI on OS V 3.0.5. Watch the twelve-chapter guide.](screenshots/vgui-tour.png)](https://spectrumv.pl/vgui/#film)

[Watch by chapter](https://spectrumv.pl/vgui/#film) · [Film i instrukcja po polsku](https://spectrumv.pl/pl/vgui/#film) · [Try the workshop](vgui/)

## First boot

1. Download **one complete ZIP** from [Releases](https://github.com/varnapl/os-v/releases/latest). Choose macOS Apple Silicon, Windows x64 or portable for Python 3.11+. The GitHub source archive contains the SDK. Each release ZIP includes OS V and its matching V-Bus.
2. Follow [the setup guide](docs/start.md) for FuseX on one computer or a networked Spectrum 128K with **Spectranext (SPX)**. Classic Spectranet can load files over TNFS, but the OS V 3.0.5 startup check requires SPX. We tested in emulation.
3. On the Spectrum, type `VER` and `NET`. Look for `3.0.5` and `OS V BRIDGE OK`. Type `VGUI`. Use QAOP or a joystick to move, M or Fire to open, B to go back and D for Setup.

**Install with your AI agent** · [English instructions](docs/instal_osv_script.md) · [Instrukcja po polsku](docs/instal_osv_script-pl.md)

## Make your first app

Send [TIMING.BIN](vgui/TIMING.BIN) to a fresh ZX session through V-Bus Files. Open **VGUI → System → VAPP → + App Maker**, select the file and choose **Create VAPP**. Open it and press Y. Try to stop the bar on yellow with M. Space returns you to OS V. Download your VAPP from Files before closing the session.

The [workshop](vgui/) also includes the source, a TAP, a Spectrum screen and an example service. App Maker accepts Z80 binaries at $C000, compatible TAPs and OS V assembly drafts.

## Build an extension

| What you want to do | Start here |
|---|---|
| Write a V-Bus service | [Count zero bytes](services/zeros.py) · [Service guide](docs/V-BUS-AGENT-en.md) · [Po polsku](docs/V-BUS-AGENT.md) |
| Write a Z80 app | [VAPP SDK](vapp/) · [ORBIT](vapp/ORBIT/) · [Game Lab](vapp/GAME.md) |
| Draw a panel or use host storage | [VGUI](vapp/VGUI.md) · [V-GPU](vapp/VGPU.md) · [VMEM](vapp/VMEM.md) · [Host panel API](docs/TILE-API.md) |
| Experiment with rendering | [FLOW](vapp/Flow/MAIN.ASM) and [WAVE](vapp/WAVE/) · [V-Wire](wire/) · [TRACE WATCH](watch/START-EN.md) |

Use Python 3.11+ from the SDK root. The checks run offline. If sjasmplus is on PATH they also rebuild ORBIT, WAVE, FLOW and RUN.

```sh
python3 -B check.py
python3 vapp/pack.py vapp/ORBIT.VAPP
```

Review services before installing them. They run Python on the host. A VAPP executes Z80 code on the Spectrum.

## Data for your Z80 programs

Fetch a set of coordinates from EARTH or ISS and draw it your way. [V-Bus DATA/1](docs/DATA-1.md) lets a Python service describe its records and deliver them in pages of up to 4 KiB. Try [WAVE](vapp/WAVE/) offline or read the [Polish guide](docs/DATA-1-pl.md).

## EARTH · A ZX observatory

Type `VAPP EARTH`, then press U and Y. The Z80 plots earthquake locations, storm tracks, volcano reports and the Sun’s X-ray flux. The [service](services/earth.py) and [Z80 application](vapp/EARTH/) are included in V-Bus. No extra installation or API key is needed.

[Watch EARTH](https://spectrumv.pl/#film-earth) · [Controls and source data](vapp/EARTH/)

## RIFT · Last Breath

[Play the training mission](vapp/RIFT/) · [Watch the four-minute film](https://spectrumv.pl/#film-rift)

Type `VAPP RIFT`, then press U and Y. Press a key on the poster. On SOS, press M to play or wait eight seconds for the demo. OS V and V-Bus 3.0.5 include the game and its renderer. It works offline.

## Polar lights and street maps

<p><img width="48%" alt="NOAA forecast over the North Pole on a Spectrum" src="screenshots/aurora.png"> <img width="48%" alt="Kraków transit over OpenStreetMap on a Spectrum" src="screenshots/tram.png"></p>

Type `AURORA` to see the [NOAA SWPC forecast](https://www.swpc.noaa.gov/products/aurora-30-minute-forecast). Switch poles with Enter or Fire. Try `MAP KRAKOW`, then `TRAM` to see trams and buses. `WEATHER` follows your last city. All four services run with WEB off and require internet access on the host.

[Controls and data sources](docs/start.md#polar-lights-and-maps) · [Watch the Atlas demo](https://spectrumv.pl/#film-atlas)

## License and support

The project's original SDK source is licensed under [Apache 2.0](LICENSE). Read the [scope and exceptions](LICENSING.md) before reusing a file. Release bundles contain separately licensed components.

When reporting a problem, include the output of `VER`, the V-Bus version, machine type and steps to reproduce it. Remove tokens, local addresses and private files first.
