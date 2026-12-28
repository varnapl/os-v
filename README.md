# OS V for the ZX Spectrum 128K

Connect a Spectrum from 1985 to today's network services through one interface. OS V runs on the ZX. V-Bus runs on a computer you control. The ZX sends requests and displays the replies, while the host handles work such as fetching a game directory or assembling Z80 code.

**[Download OS V and V-Bus](https://github.com/varnapl/os-v/releases)** · [Quick start](docs/start.md) · [Po polsku](docs/start-pl.md) · [Website and films](https://spectrumv.pl/)

<p><img width="48%" alt="FujiNet Lobby on OS V showing game rooms for ZX Spectrum" src="screenshots/fujinet.png"> <img width="48%" alt="OS V with ISS ground track and estimated position" src="screenshots/iss.png"></p>

## Data for your Z80 programs

Fetch a set of coordinates from EARTH or ISS and draw it your way. [V-Bus DATA/1](docs/DATA-1.md) lets a Python service describe its records and deliver them in pages of up to 4 KiB. Try [WAVE](vapp/WAVE/) offline or read the [Polish guide](docs/DATA-1-pl.md).

## EARTH · A ZX observatory

Type `VAPP EARTH`, then press U and Y. The Z80 plots earthquake locations, storm tracks, volcano reports and the Sun’s X-ray flux. The [service](services/earth.py) and [Z80 application](vapp/EARTH/) are included in V-Bus. No extra installation or API key is needed.

[Watch EARTH](https://spectrumv.pl/#film-earth) · [Controls and source data](vapp/EARTH/)

## RIFT · Last Breath

[Play the training mission](vapp/RIFT/) · [Watch the four-minute film](https://spectrumv.pl/#film-rift)

Type `VAPP RIFT`, then press U and Y. Press a key on the poster. On SOS, press M to play or wait eight seconds for the demo. OS V and V-Bus 2.0.0-dev.10 include the game and its renderer. It works offline.

## Polar lights and street maps

<p><img width="48%" alt="NOAA forecast over the North Pole on a Spectrum" src="screenshots/aurora.png"> <img width="48%" alt="Kraków transit over OpenStreetMap on a Spectrum" src="screenshots/tram.png"></p>

Type `AURORA` to see the [NOAA SWPC forecast](https://www.swpc.noaa.gov/products/aurora-30-minute-forecast). Switch poles with Enter or Fire. Try `MAP KRAKOW`, then `TRAM` to see trams and buses. `WEATHER` follows your last city. All four services run with WEB off and require internet access on the host.

[Controls and data sources](docs/start.md#polar-lights-and-maps) · [Watch the Atlas demo](https://spectrumv.pl/#film-atlas)

## Try it

Use a ZX Spectrum 128K with a compatible Spectranet or Spectranext, or try a local session in FuseX. We test in emulation. Physical hardware verification is pending.

1. Choose a package in [Releases](https://github.com/varnapl/os-v/releases). Each ZIP contains the ZX image and its matching host. Start the bridge on your trusted LAN.
2. [Boot from V-Bus](docs/start.md) and type `NET`. When the bridge responds, type `BUS` for the service menu.
3. Try `FUJINET` for game rooms, `ISS MAP` for an orbital track or `POUET TOP` for the demoscene catalogue. These services need internet access on the host. An AI account is optional.

## Build an extension

| Project | Start here |
|---|---|
| A V-Bus service | [Count zero bytes](services/zeros.py) in a Spectrum screen or inspect a [SYNC file](services/kicks.py). Read the [service interface](docs/V-BUS-AGENT-en.md) or [Polish guide](docs/V-BUS-AGENT.md). |
| A Z80 application | Use the [VAPP SDK](vapp/) and [Orbit example](vapp/ORBIT/). Package code at $C000 using `python3 vapp/pack.py vapp/TEMPLATE TEST.VAPP --bin TEST.BIN`. |
| A timing experiment | Compare [two versions of a loop](watch/START-EN.md) with TRACE WATCH. |

Run `python3 -B check.py` from the checkout with Python 3.11 or later to verify the examples. Inspect any service before installing it. A Python service runs on your host.

This repository contains the developer kit, documentation, examples and release downloads. The resident and the complete host are distributed together in the release ZIPs. Retain the notices and licences shipped with the components.

Please include the output of `VER`, the bridge version, machine type and steps in bug reports. Remove tokens, local addresses and private files before sharing a report.
