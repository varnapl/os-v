# RIFT · Last Breath 0.4.36

[Four-minute walkthrough](https://spectrumv.pl/#film-rift) · [Instructions in Polish](https://spectrumv.pl/pl/lab/#rift) · [Mission manual](MANUAL.TXT)

WARDEN has cut oxygen to twelve people in cryosleep. Charge the Pulse Hand, cross the airlock and use the night sky to regain access to the data centre. You have 60 seconds to synchronise the twelve racks once you press Synchronize.

## Play on one computer

1. Download a **full [OS V and V-Bus package](https://github.com/varnapl/os-v/releases/tag/v2.0.0-dev.10)**. Unzip the entire archive. Use Start.command on Apple Silicon, Start.cmd on Windows x64, or Python 3.11+ with the portable package. The standalone RIFT.VAPP in this repository is for inspection. Its matching renderer is part of V-Bus.
2. Select local emulator mode, enable TNFS, VAPP and RIFT and start V-Bus. Leave the host running. No AI account, cloud service, Share or WEB required. Stop any previous gateway after saving its session.
3. In Fuse or FuseX select a ZX Spectrum 128K, enable Spectranet, configure the firmware and open BASIC. The emulator and ROMs are separate. See [emulation setup](https://spectranext.net/emulation.html). With slot 2 free, enter these lines.

```text
%mount 2,"tnfs://127.0.0.1/"
%fs 2
%load ""
```

4. In OS V type `NET` and then `VAPP RIFT`. Press Enter after each. On the card press **U** once to grant access to SVC.RIFT and **Y** to start. Press and release any key on the poster. On SOS press **M** to play or wait eight seconds for a demo.
5. Move with **Q/A**, turn with **O/P**, fire or interact with **M**. Kempston and Sinclair 1 work too. Hold Fire facing the blue cabinet to recharge. **H** changes HUD mode, **S** toggles music, **T** changes the mix, **R** retries and **Space** exits.

For a separate host use the [LAN instructions](../../docs/start.md). The loopback address above is only for a local emulator. Use a trusted network. Neither port should be forwarded from the Internet.

## What runs where

The Z80 runs the mission, handles input, composes the view across the two screen banks and drives the AY chip. The host calculates perspective and lighting, keeps the optical puzzle and handles the timed rack sequence. The game uses a DATA/1 request to SVC.RIFT for a short-lived, single-use ticket. An RG08 connection on a second TCP port streams camera data, briefing panels and AY updates for that session. The renderer is packaged for macOS arm64 and x86_64, Windows x64 and Linux glibc x86_64 and aarch64.

If the card says V-BUS LOCKED, exit with Space, reopen the game and grant access. If the link drops, check the host and retry with R. For NO SUCH PACKAGE or CHECK RIFT VERSION check the gateway version, enable VAPP and RIFT and remove any conflicting copy from your own share after backing it up.

The release contains Signal Deck and Night Shift. The walkthrough uses a separate soundtrack by Joe of Digital Reality. Game by Abraham and Varna. Tested in emulation. Physical hardware verification is pending.
