# V-Bus · building a service for OS V

For data consumed by games or other VAPPs, implement the optional [DATA/1 contract](DATA-1.md) in the same file. Start from [wave.py](../services/wave.py). Document the binary layout, set bounds and test the empty, one-page and multi-page cases in the [SDK](../check.py).

Deliver **one self-contained Python file**. Once installed in the local V-Bus panel it works both from the ZX terminal and from the Files tab. Leave the Spectrum software, network client and bridge unchanged. Each invocation processes one input file. Configure language model profiles separately under **Agenci AI**.

## What to deliver

1. Establish the input format, output and expected workload. Pick a short ID such as `KICKS`. Check `SVC` for collisions. The ID identifies the service across upgrades, even if the filename changes.
2. Write a UTF-8 module no larger than 64 KiB, such as `kicks.py`. Use Python 3.11 syntax and the standard library available in the package. Avoid dependencies, credentials, private paths and user data.
3. Test valid, empty and malformed inputs. For binary output, check the byte count and parse the result. Deliver the file, the ZX command, expected output and limitations. Specify which tests covered the function, the bridge, emulation and physical hardware.
4. Use **Usługi → Dodaj usługę** to install. Leave the app directory untouched. Share is for data. Do not send code for installation via the ZX network interface. Let the computer owner review the code and decide whether to run it.

## A minimal example

Save this byte counter as `zeros.py`.

```python
SERVICE = dict(id="ZEROS", title="COUNT ZERO BYTES",
               extensions=["BIN", "SCR"], kind="TOOL")


def run(name, data):
    if not data:
        raise ValueError("EMPTY INPUT")
    if name.endswith(".SCR") and len(data) != 6912:
        raise ValueError("BAD SCR SIZE")
    line = f"ZEROS {data.count(0)} / {len(data)} BYTES"
    return {"type": "text"}, line.encode("ascii")
```

Save the next test as `test_zeros.py` alongside your trusted `zeros.py`. Run `python3 test_zeros.py` or `py -3 test_zeros.py`.

```python
from zeros import run

assert run("DEMO.BIN", bytes([0, 1, 0])) == ({"type": "text"}, b"ZEROS 2 / 3 BYTES")
for name, data in [("X.BIN", b""), ("X.SCR", bytes(12))]:
    try:
        run(name, data)
    except ValueError:
        pass
    else:
        raise AssertionError(name)
```

## Bridge contract

- Put one literal `SERVICE = {...}` or `SERVICE = dict(...)` declaration at module scope. The panel reads metadata before executing code.
- `id` must match `[A-Z][A-Z0-9_]{0,11}`. Built-in service names and `ON`, `HOSTS`, `LOCAL`, `MAC`, `HOST`, `SVC` and `SERVICES` are reserved.
- `title` contains 1–35 printable ASCII characters. `extensions` accepts up to 64 extensions of 1–5 uppercase ASCII letters or digits without a leading dot. An empty list accepts every supported format. Use the narrowest applicable set.
- `kind` can be `TOOL` (default), `BUILD`, `CONVERT`, `DEBUG`, `PACK` or `UNPACK`.
- Define an ordinary undecorated `def run(name, data)` with two positional arguments. `name` is the uppercase basename, e.g. `ORBIT.SCR`. `data` contains up to 2 MiB of input bytes. If your tool accepts ASM, `SVC ID` without a filename supplies the nonempty editor draft as `EDITOR.ASM`.
- Return `(meta, body)`, a dictionary and a `bytes` object. V-Bus handles OSV-SVC/1 packaging and VP2 transport.
- Signal input errors using `ValueError("SHORT ASCII ERROR")` with at most 80 printable ASCII characters. Keep stdout empty.

| Output | Metadata | Body |
|---|---|---|
| Text | `{"type":"text"}` | 1–8192 bytes, UTF-8. Prefer ASCII lines of at most 49 characters for the ZX. Use `NEXT` for the next page. |
| Screen | `{"type":"screen"}` | Exactly 6912 SCR bytes, 6144 bitmap bytes in ULA order followed by 768 attributes. |
| Files | `{"type":"files","entries":[{"name":"OUT.BIN","size":3}]}` | `b"ABC"` for this example. Concatenate multiple files in entry order. |

Return 1–256 files of up to 2 MiB each. A session supports up to 16 MiB and 256 files. Use simple basenames and supported extensions such as BIN, TXT, TAP, SCR, ASM or SYM. Check `DIR` for the actual filenames after processing. Name conflicts can add suffixes.

## Execution and trust

The bridge checks imports and the function signature at installation with a 5-second timeout. Each job runs in a fresh process in a temporary directory with a 12-second limit. Variables do not persist across calls. Keep imports free of side effects. Work only on supplied bytes. Never open paths found in the input, run shell commands or download dependencies.

**The process runs with the user's permissions.** Format checks and a separate process cannot guarantee safety. Inspect source before installing. Do not assume access to network resources, AI accounts, home directories or a shell.

## Test from OS V

1. In **Usługi → Dodaj usługę**, pick the file. Check its ID and source before choosing **Zainstaluj i włącz** (install and enable). You can do this while the bridge is live. If stopped, start it under **Połączenie**.
2. Run `SVC` on the Spectrum. Use `NEXT` if you see `NEXT / MORE`. Verify the new ID. Locate your input in `DIR`. For a file only in Share, enable sharing and use `LAB GET NAME.BIN`.
3. Run `SVC ZEROS DEMO.BIN` on the three bytes 00 01 00. Expect `ZEROS 2 / 3 BYTES`. Alternatively select the service beside a session file under **Pliki** and click **Wykonaj**.
4. Download the full sample via **Przykład KICKS**. The companion [LAB.ZIP](https://spectrumv.pl/downloads/vbus-0.4/LAB.ZIP) contains LUNA.MOD. With the archive in `DIR`, run `SVC ZIP LAB.ZIP`, then `SVC MOD LUNA.MOD` and `SVC KICKS LUNA_SYNC.BIN`. Expect 34 hits in 1536 frames. Off-grid hits occur at frames 354, 738 and 1122.
5. Update using a module with the same ID. The panel retains one prior version. **Cofnij wersję** restores it. **Wyłącz** disables a module. **Usuń** deletes both versions after confirmation. The panel supports up to 12 user services.
