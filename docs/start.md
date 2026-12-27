# First connection

[Releases](https://github.com/varnapl/os-v/releases) · [Full guide](https://spectrumv.pl/lab/) · [Polski](start-pl.md)

1. Extract the entire ZIP. Open `Start.command` on Apple Silicon or `Start.cmd` on Windows x64. With the portable build, run `python3 -IBu -X utf8 main.py` in the extracted OS V-Bus folder using Python 3.11 or later.
2. In V-Bus select the local emulator mode, or choose the LAN address of the host and enter the ZX address. Start the bridge and leave it running. Keep TCP 23826 and UDP 16384 within the trusted LAN. Allow only your ZX. The local protocol is unencrypted.
3. Save your ZX work. In BASIC use the three lines shown by V-Bus. For example, with slot 2 free and your host at 192.168.1.5 you would type the following.

```text
%mount 2,"tnfs://192.168.1.5/"
%fs 2
%load ""
```

The TNFS loader sets the host automatically. On Spectranext with HTTPS support you can also [mount the published directory](https://spectrumv.pl/zx/). For that method set the address manually after startup with `HOST 192.168.1.5`, substituting your host address.

4. Type `VER` and compare the version with the panel. Type `NET` and look for `OS V BRIDGE OK`. If you see `UNKNOWN REQUEST`, check whether an older V-Bus is still running. Save your session files before stopping the old host and reboot from the matching package.
5. Type `FUJINET` or `LOBBY`. Select a game with Q/A, press Enter to list rooms and Enter again for server details. Use 6/7 to change platform, B to go back and Space to exit. The [FujiNet directory](https://lobby.fujinet.online/) is read-only. Playing needs a compatible game client. STALE marks the last successful response after a refresh failed.

To try a service, install [zeros.py](../services/zeros.py) in the V-Bus services panel. With the example files enabled, check `DIR` for OSV.SCR. Type `SVC ZEROS OSV.SCR` to count its empty bytes.
