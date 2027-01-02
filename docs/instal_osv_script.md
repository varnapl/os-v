# Install OS V 3.0.5 and V-Bus on my computer

This is a task for an agent with access to my computer. Install the software, configure the gateway, start the Spectrum and verify the connection. Reply in my language. Leave a working setup and a short local guide for restarting it and adding services. If I later ask only for a new service, start with section 6 and keep the existing installation.

**A successful first run** means that `NET` works, `OSV.SCR` displays and `VGUI` opens on the ZX. Opening the host panel completes only the first stage.

## 1. Check my setup and protect my files

- Identify the host OS, CPU architecture, Python version, existing V-Bus, emulator and interface type (Spectranet or Spectranext). Default to a single computer running the emulator and gateway locally. Use LAN if I specified a real ZX or separate host.
- Work as a regular user in a new directory such as `OS-V-3.0.5` under my home directory. Reuse an existing working installation of this version. Avoid duplicate servers. Keep older builds intact. Leave OS security controls, router settings and physical firmware in place.
- Before an upgrade, export session files and make a private backup of the gateway profile. On macOS this is `~/Library/Application Support/OS V-Bus`, on Windows `%LOCALAPPDATA%\OS V-Bus`, on Linux `$XDG_DATA_HOME/OS V-Bus` or `~/.local/share/OS V-Bus`. Preserve settings, projects, plug-ins and Share. Keep private data local. Agree on a restart if someone is using the system.
- If an OS prompt, missing ROM or physical keyboard requires the owner, finish independent steps and explain exactly what is needed. Report only tests actually performed.

## 2. Download one matching package

