# OS V + V-Bus

## 3.0.5

- Type VGUI to open the desktop. GUI remains available as a shortcut.
- Halve the focus pulse period in VGUI on both single and double screens.
- Create VAPPs from Z80 binaries, OS V assembly drafts or compatible TAP files with App Maker.

## 3.0.4

- Type directly on the ZX keyboard in desktop forms and browse installed VAPPs faster. Protect unfinished edits.
- Preview SCR covers before applying them. Find a package by filename or game and keep the selected card on refresh.
- Filter the game library by readiness. Report conflicting files in the session or Share before launch.
- Read the FuseX session port on local startup. LAN connections still use TCP 23826.
- Wrap navigation on panels without a bottom toolbar.
- Refresh the Light gateway with the ZX profiles during release builds.

## 3.0.3

- Open System → VAPP to browse installed packages, preview Spectrum covers and edit private copies. Restore the original title, author credit, manual and cover at any time.
- The GUI now uses the boot logo. The local Super Hang-On service can start AYMax on the title screen when its game data and audio backend are present.
- Review a disconnect warning before saving network changes. If a GUI request fails, the Spectrum marks the panel offline and offers a local exit with Space.

## 3.0.2

- Start in Green CRT with sound on. Use SSH from Home, Exit GUI from Setup. Disabled services are white and marked OFF.
- Enter the SSH server and ZX IPv4 addresses with a number pad or press K for keyboard entry. Press P for a dot and Enter to confirm.
- Manage V-Bus with SVC BUS. Add tools from OS V without a browser. Restore magenta for Play.
- Browse 18 Games entries in one grid. Launch installed titles directly and return to the selected tile. Local games use their own title screens when available.
- In JOY mode, tap to move one cell. Hold a direction to repeat after 8 frames, then every 2 frames. Grid navigation keeps its original timing.

## 3.0.1

- Softer AY taps with quieter repeats, clean confirmations and a red and white Play tile. Remove magenta from the desktop.

## 3.0.0

- Launch services with FIRE and return to the selected tile. C opens options, D opens Setup, F finds services and T returns to the terminal.
- Choose Green CRT or classic colours. Save pinned apps, display and sound on the host. HOME shows local time, time zone and ENG.
- Manage V-Bus modules, LAN and startup settings. Review trusted service updates and roll back to the previous copy.
- Edit, assemble and save Z80 source in the session with the on-screen keyboard.

## 2.0.0-dev.23

- Silence the idle GUI and replace high chirps with short, low mechanical AY cues for navigation, sliders and activation.

## 2.0.0-dev.22

- Standardise GUI toolbars, with focusable scrollbars, pulsing Z80 focus, an optional cell cursor and local AY sound design.

## 2.0.0-dev.21

- Add the OS V tile launcher with local FastLine focus frames and a live V-Bus service directory.

## 2.0.0-dev.20

- Bundle the Commando VAPP and 3D service with a local tape importer, LAN support and setup guides for Spectrum and FuseX.
- Advance the guest by elapsed Spectrum interrupts so changing cameras no longer changes simulation speed.

## 2.0.0-dev.19

- Batch VGPU poses and initial VGUI rows for faster Game Lab starts and compact VMEM replays.

## 2.0.0-dev.18

- Add VGPU projection, VMEM banks and resource cache, VGUI controls and the Game Lab editor for Spectrum projects.

## 2.0.0-dev.17

- Simplify the WIN panel with direct Notepad, Paint and Calculator shortcuts. Press H for all controls.

## 2.0.0-dev.16

- Control live Windows buttons and menus from the ZX and copy Spectrum screens into the guest clipboard for Paint.

## 2.0.0-dev.15

- Add the opt-in Win9x panel for local, disposable QEMU sessions, OS V display modes and explicit file transfers.

## 2.0.0-dev.14

- Run FLOW at one Z80 screen flip per video frame from a 4 KiB DATA/1 motion loop, with no network calls during playback.
- Add VD_STAGE_PAGE to the Z80 SDK. Keep the 64-frame SURF variant available with -DFLOW_STREAM and retain the existing WAVE methods.

## 2.0.0-dev.13

- Prepare one local GPU ORBIT or GPU ROTATE result during regular motion. Skip predictions when the worker pool is busy. Show useful reads in the panel.
- Pre-open the next eligible session ZIP in Commander. Recheck the file and permissions before showing its contents.
- Add FLOW and vpipe.inc to the SDK. A Z80 app can stage one DATA/1 batch and request the next while drawing. The resident and the wire formats stay compatible with dev.12.

## 2.0.0-dev.12

- Open pinned tools, games and projects in BUS. Speed up common screen updates and send files straight to the ZX session.
- Reuse the last validated ZIP and up to four successful assembler results per session. A source change or a new archive invalidates the corresponding match.
- Prepare simulator tables in the background when selecting a Z80 tool or editing assembly.
- Download the optional DATA/1 Z80 reader, WAVE example and service from the panel. Keep VP2 and VA1 compatible.

## 2.0.0-dev.11

- Open games, demos, installed VAPP titles and the Z80 debugger from the first BUS screen. The panel now explains automatic TNFS connection and recovery.
- Reuse the Z80 CRC table for VAPP transfers, speed up text drawing and memory copies, and reduce work per scanline in ZXPlayerUltra.
- Wake video senders when the frame changes. Reuse unchanged monochrome bitmaps and keep the previous VP2, VA1, U1 and OSV-SVC/2 formats.

## 2.0.0-dev.10

- Fly RIFT 0.4.36 on a Spectrum 128K with VAPP RIFT and the matching local V-Bus renderer. Includes the HELIX training mission, AY effects and a playable demo.

## 2.0.0-dev.9

- First boot checks V-Bus and shows the ZX address, setup steps and HOST / NET instructions if the gateway cannot be reached. The V-Bus panel also shows the HOST command for a running /zx system.

## 2.0.0-dev.8

- V-Bus DATA/1 for Z80 programs. Discover read-only methods, request records in the background and page through EARTH, ISS or custom service data.

## 2.0.0-dev.7

- EARTH included in V-Bus and the VAPP library. USGS earthquakes, NASA EONET tracks and volcano reports, and NOAA GOES charts rendered by the Z80.

## 2.0.0-dev.6

- Discord logo on launch with a three-second hold and ZX attribute fade

## 2.0.0-dev.5

- Discord via V-Bus with scoped bot sessions, chat, Commander file transfers and an offline demo

## 2.0.0-dev.4

- AURORA for V-Bus with polar NOAA forecasts, hemisphere switching and globe rotation

## 2.0.0-dev.3

- MAP, TRAM and WEATHER for V-Bus with vector maps, Krakow transit and 24-hour forecasts

## 2.0.0-dev.2

- FujiNet Game Lobby via V-Bus, public Spectranext boot and SDK distribution.

## 2.0.0-dev.1

- One version for the ZX boot screen, `VER`, the V-Bus panel, `--version` and all three downloads. Reboot the ZX from the matching host after updating.
- `ISS` and `ISS MAP` show the station and its ground track. Estimated and stale positions are marked.
- `POUET` opens the demoscene catalogue. Try `POUET TOP` or `POUET PARTY FOREVER 2025`.
- VP2 and OSV-SVC/2 remain unchanged. Tested in emulation. Physical hardware validation is pending.

## Earlier builds

The ZX displayed 2.0 DEV and the control panel displayed 0.4. Several different builds shared those labels. Use the SHA256SUMS file shipped with the specific download to identify it.