[Official downloads](https://spectrumv.pl/#download) · [SHA-256 manifest](https://spectrumv.pl/downloads/v3.0.5/SHA256SUMS) · [First boot](https://spectrumv.pl/downloads/v3.0.5/tools/START-HERE.html)

- [OS-V-Bus-3.0.5-macOS-arm64.zip](https://spectrumv.pl/downloads/v3.0.5/OS-V-Bus-3.0.5-macOS-arm64.zip)
  SHA-256 `b999e3b93ac1221c599a8ef9fce5c0c89f897a55ff2251fb4f15c0587daa35ab`
- [OS-V-Bus-3.0.5-Windows-x64.zip](https://spectrumv.pl/downloads/v3.0.5/OS-V-Bus-3.0.5-Windows-x64.zip)
  SHA-256 `e226d790f0024a783c7179a6c3cbde96bf46dc7bb9d95bcf3897180434af0ec2`
- [OS-V-Bus-3.0.5-portable.zip](https://spectrumv.pl/downloads/v3.0.5/OS-V-Bus-3.0.5-portable.zip)
  SHA-256 `79a344d912fbac9ca90865bf65156f884674bc6105cad93c825fa4e3e836c1c6`

Use Windows x64 on Windows 10/11 x64, macOS arm64 on Apple Silicon, portable with Python 3.11+ on Linux, Intel Macs and other compatible hosts. Optional modules require compatible dependencies. Keep the OS and gateway on the same release. For newer releases, refresh the [installation prompt](https://spectrumv.pl/instal_osv_script.md) and check it against the official downloads page.

1. Fetch the ZIP and manifest over HTTPS. In PowerShell use `Invoke-WebRequest -Uri $url -OutFile $zip`, on macOS or Linux `curl -fL --retry 2 -o "$zip" "$url"`. Set the variables to the exact URL above and a fresh local path with the original filename.
2. Before extraction, compare the SHA-256 digest with both the exact filename in the manifest and the digest above. Use `Get-FileHash -Algorithm SHA256 -LiteralPath $zip`, `shasum -a 256 "$zip"` or `sha256sum "$zip"`. Stop using a download if a check fails or the server returns HTML.
3. Extract the entire ZIP into an empty directory with `Expand-Archive -LiteralPath $zip -DestinationPath $dest`, `ditto -x -k "$zip" "$dest"` on macOS or `unzip "$zip" -d "$dest"`. Enter the extracted `OS V-Bus` directory. Keep the launcher, `app` and `runtime` together in bundled builds. Read `app/START-HERE.html` or `START-HERE.html` in portable.

## 3. Test the gateway and open its panel

In `OS V-Bus` choose just one block. Run each command separately. Expect `OS V + V-Bus 3.0.5` from `--version` and `PASS OS V-Bus` from `--smoke-test`. Resolve test errors before continuing. Start the last command in a dedicated terminal and keep it open.

**macOS Apple Silicon**

```sh
./Start.command --version
./Start.command --smoke-test
./Start.command
```

**Windows x64 · PowerShell**

```powershell
.\Start.cmd --version
.\Start.cmd --smoke-test
.\Start.cmd
```

**Portable · Linux / macOS**

```sh
python3 -m venv .venv
.venv/bin/python -IBu -X utf8 main.py --version
.venv/bin/python -IBu -X utf8 main.py --smoke-test
.venv/bin/python -IBu -X utf8 main.py
```

**Portable · Windows PowerShell**

```powershell
py -3.12 -m venv .venv
.\.venv\Scripts\python.exe -IBu -X utf8 main.py --version
.\.venv\Scripts\python.exe -IBu -X utf8 main.py --smoke-test
.\.venv\Scripts\python.exe -IBu -X utf8 main.py
```

For portable use a dedicated virtual environment and Python 3.11 or later, preferably 3.12. Substitute a compatible interpreter if `python3` is older. On Windows select the installed version in `py -3.12`. If needed, obtain Python from [python.org](https://www.python.org/downloads/) or the OS package manager. Keep dependencies inside the environment.

- Open the exact URL printed by the process, normally the [local control panel](http://127.0.0.1:23828/). Closing a tab leaves V-Bus running. If another program occupies the panel port, append `--port 23829` to change the panel port only.
- **Połączenie → Emulator lokalny** selects the local emulator on `127.0.0.1`. If the physical ZX address is unknown, do steps 1–3 of 4B first. For a separate physical ZX select **ZX Spectrum**, choose the gateway computer’s private IPv4 address and enter the ZX interface’s distinct IPv4 address from its configuration or DHCP. On a physical ZX, loopback points back to the ZX. Use a trusted network. The ZX link is unencrypted. Restrict any required LAN access to UDP 16384 for TNFS and TCP 23826 for V-Bus to the specific ZX address. Keep the control panel local.
- Under **Usługi** enable **Rozruch przez TNFS** for boot, **Zestaw na start** for sample files, INFO, ZIP and Z80. Enable Folder Share for file exchange and Projekty i pamięć to keep source projects. Leave AI off for the first test. Select **Połączenie → Uruchom bramę** and check for the three boot lines. If you cannot interact with the panel, guide the owner through those exact controls.
- Without a browser, append `--text --local` or `--text --lan HOST_IP ZX_IP` to the launch command instead. Substitute actual addresses. This uses saved settings and runs without the HTTP panel. Keep LAN management read-only unless the owner explicitly requests administration for that session. Run one mode at a time.

## 4. Start the ZX Spectrum 128K with networking

**On one computer use 4A and 4C. On a physical ZX use 4B and 4C.** OS V 3.0.5 [checks for Spectranext (SPX)](https://docs.spectranext.net/api/detect). A classic Spectranet can transfer files over TNFS even if the OS V startup check fails. In stock Fuse 1.10.2 with firmware R1002.1 the transfer succeeds but startup stops at `CHECK SPX INTERFACE`. Use FuseX for this release of OS V.

### 4A. FuseX on the host computer

1. Save work and back up the profile. Reuse an existing working FuseX with SPX support. Otherwise download [FuseX 1.10.2-fusex-0.1 with Spectranext 2.1 built in](https://github.com/speccytools/fusex/releases/tag/1.10.2-fusex-0.1). Pick one file under **Assets** and verify its SHA-256 against the matching asset’s `digest` in the [release metadata](https://api.github.com/repos/speccytools/fusex/releases/tags/1.10.2-fusex-0.1). Install the emulator separately from V-Bus.
   - **macOS** — open the DMG, copy `FuseX.app` to Applications and launch it. If macOS blocks the app, check its source and signature. Keep system protections enabled.
   - **Windows x64** — extract the entire Windows x64 ZIP to a new folder. Run `fuse.exe` from that folder and keep the adjacent `roms` directory. The FuseX executable also uses this filename.
   - **Linux x86_64** — in the download directory run `flatpak install --user --bundle ./FuseX-1.10.2-fusex-0.1.flatpak` followed by `flatpak run org.speccytools.FuseX`. For a missing runtime check the availability of `org.gnome.Platform//50`. On another architecture look for a compatible FuseX build.
2. Select **UK Sinclair ZX Spectrum 128K (Toastrack)**. On macOS open **FuseX → Preferences… (⌘,) → Machine → Spectrum 128K**. In builds with **Machine → Select…** use that menu (F9). Check both 16 KiB ROMs, `128-0.rom` and `128-1.rom`. Keep the emulator’s bundled ROMs or use suitable copies supplied by the owner.
3. On Mac choose **Spectranext** under **Preferences → Peripherals → Mass storage/ROM Interfaces**. In builds with **Options → Peripherals → General…** tick **Spectranet**. In both cases **leave Spectranet disable unchecked**. That option blocks automatic ROM paging at startup. Apply the settings and choose **Machine → Reset**.
4. Look for `Alioth Spectranet (Spectranext)` and the `Spectranext` menu. If present, the firmware is already running. Skip `installer.tap`, preserve the configuration and leave the debugger off. If the heading is missing, check the selected interface, possible conflicts with other ROM expansions and the presence of `spectranet.rom` in the original FuseX package. Test a clean profile without a previous snapshot.
5. In the **Spectranext** menu select **48 BASIC** and press Enter. Keep the machine set to **128K**. If the firmware already opened BASIC with `%` extensions, stay there. For local emulation `IP: 255.255.255.255` or `ZX IP UNASSIGNED` can still allow a working connection. Try 4C with `127.0.0.1` first. Leave router and host DHCP settings unchanged.

### 4B. Physical Spectrum 128K

1. Check the interface model and firmware on the startup screen. You need 128K bank switching, SPX support, BASIC extensions, TNFS and eight free 4 KiB pages of interface RAM. If only a classic Spectranet is available, you can test TNFS in 4C. Report the SPX limitation and finish the local test in FuseX. Leave hardware firmware untouched.
2. Connect the ZX and host computer to the same trusted network. At first startup the owner selects [Wi-Fi on the ZX](https://docs.spectranext.net/tutorials/connecting-wifi) and enters the password privately. For wired connections check the cable and link. Read the ZX IPv4 address from the startup screen or the router’s DHCP leases. On classic firmware inspect [`%ifconfig` or NMI → Configure network settings](https://docs.spectranext.net/classic/guide). Exit without saving when only checking settings.
3. A missing address, `0.0.0.0` or `255.255.255.255` on physical hardware calls for a link and DHCP check. Before making changes record the original settings and warn that the connection may drop. A manual setup needs an available IPv4 assigned to the ZX, plus the network’s mask, default gateway and DNS. Check the address again after reconnecting.
4. In the panel choose **Połączenie → ZX Spectrum**. Select the host computer’s IPv4 for V-Bus and the separate ZX address for the allowed client. Start the gateway. Use the computer’s address in `%mount`. On the ZX choose BASIC with `%` extensions in USR 0 mode with bank switching available.

### 4C. Load OS V over TNFS

Check the panel for a running gateway and TNFS boot service. Leave slot 0 and Autoboot untouched. Pick a free slot. The three lines below assume **slot 2 and a local emulator on the same host**. For LAN use the computer’s address from the panel. If using a different slot, change the number in both of the first two lines.

```text
%mount 2,"tnfs://127.0.0.1/"
%fs 2
%load ""
```

- In BASIC type each line in lowercase with straight quotes. Press Enter after each. With ZX keyboard mapping hold **Symbol Shift** and press `5` for `%`, `N` for comma, `P` for a double quote, `Z` for colon, `V` for slash or `M` for a dot. The tested Mac version of FuseX maps Symbol Shift to Control.
- Expect `0 OK` after `%mount` and `%fs`. If either fails stop at that line. To check the files before `%load`, enter `%cat`. The boot disk should list `boot.zx` and `osv.bin`. The `%load ""` command runs the loader, which fetches the system into RAM. Continue with section 5 once it starts.

## 5. Verify the Spectrum side

```text
VER
NET
SVC
DIR
SVC INFO OSV.SCR
VIEW OSV.SCR
```

- `VER` should show 3.0.5. Expect `OS V BRIDGE OK` from `NET`. `MODEL OFF` is normal without AI. `SVC` lists services, `NEXT` continues paged output and `DIR` lists session files. Expect `OSV.SCR` and `V.ASM`. INFO should show `6912 BYTES`. After VIEW press Space to return, then type `VGUI`.
- Demonstrate QAOP or joystick navigation, M / Fire to open, B to return and D for Setup. From Home choose `T` and `YES` to close the desktop. `VGUI` reopens it. Check the library under **SYSTEM → VAPP** and use **PLAY → GAMES → F** to show titles ready on this host.

### If startup stops

- **BASIC rejects `%`** — return to 4A or 4B. Check the firmware heading, BASIC mode, Symbol Shift mapping and `Spectranet disable`.
- **No `0 OK` after `%mount`** — check the free slot, host address, TNFS service and UDP 16384. Keep other mounts intact. If `%fs` works but `%cat` lists different files, check the slot number and the process serving that port.
- **Red screen after `%load`** — record the exact message. `NEED 128K + PAGING` indicates a machine or bank-switching problem. For `CHECK SPX INTERFACE` check Spectranext emulation in 4A. For `CHECK SPX RAM AND ROM` check firmware, both 128K ROMs and free interface RAM pages. Avoid speculative firmware changes.
- **`VER` shows an older system** — check which package directory owns the gateway on UDP 16384 and TCP 23826. Preserve the session as in section 1 before switching versions. Once the intended package is running repeat 4C.
- **OS V starts but `NET` fails** — check TCP 23826 and the allowed client IP. Enter `HOST 127.0.0.1` locally or `HOST` followed by a space and the computer’s IPv4 on LAN. Retry `NET`. For an empty `DIR` check the starter files and current session.

## 6. When I ask for a custom V-Bus service

Keep this recipe for later. No additional code is required on first boot. For a requested service, establish the input and result, implement a small module and test it. Read the [plug-in contract](https://spectrumv.pl/downloads/v3.0.5/tools/V-BUS-AGENT-en.md) and [SVC/2](https://spectrumv.pl/downloads/v3.0.5/tools/SVC2.md). Use the [Z80 SDK](https://spectrumv.pl/downloads/v3.0.5/tools/VAPP-SDK-1.zip) for VAPP integration.

- Check `SVC`, `NEXT` and the panel for a free ID matching `[A-Z][A-Z0-9_]{0,11}`. Deliver one Python 3.11 module in UTF-8 up to 64 KiB with standard library dependencies, a literal `SERVICE` declaration and `run(name, data)`. Avoid import-time actions, secrets, private paths and shell commands from input files.
- Save this sample as `zeros.py`. It counts zero bytes. The function receives a name and bytes and returns metadata and bytes. Results can be UTF-8 text up to 8192 bytes, a 6912-byte SCR screen or files with an index of names and sizes.

```python
SERVICE = dict(id="ZEROS", title="COUNT ZERO BYTES",
               extensions=["BIN", "SCR"], kind="TOOL")


def run(name, data):
    if not data:
        raise ValueError("EMPTY INPUT")
    if name.upper().endswith(".SCR") and len(data) != 6912:
        raise ValueError("BAD SCR SIZE")
    result = f"ZEROS {data.count(0)} / {len(data)} BYTES"
    return {"type": "text"}, result.encode("ascii")
```

1. Test `run("DEMO.BIN", bytes([0,1,0]))`. Expect `ZEROS 2 / 3 BYTES`. Also check that empty input and a wrong-sized SCR are rejected. Write three raw bytes 00 01 00 to `DEMO.BIN` for the gateway test.
2. Show the owner the source. It runs with the owner’s account permissions. After approval, open the local panel, select **Usługi → Dodaj usługę → zeros.py → Zainstaluj i włącz**. Keep the plug-in out of Share. Under **Pliki → Tylko do sesji ZX** upload `DEMO.BIN` to the running session. If the data file is already in Share, use `LAB GET DEMO.BIN`.
3. Check `DIR` for the actual filename. Run `SVC ZEROS DEMO.BIN` and compare the result with the function test. Keep the ID when updating and retest. Use the panel to disable, enable or roll back one version. Preserve existing services.
4. In text mode, after reviewing the source on the host, append `--offer-trusted /path/to/zeros.py` when starting. On the ZX use `SVC BUS CATALOG` and `SVC BUS ADD ZEROS`. Use the displayed one-time code with `SVC BUS OK CODE` or cancel with `SVC BUS CANCEL`. LAN administration requires the owner to enable `--zx-admin` for this session.

## 7. Optional features and handover

- Enable Studio for the full workshop. In portable, install `Pillow SkoolKit==10.2` for games that need SkoolKit and verify `skoolkit.csimulator`. For WEB and YouTube in portable install `playwright==1.60.0 Pillow`. Use `python -m pip install` with the virtual environment’s interpreter. In the panel choose **Usługi → Przygotuj odtwarzacz**. This additional download needs internet. Import the owner’s own game media and ROMs through the relevant panel controls.
- SSH requires OpenSSH on the host, a verified server key and a grant for the specific connection. Configure AI once the owner chooses a provider. Let them enter credentials in the local panel. Keep keys out of conversations and reports.
- Leave a local quick-start note with the launch command, panel URL, actual BASIC lines, storage paths and recovery steps. Explain temporary session storage versus Share and the library. Export results before stopping. `Ctrl+C` stops the process. To roll back, start the saved package with its matching profile backup and boot the ZX from that gateway.
- Give a short report separating package checks, gateway operation, emulation and physical ZX testing. State the outcome or blocker for each. [OS V guide](https://spectrumv.pl/lab/) · [VGUI workshop film and files](https://spectrumv.pl/vgui/#film).

## Appendix. Classic Spectranet in stock Fuse

**Skip this during OS V installation.** This procedure is for a separate TNFS test in stock Fuse. Work in a blank disposable stock Fuse profile. Never apply it to hardware, FuseX or a configured profile. The classic firmware installer cannot add SPX support.

1. With the 128K machine selected open **Options → Peripherals → General…**. For installation tick both **Spectranet** and **Spectranet disable**. Reset and choose **48 BASIC** from the 128K menu. Wait for the Sinclair copyright line.
2. Get the full `installer.tap` from [release R1002.1](https://github.com/spectrumero/spectranet/releases/tag/R1002.1). The verified file is 32,819 bytes with SHA-256 `05d90bbde45fdb4ef2bfd6a523c729510a874a2f406e38e309fc6b9241e59839`. Use **Media → Tape → Open…** without autoload. Enter `CLEAR 26999`, then `LOAD "" CODE`. Start tape playback after LOAD if needed. Wait for `Bytes: data` and `0 OK` before entering `RANDOMIZE USR 27000`.
3. After `Restoring page B` and `0 OK` clear only **Spectranet disable**. Keep **Spectranet** checked and use **Machine → Reset**. Wait for `Alioth Spectranet`, then choose **Machine → NMI → A (Configure network settings)**. Allow scrolling to finish. If the hostname is garbled use **H** first and enter `fuse`.
4. For a test confined to this computer in Fuse 1.10.2 set **A → N** (DHCP off), **B → 127.0.0.1**, **C → 255.0.0.0**. Leave the other fields unchanged. Save with **I** and exit with **E**. In this new profile enter `%cfgnew` and `%cfgcommit` separately in BASIC. Reset, confirm `127.000.000.001`, save a new `.szx` snapshot and reload it.
5. Test `%mount` and `%fs` from 4C followed by `%cat`. Stop at the file listing. Record this as a TNFS test. To run OS V return to 4A. [Fuse project guide for classic Spectranet](https://sourceforge.net/p/fuse-emulator/wiki/Spectranet%20Emulation/).
